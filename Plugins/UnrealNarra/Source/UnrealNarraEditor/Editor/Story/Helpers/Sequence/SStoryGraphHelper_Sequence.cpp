// Copyright 1998-2018 Epic Games, Inc. All Rights Reserved.
#include "SStoryGraphHelper_Sequence.h"
#include "NarraEditorPCH.h"
#include "Widgets/SBoxPanel.h"
#include "Framework/Application/SlateApplication.h"
#include "StoryGraphHelper_Sequence.h"
#include "GraphEditorSettings.h"
#include "SGraphPanel.h"
#include "SCommentBubble.h"
#include "TutorialMetaData.h"
#include "Widgets/Text/SInlineEditableTextBlock.h"
#include "Editor/Story/StoryGraph.h"
#include "Editor/Story/Nodes/StoryGraphNode.h"
#include "Runtime/Story/Helpers/Sequence/StoryHelper_Sequence.h"
#include "Editor/Common/NarraStyle.h"
#include "LevelSequence/Public/LevelSequence.h"
#include "AssetRegistryModule.h"
#include "Editor/Common/SAssetSearchBox.h"
#include "Editor/Story/StoryEditor.h"
#include "Editor/Common/SAssetMenuThumbnail.h"
#include "UnrealNarraEditor.h"

namespace SNSequenceNodeDefs
{
    /** Size of the hit result border for the window borders */
    /* L, T, R, B */
    static const FSlateRect HitResultBorderSize(10, 10, 10, 10);

    /** Minimum resize width for comment */
    static const float MinWidth = 30.0;

    /** Minimum resize height for comment */
    static const float MinHeight = 30.0;

    /** TitleBarColor = CommentColor * TitleBarColorMultiplier */
    static const float TitleBarColorMultiplier = 0.6f;

    /** Titlebar Offset - taken from the widget borders in UpdateGraphNode */
    static const FSlateRect TitleBarOffset(13, 8, -3, 0);
}

void SNStoryGraphHelper_Sequence::Construct(const FArguments& InArgs, UNStoryGraphHelper* InHelper)
{
    SNStoryGraphHelper::Construct(InArgs, InHelper);
    this->bIsSelected = false;

    // Set up animation
    {
        ZoomCurve = SpawnAnim.AddCurve(0, 0.1f);
        FadeCurve = SpawnAnim.AddCurve(0.15f, 0.15f);
    }

    // Cache these values so they do not force a re-build of the node next tick.
    CachedCommentTitle = GetNodeComment();
    CachedWidth = GraphNode->NodeWidth;

    this->UpdateGraphNode();
}

void SNStoryGraphHelper_Sequence::Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime)
{
    SGraphNode::Tick(AllottedGeometry, InCurrentTime, InDeltaTime);

    const FString CurrentCommentTitle = GetNodeComment();
    if (CurrentCommentTitle != CachedCommentTitle)
    {
        CachedCommentTitle = CurrentCommentTitle;
    }

    const int32 CurrentWidth = static_cast<int32>(UserSize.X);
    if (CurrentWidth != CachedWidth)
    {
        CachedWidth = CurrentWidth;
    }

    UNStoryGraphHelper_Sequence* CommentNode = CastChecked<UNStoryGraphHelper_Sequence>(GraphNode);
    if (CachedFontSize != CommentNode->FontSize)
    {
        UpdateGraphNode();
    }
}

float SNStoryGraphHelper_Sequence::GetWrapAt() const
{
    return (float)(CachedWidth - 32.0f);
}

TSharedRef<SWidget> SNStoryGraphHelper_Sequence::CreateSequenceField()
{
    auto TextLambda = [this]()
	{
        auto Seq = Cast<UNStoryHelper_Sequence>(GetStoryGraphHelper()->GetHelper())->GetSequence();
		return FText::FromString(Seq.IsValid() ? Seq.GetAssetName() : TEXT("[empty]"));
	};

	return SNew(SButton)
		.ToolTipText_Lambda(TextLambda)
		.ForegroundColor(FLinearColor::White)
		.ButtonColorAndOpacity(FLinearColor::Transparent)
		.OnClicked_Lambda([this]()
		{
			CreateSequencePicker();
			return FReply::Handled();
		})
		.Content()
		[
			SNew(SBox)
			.VAlign(VAlign_Center)
			[
				SNew(STextBlock)
				.Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeContent))
				.ColorAndOpacity(FLinearColor::Black)
				.Text_Lambda(TextLambda)
			]
		];
}

void SNStoryGraphHelper_Sequence::CreateSequencePicker()
{
	SAssignNew(PickerAssetBox, SVerticalBox);
	FAssetRegistryModule& AssetRegistryModule = FModuleManager::GetModuleChecked<FAssetRegistryModule>("AssetRegistry");
	AssetRegistryModule.Get().GetAssetsByClass(ULevelSequence::StaticClass()->GetFName(), PickerAllAssetData);

    // Picker content.
	FillSequencePickerBox();

	TSharedPtr<SNAssetSearchBox> SearchBox;
 	auto Widget = SNew(SBox)
	[
		SNew(SScrollBox)
		+ SScrollBox::Slot()
		[
			SAssignNew(SearchBox, SNAssetSearchBox)
			.OnTextChanged_Lambda([this](const FText& NewText)
			{
				PickerNameFilter = NewText.ToString();
				FillSequencePickerBox();
			})
		]
		+ SScrollBox::Slot()
		[
			PickerAssetBox.ToSharedRef()
		]
	];

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Show the menu
	TSharedPtr< FUICommandList > Commands;
	FMenuBuilder MenuBuilder(true, Commands);
	MenuBuilder.AddWidget(Widget, FText::FromString(TEXT("")));

	FActionMenuContent FocusedContent(MenuBuilder.MakeWidget());
	TSharedRef<SWidget> MenuContent = FocusedContent.Content;

	PickerMenu = FSlateApplication::Get().PushMenu(
        FUnrealNarraEditorModule::GetEditor<FNStoryEditor>(GetStoryGraphHelper()->GetHelper()->GetStory())->GetActiveView()->AsShared(),
		FWidgetPath(),
		MenuContent,
		FSlateApplication::Get().GetCursorPos(),
		FPopupTransitionEffect(FPopupTransitionEffect::ContextMenu)
	);

	if (PickerMenu.IsValid() && PickerMenu->GetOwnedWindow().IsValid())
        PickerMenu->GetOwnedWindow()->SetWidgetToFocusOnActivate(FocusedContent.WidgetToFocus);

	FSlateApplication::Get().SetKeyboardFocus(SearchBox, EFocusCause::SetDirectly);
}

void SNStoryGraphHelper_Sequence::FillSequencePickerBox()
{
    PickerAssetBox->ClearChildren();
    PickerBorders.Empty();

    // Create NONE option
    PickerBorders.FindOrAdd(-2) =
	    SNew(SBorder)
		.BorderImage_Lambda([this]() { return PickerBorders[-2]->IsHovered() ? FNarraStyle::Get()->GetBrush("Story.NodeBgAdvanced") : FEditorStyle::GetBrush("NoBorder"); })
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

    PickerAssetBox->AddSlot()
		.AutoHeight()
		[
			SNew(SButton)
			.ButtonColorAndOpacity(FLinearColor::Transparent)
			.OnClicked_Lambda([this]()
			{
                Cast<UNStoryHelper_Sequence>(GetStoryGraphHelper()->GetHelper())->SetSequence(nullptr);

				FSlateApplication::Get().DismissMenu(PickerMenu);
				return FReply::Handled();
			})
			[
                PickerBorders[-2].ToSharedRef()
			]
		];

    // List all fitting assets
	for (int32 i = 0; i < PickerAllAssetData.Num(); ++i)
	{
		if (!PickerNameFilter.IsEmpty() && !PickerAllAssetData[i].GetAsset()->GetName().Contains(PickerNameFilter))
			continue;

		// Asset is a copy because lambda cannot capture a copy if we iterate with references.
		auto Asset = PickerAllAssetData[i];

        PickerBorders.FindOrAdd(i) =
			SNew(SBorder)
			.BorderImage_Lambda([this, i]() { return PickerBorders[i]->IsHovered() ? FNarraStyle::Get()->GetBrush("Story.NodeBgAdvanced") : FEditorStyle::GetBrush("NoBorder"); })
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

        PickerAssetBox->AddSlot()
		.AutoHeight()
		[
			SNew(SButton)
			.ButtonColorAndOpacity(FLinearColor::Transparent)
			.OnClicked_Lambda([this, Asset]()
			{
                Cast<UNStoryHelper_Sequence>(GetStoryGraphHelper()->GetHelper())->SetSequence(Cast<ULevelSequence>(Asset.GetAsset()));

				FSlateApplication::Get().DismissMenu(PickerMenu);
				return FReply::Handled();
			})
			[
                PickerBorders[i].ToSharedRef()
			]
		];
	}

    PickerAssetBox->Invalidate(EInvalidateWidget::Layout);
}

void SNStoryGraphHelper_Sequence::UpdateGraphNode()
{
    SNStoryGraphHelper::UpdateGraphNode();

    // Remember if we should be showing the bubble
    UNStoryGraphHelper_Sequence* CommentNode = CastChecked<UNStoryGraphHelper_Sequence>(GraphNode);
    bCachedBubbleVisibility = false;

    CommentStyle = FEditorStyle::Get().GetWidgetStyle<FInlineEditableTextBlockStyle>("Graph.CommentBlock.TitleInlineEditableText");
    CommentStyle.EditableTextBoxStyle.Font.Size = CommentNode->FontSize;
    CommentStyle.TextStyle.Font.Size = CommentNode->FontSize;
    CachedFontSize = CommentNode->FontSize;

    bool bIsSet = GraphNode->IsA(UNStoryGraphHelper_Sequence::StaticClass());
    this->ContentScale.Bind(this, &SGraphNode::GetContentScale);
    this->GetOrAddSlot(ENodeZone::Center)
        .HAlign(HAlign_Fill)
        .VAlign(VAlign_Fill)
        [
            SNew(SBorder)
            .BorderImage(FEditorStyle::GetBrush("Kismet.Comment.Background"))
            .ColorAndOpacity(FLinearColor::White)
            .BorderBackgroundColor(this, &SNStoryGraphHelper_Sequence::GetCommentBodyColor)
            .Padding(FMargin(3.0f))
            [
                SNew(SVerticalBox)
                .ToolTipText(this, &SGraphNode::GetNodeTooltip)
                + SVerticalBox::Slot()
                .AutoHeight()
                .HAlign(HAlign_Fill)
                .VAlign(VAlign_Top)
                [
                    SAssignNew(TitleBar, SBorder)
                    .BorderImage(FEditorStyle::GetBrush("Graph.Node.TitleBackground"))
                    .BorderBackgroundColor(this, &SNStoryGraphHelper_Sequence::GetCommentTitleBarColor)
                    .Padding(FMargin(10, 5, 5, 3))
                    .HAlign(HAlign_Fill)
                    .VAlign(VAlign_Fill)
                    [
                        SNew(SHorizontalBox)
                        + SHorizontalBox::Slot()
                        .HAlign(HAlign_Left)
                        [
                            SAssignNew(InlineEditableText, SInlineEditableTextBlock)
                            .Style(&CommentStyle)
                            .Text(this, &SNStoryGraphHelper_Sequence::GetEditableNodeTitleAsText)
                            .OnVerifyTextChanged(this, &SNStoryGraphHelper_Sequence::OnVerifyNameTextChanged)
                            .OnTextCommitted(this, &SNStoryGraphHelper_Sequence::OnNameTextCommited)
                            .IsReadOnly(this, &SNStoryGraphHelper_Sequence::IsNameReadOnly)
                            .IsSelected(this, &SNStoryGraphHelper_Sequence::IsSelectedExclusively)
                            .WrapTextAt(this, &SNStoryGraphHelper_Sequence::GetWrapAt)
                            .MultiLine(true)
                            .ModiferKeyForNewLine(EModifierKey::Shift)
                        ]
                        + SHorizontalBox::Slot()
                        .HAlign(HAlign_Right)
                        [
                            CreateSequenceField()
                        ]
                    ]
                ]
                + SVerticalBox::Slot()
                .AutoHeight()
                .Padding(1.0f)
                [
                    ErrorReporting->AsWidget()
                ]
                + SVerticalBox::Slot()
                .AutoHeight()
                .HAlign(HAlign_Fill)
                .VAlign(VAlign_Fill)
                [
                    // NODE CONTENT AREA
                    SNew(SBorder)
                    .BorderImage(FEditorStyle::GetBrush("NoBorder"))
                ]
            ]
        ];
}

FReply SNStoryGraphHelper_Sequence::OnMouseButtonDoubleClick(const FGeometry& InMyGeometry, const FPointerEvent& InMouseEvent)
{
    // If user double-clicked in the title bar area
    if (FindMouseZone(InMyGeometry.AbsoluteToLocal(InMouseEvent.GetScreenSpacePosition())) == CRWZ_TitleBar && IsEditable.Get())
    {
        // Request a rename
        RequestRename();

        // Set the keyboard focus
        if (!HasKeyboardFocus())
        {
            FSlateApplication::Get().SetKeyboardFocus(SharedThis(this), EFocusCause::SetDirectly);
        }

        return FReply::Handled();
    }
    else
    {
        // Otherwise let the graph handle it, to allow spline interactions to work when they overlap with a comment node
        return FReply::Unhandled();
    }
}

FReply SNStoryGraphHelper_Sequence::OnMouseButtonUp(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent)
{
    // Always update nodes under group
    HandleSelection(bIsSelected, true);

    if ((MouseEvent.GetEffectingButton() == EKeys::LeftMouseButton) && bUserIsDragging)
    {
        bUserIsDragging = false;

        // Resize the node	
        UserSize.X = FMath::RoundToFloat(UserSize.X);
        UserSize.Y = FMath::RoundToFloat(UserSize.Y);

        GetNodeObj()->ResizeNode(UserSize);

        // End resize transaction
        ResizeTransactionPtr.Reset();

        return FReply::Handled().ReleaseMouseCapture();
    }
    return FReply::Unhandled();
}

int32 SNStoryGraphHelper_Sequence::GetSortDepth() const
{
    return -1;
}

void SNStoryGraphHelper_Sequence::HandleSelection(bool bSelected, bool bUpdateNodesInSequence) const
{
    const FVector2D NodeSize = GetDesiredSize();
    // we only want to do this after the comment has a valid desired size
    if (!NodeSize.IsZero())
    {
        if ((!this->bIsSelected && bSelected) || bUpdateNodesInSequence)
        {
            SNStoryGraphHelper_Sequence* MyWidget = const_cast<SNStoryGraphHelper_Sequence*> (this);
            UNStoryGraphHelper_Sequence* Sequence = Cast<UNStoryGraphHelper_Sequence>(GraphNode);

            if (Sequence)
            {
                // Get our geo
                const FVector2D NodePosition = GetPosition();
                const FSlateRect SequenceRect(NodePosition.X, NodePosition.Y, NodePosition.X + NodeSize.X, NodePosition.Y + NodeSize.Y);

                TSharedPtr<SGraphPanel> Panel = MyWidget->GetOwnerPanel();
                FChildren* PanelChildren = Panel->GetAllChildren();
                int32 NumChildren = PanelChildren->Num();
                Cast<UNStoryHelper_Sequence>(Sequence->GetHelper())->ClearBlocks();

                for (int32 NodeIndex = 0; NodeIndex < NumChildren; ++NodeIndex)
                {
                    const TSharedRef<SGraphNode> SomeNodeWidget = StaticCastSharedRef<SGraphNode>(PanelChildren->GetChildAt(NodeIndex));

                    UObject* GraphObject = SomeNodeWidget->GetObjectBeingDisplayed();

                    if (GraphObject != Sequence)
                    {
                        const FVector2D SomeNodePosition = SomeNodeWidget->GetPosition();
                        const FVector2D SomeNodeSize = SomeNodeWidget->GetDesiredSize();

                        const FSlateRect NodeGeometryGraphSpace(SomeNodePosition.X, SomeNodePosition.Y, SomeNodePosition.X + SomeNodeSize.X, SomeNodePosition.Y + SomeNodeSize.Y);
                        if (FSlateRect::IsRectangleContained(SequenceRect, NodeGeometryGraphSpace))
                        {
                            Sequence->AddNode(GraphObject);
                        }
                    }
                }
            }
        }
        bIsSelected = bSelected;
    }
}

void SNStoryGraphHelper_Sequence::OnHelperMoved(const FVector2D& NewPosition, const FVector2D& PositionDelta, FNodeSet& NodeFilter)
{
    SNStoryGraphHelper::OnHelperMoved(NewPosition, PositionDelta, NodeFilter);

    Cast<UNStoryGraph>(GraphNode->GetGraph())->GetStory()->Modify();
    auto* Sequence = Cast<UNStoryGraphHelper_Sequence>(GetStoryGraphHelper());

    // Now update any nodes which are touching the comment but *not* selected
    // Selected nodes will be moved as part of the normal selection code
    TSharedPtr< SGraphPanel > Panel = GetOwnerPanel();

    for (TArray<UObject*>::TConstIterator NodeIt(Sequence->NodesInSequence); NodeIt; ++NodeIt)
    {
        if (UEdGraphNode* Node = Cast<UEdGraphNode>(*NodeIt))
        {
            if (!Panel->SelectionManager.IsNodeSelected(Node) && !NodeFilter.Find(Node->DEPRECATED_NodeWidget.Pin()))
            {
                NodeFilter.Add(Node->DEPRECATED_NodeWidget.Pin());
                Node->Modify();
                Node->NodePosX += PositionDelta.X;
                Node->NodePosY += PositionDelta.Y;

                if (auto* StoryNode = Cast<UNStoryGraphNode>(Node))
                    StoryNode->SetPosition(StoryNode->GetPosition());
                else if (auto* Helper = Cast<UNStoryGraphHelper>(Node))
                    Helper->SetPosition(Helper->GetPosition());
            }
        }
    }
}

FSlateColor SNStoryGraphHelper_Sequence::GetCommentBodyColor() const
{
    return FLinearColor::Yellow;
}

FSlateColor SNStoryGraphHelper_Sequence::GetCommentTitleBarColor() const
{
    const FLinearColor Color = FLinearColor::Yellow * SNSequenceNodeDefs::TitleBarColorMultiplier;
    return FLinearColor(Color.R, Color.G, Color.B);
}