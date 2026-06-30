#include "NarraSlate.inl"
#include "UnrealNarraEditor/NarraEditorPCH.h"
#include "Runtime/Story/Blocks/Condition/StoryBlock_Condition.h"
#include "Runtime/Story/Blocks/Story/StoryBlock_Story.h"
#include "AssetRegistryModule.h"
#include "Editor/Common/SAssetSearchBox.h"
#include "Story/StoryEditor.h"
#include "Editor/Common/SAssetMenuThumbnail.h"
#include "UnrealNarraEditor.h"

template<>
TSharedRef<SWidget> TNFieldGS<bool>::CreateFieldWidget()
{
    return SNew(SCheckBox)
        .BorderBackgroundColor(FSlateColor(FLinearColor::Transparent))
        .ForegroundColor(FNarraStyle::Get()->C_DialogueRecordValue)
        .IsChecked_Lambda([this]()
        {
             return Get.Execute() ? ECheckBoxState::Checked : ECheckBoxState::Unchecked;
        })
        .OnCheckStateChanged_Lambda([this](ECheckBoxState State)
        {
             FScopedTransaction const Transaction(FText::FromString(FString::Printf(TEXT("%s changed"), *Label)));
             Node->Modify();

             Set.Execute(State == ECheckBoxState::Checked);
        });
}

template<>
TSharedRef<SWidget> TNFieldRef<bool>::CreateFieldWidget()
{
    return SNew(SCheckBox)
        .BorderBackgroundColor(FSlateColor(FLinearColor::Transparent))
        .ForegroundColor(FNarraStyle::Get()->C_DialogueRecordValue)
        .IsChecked_Lambda([this]()
        {
             return *Ref ? ECheckBoxState::Checked : ECheckBoxState::Unchecked;
        })
        .OnCheckStateChanged_Lambda([this](ECheckBoxState State)
        {
             FScopedTransaction const Transaction(FText::FromString(FString::Printf(TEXT("%s changed"), *Label)));
             Node->Modify();

             *Ref = (State == ECheckBoxState::Checked);
        });
}

const FNFieldAsset::Filter FNFieldAsset::AcceptAll = Filter::CreateLambda([](UObject*) { return true; });
const FNFieldAsset::OnSetAsset FNFieldAsset::OnSetDoNothing = OnSetAsset::CreateLambda([](UObject*) {});

TSharedRef<SWidget> FNFieldAsset::CreateFieldWidget()
{
    auto TextLambda = [this]()
	{
        UObject* Asset = GetAsset();
		return FText::FromString(Asset ? Asset->GetName() : TEXT("[empty]"));
	};

	return SNew(SButton)
		.ToolTipText_Lambda(TextLambda)
		.ForegroundColor(FLinearColor::White)
		.ButtonColorAndOpacity(FLinearColor::Transparent)
		.OnClicked_Lambda([this]()
		{
			CreateAssetPicker();
			return FReply::Handled();
		})
		.Content()
		[
			SNew(SBox)
			.VAlign(VAlign_Center)
			[
				SNew(STextBlock)
				.Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeContent))
				.ColorAndOpacity(FNarraStyle::Get()->C_RecordLabel)
				.Text_Lambda(TextLambda)
			]
		];
}

void FNFieldAsset::CreateAssetPicker()
{
	// Clear previous content
	NameFilter = FString();
	AllAssetData.Empty();

	SAssignNew(AssetBox, SVerticalBox);
	FAssetRegistryModule& AssetRegistryModule = FModuleManager::GetModuleChecked<FAssetRegistryModule>("AssetRegistry");
	AssetRegistryModule.Get().GetAssetsByClass(AssetClass->GetFName(), AllAssetData);

    // Filter the data
    for (int32 i = 0; i < AllAssetData.Num(); ++i)
        if (!FilterFunc.Execute(AllAssetData[i].GetAsset()))
            AllAssetData.RemoveAt(i--);

    // Picker content.
	FillAssetPickerBox();

	TSharedPtr<SNAssetSearchBox> SearchBox;
 	auto Widget = SNew(SBox)
	[
		SNew(SScrollBox)
		+ SScrollBox::Slot()
		[
			SAssignNew(SearchBox, SNAssetSearchBox)
			.OnTextChanged_Lambda([this](const FText& NewText)
			{
				NameFilter = NewText.ToString();
				FillAssetPickerBox();
			})
		]
		+ SScrollBox::Slot()
		[
			AssetBox.ToSharedRef()
		]
	];

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Show the menu
	TSharedPtr< FUICommandList > Commands;
	FMenuBuilder MenuBuilder(true, Commands);
	MenuBuilder.AddWidget(Widget, FText::FromString(TEXT("")));

	FActionMenuContent FocusedContent(MenuBuilder.MakeWidget());
	TSharedRef<SWidget> MenuContent = FocusedContent.Content;

	Menu = FSlateApplication::Get().PushMenu(
        FUnrealNarraEditorModule::GetEditor<FNStoryEditor>(Block->GetStory())->GetActiveView()->AsShared(),
		FWidgetPath(),
		MenuContent,
		FSlateApplication::Get().GetCursorPos(),
		FPopupTransitionEffect(FPopupTransitionEffect::ContextMenu)
	);

	if (Menu.IsValid() && Menu->GetOwnedWindow().IsValid())
		Menu->GetOwnedWindow()->SetWidgetToFocusOnActivate(FocusedContent.WidgetToFocus);

	FSlateApplication::Get().SetKeyboardFocus(SearchBox, EFocusCause::SetDirectly);
}

void FNFieldAsset::FillAssetPickerBox()
{
    AssetBox->ClearChildren();
	Borders.Empty();

    // Create new asset option
    Borders.FindOrAdd(-1) =
	    SNew(SBorder)
		.BorderImage_Lambda([this]() { return Borders[-1]->IsHovered() ? FNarraStyle::Get()->GetBrush("Story.NodeBgAdvanced") : FEditorStyle::GetBrush("NoBorder"); })
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot()
			.AutoWidth()
			[
				SNew(SBox)
				.WidthOverride(35)
				.HeightOverride(35)
				[
					SNew(SMenuThumbnail, FAssetData(AssetClass->GetDefaultObject()))
				]
			]
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.Padding(10, 10)
			[
				SNew(STextBlock)
				.Text(FText::FromString(FString::Printf(TEXT("Create new %s"), *AssetClass->GetName())))
				.ColorAndOpacity(FLinearColor::White)
			]
		];

		AssetBox->AddSlot()
		.AutoHeight()
		[
			SNew(SButton)
			.ButtonColorAndOpacity(FLinearColor::Transparent)
			.OnClicked_Lambda([this]()
			{
                FString FullPath = Block->GetStory()->GetPathName();
                int32 SlashIdx = 0;
                FullPath.FindLastChar(L'/', SlashIdx);
                FString StoryPath = FullPath.Mid(0, SlashIdx + 1);

                auto* NewAsset = CreateNewAsset(AssetClass, NameFilter, StoryPath);
                InsertAssetIntoBlock(NewAsset);
				return FReply::Handled();
			})
			[
				Borders[-1].ToSharedRef()
			]
		];

    // Create NONE option
    Borders.FindOrAdd(-2) =
	    SNew(SBorder)
		.BorderImage_Lambda([this]() { return Borders[-2]->IsHovered() ? FNarraStyle::Get()->GetBrush("Story.NodeBgAdvanced") : FEditorStyle::GetBrush("NoBorder"); })
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot()
			.AutoWidth()
			[
				SNew(SBox)
				.WidthOverride(35)
				.HeightOverride(35)
			]
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.Padding(10, 10)
			[
				SNew(STextBlock)
				.Text(FText::FromString(FString::Printf(TEXT("None"))))
				.ColorAndOpacity(FLinearColor::White)
			]
		];

		AssetBox->AddSlot()
		.AutoHeight()
		[
			SNew(SButton)
			.ButtonColorAndOpacity(FLinearColor::Transparent)
			.OnClicked_Lambda([this]()
			{
                InsertAssetIntoBlock(FAssetData());
				return FReply::Handled();
			})
			[
				Borders[-2].ToSharedRef()
			]
		];

    // List all fitting assets
	for (int32 i = 0; i < AllAssetData.Num(); ++i) 
	{
		if (!NameFilter.IsEmpty() && !AllAssetData[i].GetAsset()->GetName().Contains(NameFilter))
			continue;

		// Asset is a copy because lambda cannot capture a copy if we iterate with references.
		auto Asset = AllAssetData[i];

		Borders.FindOrAdd(i) =
			SNew(SBorder)
			.BorderImage_Lambda([this, i]() { return Borders[i]->IsHovered() ? FNarraStyle::Get()->GetBrush("Story.NodeBgAdvanced") : FEditorStyle::GetBrush("NoBorder"); })
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot()
				.AutoWidth()
				[
					SNew(SBox)
					.WidthOverride(35)
					.HeightOverride(35)
					[
						SNew(SMenuThumbnail, Asset)
					]
				]
				+ SHorizontalBox::Slot()
				.AutoWidth()
				.Padding(10, 10)
				[
					SNew(STextBlock)
					.Text(FText::FromString(Asset.AssetName.ToString()))
					.ColorAndOpacity(FLinearColor::White)
				]
			];

		AssetBox->AddSlot()
		.AutoHeight()
		[
			SNew(SButton)
			.ButtonColorAndOpacity(FLinearColor::Transparent)
			.OnClicked_Lambda([this, Asset]()
			{
                InsertAssetIntoBlock(Asset);
				return FReply::Handled();
			})
			[
				Borders[i].ToSharedRef()
			]
		];
	}

	AssetBox->Invalidate(EInvalidateWidget::Layout);
}

void FNFieldAsset::InsertAssetIntoBlock(const FAssetData& Asset)
{
    auto& Refs = Block->GetAssetRefs();
    if (Refs.Contains(AssetClass->GetName()))
        if (Refs[AssetClass->GetName()].Refs.Num() > Idx)
            if (Refs[AssetClass->GetName()].Refs[Idx] == Asset.ToSoftObjectPath())
            {
                FSlateApplication::Get().DismissMenu(Menu);
                OnSetFunc.ExecuteIfBound(Asset.GetAsset());
                return;
            }

    FScopedTransaction const Transaction(FText::FromString(TEXT("Insert Asset into Node")));
    Node->Modify();

    if (Asset.IsValid())
        Block->SetAsset(Asset, Idx);
    else
        Block->ResetAsset(AssetClass, Idx);

    auto Editor = FUnrealNarraEditorModule::GetEditor<FNStoryEditor>(Block->GetStory());
    Editor->RefreshOutliner();

    if (Block->GetClass() == UNStoryBlock_Story::StaticClass())
        Editor->RefreshHierarchy();

    FSlateApplication::Get().DismissMenu(Menu);
    Node->ReconstructNode();
}

UObject* FNFieldAsset::GetAsset()
{
    return GetObjectFromPath(GetInBlockAssetPath(Block, AssetClass, Idx));
}

TSharedRef<SWidget> FNFieldBase::GetCompleteFieldWidget()
{
    ValueWidget = CreateFieldWidget();

    return SNew(SBorder)
		.BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeAdvancedRecordBg"))
		.BorderBackgroundColor_Lambda([this]() { return ValueBorder->IsHovered() || ValueWidget->HasKeyboardFocus() ? FLinearColor(FColor::FromHex("FFD700")) : FLinearColor::Transparent; })
		.BorderImage_Lambda([this]() { return ValueBorder->IsHovered() || ValueWidget->HasKeyboardFocus() ? FEditorStyle::GetDefaultBrush() : FNarraStyle::Get()->GetBrush("Story.NodeAdvancedRecordValueBg"); })
		[
			SAssignNew(ValueBorder, SBorder)
			.Padding(1)
			.BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeAdvancedRecordValueBg"))
            .VAlign(VAlign_Center)
			[
                ValueWidget.ToSharedRef()
            ]
        ];
}
