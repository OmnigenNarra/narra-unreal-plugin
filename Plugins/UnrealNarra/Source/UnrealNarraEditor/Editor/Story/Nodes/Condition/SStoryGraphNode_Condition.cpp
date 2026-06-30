#include "SStoryGraphNode_Condition.h"
#include "NarraEditorPCH.h"
#include "Runtime/Story/Blocks/Condition/StoryBlock_Condition.h"
#include "Editor/Story/Nodes/Condition/StoryGraphNode_Condition.h"
#include "Runtime/Fact/NarraFact.h"


#include "GraphEditorSettings.h"
#include "SCommentBubble.h"
#include "IDocumentation.h"
#include "TutorialMetaData.h"
#include "Editor/KismetWidgets/Public/SLevelOfDetailBranchNode.h"
#include "Editor/KismetWidgets/Public/SPinTypeSelector.h"
#include "Editor/Story/Nodes/StoryGraphPins.h"
#include "Editor/Common/NarraStyle.h"

#include "UnrealNarraEditor/Editor/Story/StoryEditor.h"



#define LOCTEXT_NAMESPACE "SNStoryGraphNode_Condition"

struct FNFieldAssetBranchRule : FNFieldAsset
{
    FNFieldAssetBranchRule(UNStoryGraphNode* InNode, int32 InCaseIdx, int32 InRuleIdx) 
        : FNFieldAsset(InNode, InNode->GetBlock(), "", UNFact::StaticClass())
        , CaseIdx(InCaseIdx)
        , RuleIdx(InRuleIdx)
    {}

    virtual void InsertAssetIntoBlock(const FAssetData& Asset) override
    {
        FScopedTransaction const Transaction(FText::FromString(TEXT("Insert Asset into Node")));
        Node->Modify();

        auto* FactData = Cast<UNBranchNodeFactData>(Cast<UNStoryGraphNode_Condition>(Node)->AdditionalData);
        FactData->SetFact(CaseIdx, RuleIdx, Cast<UNFact>(Asset.GetAsset()));

        auto Editor = FUnrealNarraEditorModule::GetEditor<FNStoryEditor>(Node->GetBlock()->GetStory());
        Editor->RefreshOutliner();

        FSlateApplication::Get().DismissMenu(Menu);
    }

    virtual UObject* GetAsset() override
    {
        auto* MyBlock = Cast<UNStoryBlock_Condition>(Block);
        auto* Branch = Cast<UNConditionBranch>(MyBlock->GetImplementation());

        Idx = Branch->GetCases()[CaseIdx]->GetRules()[RuleIdx]->CheckedFactIdx;
        return FNFieldAsset::GetAsset();
    }

    int32 CaseIdx;
    int32 RuleIdx;
};

template<> FText NToText(const TSubclassOf<UNConditionBase>& Class)
{
    FString Name = Class->GetName();
    Name.RemoveFromStart(TEXT("NCondition"));
    return FText::FromString(Name);
}

const TArray<TSharedPtr<TSubclassOf<UNConditionBase>>>& GetConditionTypesForComboBox(UNStoryBlock_Condition* Block)
{
    static TArray<TSharedPtr<TSubclassOf<UNConditionBase>>> ConditionTypes;

    if (!ConditionTypes.Num())
    {
        TArray<UClass*> ConditionTypesRaw;
        GetDerivedClasses(UNConditionBase::StaticClass(), ConditionTypesRaw);

        for (auto* CondClass : ConditionTypesRaw)
            ConditionTypes.Add(MakeShareable(new TSubclassOf<UNConditionBase>(CondClass)));
    }

    return ConditionTypes;
}

TSharedRef<SWidget> SNStoryGraphNode_Condition::CreateNodeContentArea()
{
	auto* Block = Cast<UNStoryBlock_Condition>(GetBlock());
	auto* Impl = Block->GetImplementation();

    NFIELD_Combo_GS(NSID::Node::Condition::MODE, GetConditionTypesForComboBox(Cast<UNStoryBlock_Condition>(GetBlock())),
        TNFieldComboGS<TSubclassOf<UNConditionBase>>::Getter::CreateLambda([this]() { return Cast<UNStoryBlock_Condition>(GetBlock())->GetImplementation()->GetClass(); }),
        TNFieldComboGS<TSubclassOf<UNConditionBase>>::Setter::CreateLambda([this](auto NewClass)
        { 
            Cast<UNStoryBlock_Condition>(GetBlock())->SetConditionClass(NewClass);
            GetStoryNode()->PostInitialize();
            GetStoryNode()->GetGraph()->NotifyGraphChanged(); 
        })
    );

    ContentPinBox = SNew(SVerticalBox);

	if (Impl->IsA(UNConditionSwitch::StaticClass()))
	{
		return CreateNodeContentArea_Switch();
	}
	else if (Impl->IsA(UNConditionBranch::StaticClass()))
	{
		return CreateNodeContentArea_Branch();
	}
	else if (Impl->IsA(UNConditionRandom::StaticClass()))
	{
		return CreateNodeContentArea_Random();
	}
    else if (Impl->IsA(UNConditionDoN::StaticClass()))
    {
        return CreateNodeContentArea_DoN();
    }
    else if (Impl->IsA(UNConditionIterate::StaticClass()))
    {
        return CreateNodeContentArea_Iterate();
    }

	checkNoEntry();
	return SNew(SBox);
}

void SNStoryGraphNode_Condition::AddPin(const TSharedRef<SGraphPin>& PinToAdd)
{
	const UEdGraphPin* PinObj = PinToAdd->GetPinObj();

	if (PinToAdd->GetDirection() == EEdGraphPinDirection::EGPD_Input)
	{
		LeftNodeBox->AddSlot()
			.HAlign(HAlign_Left)
			.VAlign(VAlign_Center)
			.Padding(0, 5, 0, 5)
			[
				PinToAdd
			];

		InputPins.Add(PinToAdd);
	}
	else // Direction == EEdGraphPinDirection::EGPD_Output
	{
		if (!PinObj->bAdvancedView)
		{
			RightNodeBox->AddSlot()
				.HAlign(HAlign_Right)
				.VAlign(VAlign_Center)
				.Padding(5, 0, 5, 0)
				[
					PinToAdd
				];
		}
		else
		{
			auto* Node = Cast<UNStoryGraphNode>(PinObj->GetOwningNode());
			auto* Block = Cast<UNStoryBlock_Condition>(Node->GetBlock());
			if (!Block->GetImplementation()->IsA(UNConditionSwitch::StaticClass()))
				return;

			int32 CaseIdx = RightNodeBox->NumSlots() - 1;

			RightNodeBox->AddSlot()
				.HAlign(HAlign_Right)
				.VAlign(VAlign_Center)
				[
					SNew(SHorizontalBox)
					+ SHorizontalBox::Slot()
					.AutoWidth()
					.HAlign(HAlign_Right)
					[
						SNew(SEditableTextBox)
                        .Font(FCoreStyle::GetDefaultFontStyle("Normal", 10))
                        .MinDesiredWidth(20)
                        .BackgroundColor(FLinearColor::Transparent)
                        .ForegroundColor(FLinearColor::White)
                        .SelectAllTextWhenFocused(true)
						.Text_Lambda([PinObj, CaseIdx]()
						{
							auto* Node = Cast<UNStoryGraphNode>(PinObj->GetOwningNode());
							auto* Block = Cast<UNStoryBlock_Condition>(Node->GetBlock());
							auto* SwitchImpl = Cast<UNConditionSwitch>(Block->GetImplementation());
							return FText::FromString(SwitchImpl->GetCases()[CaseIdx]);
						})
						.OnTextCommitted_Lambda([PinObj, CaseIdx](const FText& NewValue, ETextCommit::Type)
						{
                            auto* Node = Cast<UNStoryGraphNode>(PinObj->GetOwningNode());
                            auto* Block = Cast<UNStoryBlock_Condition>(Node->GetBlock());
							auto* SwitchImpl = Cast<UNConditionSwitch>(Block->GetImplementation());

							if (NewValue.ToString() == SwitchImpl->GetCases()[CaseIdx])
								return;

							FScopedTransaction const Transaction(LOCTEXT("StoryEditMultibranch", "Change Output Pin Name"));
							Node->Modify();

							SwitchImpl->SetCase(CaseIdx, NewValue.ToString().Left(20));
						})
					]
					+ SHorizontalBox::Slot()
					.AutoWidth()
					.Padding(0,0,5,0)
					[
						PinToAdd
					]
				];
		}

		OutputPins.Add(PinToAdd);
	}
}

void SNStoryGraphNode_Condition::AddContentPin(TSharedRef<SGraphPin> PinToAdd)
{
    auto* PinObj = PinToAdd->GetPinObj();

    // PhantomAdd
    if (!PinObj->bAdvancedView)
    {
        ContentPinBox->AddSlot()
            .HAlign(HAlign_Right)
            .VAlign(VAlign_Center)
            .Padding(5, 0, 5, 0)
            [
                PinToAdd
            ];
    }
    else // Case Pin
    {
        auto* Node = Cast<UNStoryGraphNode>(PinObj->GetOwningNode());
        auto* Block = Cast<UNStoryBlock_Condition>(Node->GetBlock());
        if (!Block->GetImplementation()->IsA(UNConditionSwitch::StaticClass()))
            return;

        int32 CaseIdx = ContentPinBox->NumSlots();

        ContentPinBox->AddSlot()
            .HAlign(HAlign_Right)
            .VAlign(VAlign_Center)
            [
                SNew(SHorizontalBox)
                + SHorizontalBox::Slot()
                .HAlign(HAlign_Right)
                .AutoWidth()
                [
                    SNew(SBox)
                    //.MaxDesiredWidth(30)
                    [
                        SNew(SEditableTextBox)
                        .Font(FCoreStyle::GetDefaultFontStyle("Normal", 10))
                        .MinDesiredWidth(20)
                        .BackgroundColor(FLinearColor::Transparent)
                        .ForegroundColor(FLinearColor::White)
                        .SelectAllTextWhenFocused(true)
                        .Text_Lambda([PinObj, CaseIdx]()
                        {
                            auto* Node = Cast<UNStoryGraphNode>(PinObj->GetOwningNode());
                            auto* Block = Cast<UNStoryBlock_Condition>(Node->GetBlock());
                            auto* SwitchImpl = Cast<UNConditionSwitch>(Block->GetImplementation());
                            return FText::FromString(SwitchImpl->GetCases()[CaseIdx]);
                        })
                        .OnTextCommitted_Lambda([PinObj, CaseIdx](const FText& NewValue, ETextCommit::Type)
                        {
                            auto* Node = Cast<UNStoryGraphNode>(PinObj->GetOwningNode());
                            auto* Block = Cast<UNStoryBlock_Condition>(Node->GetBlock());
                            auto* SwitchImpl = Cast<UNConditionSwitch>(Block->GetImplementation());

                            if (NewValue.ToString() == SwitchImpl->GetCases()[CaseIdx])
                                return;

                            FScopedTransaction const Transaction(LOCTEXT("StoryEditMultibranch", "Change Output Pin Name"));
                            Node->Modify();

                            SwitchImpl->SetCase(CaseIdx, NewValue.ToString().Left(20));
                        })
                    ]
                ]
                + SHorizontalBox::Slot()
                .HAlign(HAlign_Right)
                .Padding(0, 0, 5, 0)
                [
                    PinToAdd
                ]
            ];
    }

    OutputPins.Add(PinToAdd);
}

FMargin SNStoryGraphNode_Condition::GetContentPadding() const
{
    return FMargin(10, 10, 0, 10);
}

TSharedRef<SWidget> SNStoryGraphNode_Condition::CreateNodeContentArea_Branch()
{
    auto* Block = Cast<UNStoryBlock_Condition>(GetBlock());
    auto* Impl = Cast<UNConditionBranch>(Block->GetImplementation());

	auto AddButton = CreateAddOrRemoveButton(true);
	AddButton->SetContent(
		SNew(SHorizontalBox)
		+ SHorizontalBox::Slot()
		.AutoWidth()
		.VAlign(VAlign_Center)
		[
			AddButton->GetContent()
		]
		+ SHorizontalBox::Slot()
		.VAlign(VAlign_Center)
		.Padding(10, 0, 0, 0)
		[
			SNew(STextBlock)
			.Text(FText::FromString("Add new case"))
			.Font(FNarraStyle::Get()->GetFontStyle("LR14"))
			.ColorAndOpacity(FNarraStyle::Get()->C_RecordLabel)
		]);

	AddButton->SetOnClicked(FOnClicked::CreateLambda([this]()
	{
        FScopedTransaction const Transaction(LOCTEXT("StoryEditBranchAddCase", "Change Branch Add Case"));
        GetStoryNode()->Modify();

		Cast<UNConditionBranch>(Cast<UNStoryBlock_Condition>(GetBlock())->GetImplementation())->AddCase();
        GetAdditionalData<UNBranchNodeFactData>()->OnAddCase();

		static int32 DetailIdx = 0;
		auto* Block = Cast<UNStoryBlock_Condition>(GetBlock());
		auto* Impl = Cast<UNConditionBranch>(Block->GetImplementation());
		UEdGraphNode::FCreatePinParams Params;
		Params.Index = GetPinIndex(GetStoryNode()->GetOutputPin(Pins::OutDefault)) + 1 + Impl->GetCases().Num();
		GetStoryNode()->CreateOutputPin(UNStoryGraphSchema::PC_ContentExec, FString::Printf(TEXT("case_a%d"), ++DetailIdx), FString(), Params);

		UpdateGraphNode();
		return FReply::Handled();
	}));

	TSharedPtr<SVerticalBox> MainContentBox = SNew(SVerticalBox)
		+ SVerticalBox::Slot()
		.Padding(6, 0, 0, FNarraStyle::Get()->PV_AdvancedContent * 0.5f)
		.AutoHeight()
		[
			SNew(STextBlock)
			.Text(FText::FromString("Conditions"))
			.Font(FNarraStyle::Get()->GetFontStyle("LR12"))
			.ColorAndOpacity(FNarraStyle::Get()->C_RecordLabel)
		]
		+ SVerticalBox::Slot()
		.AutoHeight()
		[
			MakeContentArea()
		];

	for (int32 i=0; i<Impl->GetCases().Num(); ++i)
		MainContentBox->AddSlot()
        .AutoHeight()
		[
			CreateBranchCase(i)
		];

	MainContentBox->AddSlot()
		.Padding(0, 0, 0, FNarraStyle::Get()->PV_AdvancedContent)
		.AutoHeight()
		[
			AddButton
		];

	return MainContentBox.ToSharedRef();
}

TSharedRef<SWidget> SNStoryGraphNode_Condition::CreateNodeContentArea_Switch()
{
    NFIELD_Asset(NSID::Node::Condition::CHECKED_FACT, UNFact::StaticClass());

    auto* Block = Cast<UNStoryBlock_Condition>(GetBlock());
    auto* Impl = Cast<UNConditionSwitch>(Block->GetImplementation());

    // Case pins
    for (int32 i = 0; i < Impl->GetCases().Num(); ++i)
    {
        auto* Pin = GetPinFromDirIndex(GetStoryNode(), i + 1, EGPD_Output);
        TSharedRef<SGraphPin> NewPin = MakePinWidget(Pin);
        AddContentPin(NewPin);
    }

    // Phantom add
    TSharedRef<SGraphPin> NewPin = MakePinWidget(GetStoryNode()->GetOutputPin(Pins::OutPhantom));
    AddContentPin(NewPin);

    // Final content
    return SNew(SHorizontalBox)
        + SHorizontalBox::Slot()
        .AutoWidth()
        [
            MakeContentArea()
        ]
        + SHorizontalBox::Slot()
        .VAlign(VAlign_Center)
        .Padding(20, 0, 0, 0)
        [
            ContentPinBox.ToSharedRef()
        ];
}

TSharedRef<SWidget> SNStoryGraphNode_Condition::CreateNodeContentArea_Random()
{
    return MakeContentArea();
}

TSharedRef<SWidget> SNStoryGraphNode_Condition::CreateNodeContentArea_Iterate()
{
    return MakeContentArea();
}

TSharedRef<SWidget> SNStoryGraphNode_Condition::CreateNodeContentArea_DoN()
{
    NFIELD_GS(NSID::Node::Condition::PASSES,
        TNFieldGS<int32>::Getter::CreateLambda([this]() { return Cast<UNConditionDoN>(Cast<UNStoryBlock_Condition>(GetBlock())->GetImplementation())->GetNumPasses(); }),
        TNFieldGS<int32>::Setter::CreateLambda([this](auto NewValue)
        {
            auto* Impl = Cast<UNConditionDoN>(Cast<UNStoryBlock_Condition>(GetBlock())->GetImplementation());
            Impl->SetNumPasses(FMath::Clamp(NewValue, 1, INT_MAX));
        }));

    return MakeContentArea();
}

TSharedRef<SWidget> SNStoryGraphNode_Condition::CreateBranchCase(int32 CaseIdx)
{
	static const float& LabelRightPadding = FNarraStyle::Get()->PH_LabelValueSpacing;
	static const float& ValueLeftPadding = FNarraStyle::Get()->PH_LabelValueSpacing;

	const auto& CompareOps = GET_ENUMS_FOR_COMBO_BOX(ENBranchCompareOp);
	const auto& JunctionOps = GET_ENUMS_FOR_COMBO_BOX(ENBranchJunctionOp);

	static UEnum* const JunctionEnum = FindObjectChecked<UEnum>(ANY_PACKAGE, TEXT("ENBranchJunctionOp"));
	static UEnum* const CompareEnum = FindObjectChecked<UEnum>(ANY_PACKAGE, TEXT("ENBranchCompareOp"));

	auto GetCase = [this, CaseIdx]()
	{
		auto* Block = Cast<UNStoryBlock_Condition>(GetBlock());
		auto* Impl = Cast<UNConditionBranch>(Block->GetImplementation());
		return Impl->GetCases()[CaseIdx];
	};

	TSharedPtr<SGridPanel> Content = SNew(SGridPanel);

	static const float Widths[4] = { 80, 100, 100, 100 };

	for (int32 i = 0; i < GetCase()->GetRules().Num(); ++i)
	{
		auto& Rule = GetCase()->GetRules()[i];

		auto RemoveButton = CreateAddOrRemoveButton(false);
        RemoveButton->SetVisibility(i > 0 ? EVisibility::Visible : EVisibility::Hidden);
		RemoveButton->SetOnClicked(FOnClicked::CreateLambda([this, i, GetCase, CaseIdx]()
		{
            FScopedTransaction const Transaction(LOCTEXT("StoryEditBranchRemoveRule", "Change Branch Remove Rule"));
            GetStoryNode()->Modify();

			GetCase()->RemoveRule(i);
            GetAdditionalData<UNBranchNodeFactData>()->OnRemoveRule(CaseIdx, i);

			if (!GetCase()->GetRules().Num())
			{
				auto* Block = Cast<UNStoryBlock_Condition>(GetBlock());
				auto* Impl = Cast<UNConditionBranch>(Block->GetImplementation());
				Impl->RemoveCase(CaseIdx);
                GetAdditionalData<UNBranchNodeFactData>()->OnRemoveCase(CaseIdx);

				auto* PinToRemove = GetPinFromDirIndex(GetStoryNode(), CaseIdx + 1, EGPD_Output);
				GetStoryNode()->GetGraph()->GetSchema()->BreakPinLinks(*PinToRemove, false);
				GetStoryNode()->RemovePin(PinToRemove);
			}

			UpdateGraphNode();
			return FReply::Handled();
		}));

		// Junction operator
		Content->AddSlot(0, i)
	    .Padding(0, 0, 0, FNarraStyle::Get()->PV_AdvancedContent * 0.5f)
		.HAlign(HAlign_Left)
		[
			SNew(SBorder)
			.BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeAdvancedRecordBg"))
			[
				SNew(SBorder)
				.Padding(1)
				.BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeAdvancedRecordValueBg"))
                .Visibility(i > 0 ? EVisibility::Visible : EVisibility::Hidden)
		    	[
			    	SNew(SBox)
					.WidthOverride(Widths[0])
					.HeightOverride(FNarraStyle::Get()->SV_AdvancedRecord)
					.VAlign(VAlign_Center)
					.HAlign(HAlign_Center)
					[
						SNew(SComboBox<TSharedPtr<ENBranchJunctionOp>>)
						.ForegroundColor(FNarraStyle::Get()->GetSlateColor("Color.ComboBoxArrow"))
						.ComboBoxStyle(FNarraStyle::Get(), "ComboBox")
						.OptionsSource(&JunctionOps)
						.OnSelectionChanged_Lambda([this, i, GetCase](TSharedPtr<ENBranchJunctionOp> Operator, ESelectInfo::Type SelectInfo)
						{
                             FScopedTransaction const Transaction(LOCTEXT("StoryEditBranchOperator", "Change Branch Junction operator"));
                             GetStoryNode()->Modify();
                             GetCase()->SetJunctionOperator(i-1, *Operator);
					    })
						.OnGenerateWidget_Lambda([](TSharedPtr<ENBranchJunctionOp> Operator)
						{
							return SNew(STextBlock)
								.Text(JunctionEnum->GetDisplayNameTextByValue(static_cast<int64>(*Operator)))
								.Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeContent))
								.ColorAndOpacity(FNarraStyle::Get()->C_RecordValue);
						})
						.InitiallySelectedItem(i>0 ? JunctionOps[static_cast<int32>(GetCase()->GetJunctionOps()[i-1])] : nullptr)
						.Content()
						[
							SNew(STextBlock)
							.Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeContent))
							.ColorAndOpacity(FNarraStyle::Get()->C_RecordValue)
							.Text_Lambda([this, i, GetCase]()
							{
								return i>0 ? JunctionEnum->GetDisplayNameTextByValue(static_cast<int64>(GetCase()->GetJunctionOps()[i-1])) : FText::GetEmpty();
							})
						]
					]
				]
			]
		];

        int32 FieldIdx = Fields.Add(MakeShareable(new FNFieldAssetBranchRule(GetStoryNode(), CaseIdx, i)));

		// Checked Fact
		Content->AddSlot(1, i)
		.Padding(0, 0, 0, FNarraStyle::Get()->PV_AdvancedContent * 0.5f)
		.HAlign(HAlign_Left)
		[
			SNew(SBorder)
			.BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeAdvancedRecordBg"))
			[
				SNew(SBorder)
				.Padding(1)
				.BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeAdvancedRecordValueBg"))
				[
					SNew(SBox)
					.WidthOverride(Widths[1])
					.HeightOverride(FNarraStyle::Get()->SV_AdvancedRecord)
					.VAlign(VAlign_Center)
					.HAlign(HAlign_Center)
					[
                        Fields[FieldIdx]->CreateFieldWidget()
					]
				]
			]
		];

		// Compare operator
		Content->AddSlot(2, i)
		.Padding(0, 0, 0, FNarraStyle::Get()->PV_AdvancedContent * 0.5f)
		.HAlign(HAlign_Left)
		.HAlign(HAlign_Center)
		[
			SNew(SBorder)
			.BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeAdvancedRecordBg"))
			[
				SNew(SBorder)
				.Padding(1)
				.BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeAdvancedRecordValueBg"))
				[
					SNew(SBox)
					.WidthOverride(Widths[2])
					.HeightOverride(FNarraStyle::Get()->SV_AdvancedRecord)
					.VAlign(VAlign_Fill)
					[
						SNew(SComboBox<TSharedPtr<ENBranchCompareOp>>)
						.ForegroundColor(FNarraStyle::Get()->GetSlateColor("Color.ComboBoxArrow"))
						.ComboBoxStyle(FNarraStyle::Get(), "ComboBox")
						.OptionsSource(&CompareOps)
						.OnSelectionChanged_Lambda([this, i, GetCase](TSharedPtr<ENBranchCompareOp> Operator, ESelectInfo::Type SelectInfo)
						{
                            FScopedTransaction const Transaction(LOCTEXT("StoryEditBranchSelection", "Change Branch Selection"));
                            GetStoryNode()->Modify();

							GetCase()->SetCompareOperator(i, *Operator);
							UpdateGraphNode();
						})
						.OnGenerateWidget_Lambda([](TSharedPtr<ENBranchCompareOp> Operator)
						{
							return SNew(STextBlock)
								.Text(CompareEnum->GetDisplayNameTextByValue(static_cast<int64>(*Operator)))
								.Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeContent))
								.ColorAndOpacity(FNarraStyle::Get()->C_RecordValue);
						})
						.InitiallySelectedItem(CompareOps[static_cast<int32>(GetCase()->GetRules()[i]->CompareOp)])
						.Content()
						[
							SNew(STextBlock)
							.Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeContent))
							.ColorAndOpacity(FNarraStyle::Get()->C_RecordValue)
							.Text_Lambda([this, i, GetCase]()
							{
								return CompareEnum->GetDisplayNameTextByValue(static_cast<int64>(GetCase()->GetRules()[i]->CompareOp));
							})
						]
					]
				]
			]
		];

		auto ValueTextLambda = [&Rule]()
			{
				if (Rule->bHasFactRequirement)
					return FText::FromString(Rule->RequirementFact.LoadSynchronous()->GetName());
				else
					return FText::FromString(Rule->RequirementValue);
			};

		// Requirement
		Content->AddSlot(3, i)
		.Padding(0, 0, 0, FNarraStyle::Get()->PV_AdvancedContent * 0.5f)
		.HAlign(HAlign_Left)
		[
			SNew(SBorder)
			.BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeAdvancedRecordBg"))
			[
				SNew(SBorder)
				.Padding(1)
                .Visibility(GetCase()->GetRules()[i]->CompareOp != ENBranchCompareOp::Exists ? EVisibility::Visible : EVisibility::Hidden)
				.BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeAdvancedRecordValueBg"))
				[
					SNew(SBox)
					.WidthOverride(Widths[3])
					.HeightOverride(FNarraStyle::Get()->SV_AdvancedRecord)
					.VAlign(VAlign_Center)
					[
                        SNew(SVerticalBox)
                        .RenderTransform(FTransform2D(FVector2D(0, 1)))
                        + SVerticalBox::Slot()
                        .AutoHeight()
                        [
						    SNew(SEditableTextBox)
						    .BackgroundColor(FSlateColor(FLinearColor::Transparent))
						    .ForegroundColor(Rule->bHasFactRequirement ? FLinearColor::Yellow : FNarraStyle::Get()->C_RecordValue)
						    .Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeContent))
						    .Text_Lambda(ValueTextLambda)
						    .ToolTipText_Lambda(ValueTextLambda)
						    .OnTextCommitted_Lambda([this, i, GetCase](const FText& NewValue, ETextCommit::Type)
						    {
                                const TArray<UNBranchRule*>& Rules = GetCase()->GetRules();
                                UNBranchRule* Rule = Rules[i];
    
                                if (auto* Fact = FindAssetByName<UNFact>(NewValue.ToString()))
                                {
                                    if (Rule->bHasFactRequirement && Rule->RequirementFact == Fact)
                                        return;
                                }
                                else
                                {
                                    if (!Rule->bHasFactRequirement && Rule->RequirementValue == NewValue.ToString())
                                        return;
                                }

                                FScopedTransaction const Transaction(LOCTEXT("StoryEditBranchRuleValue", "Change Branch Rule Value"));
                                GetStoryNode()->Modify();
                                GetCase()->SetRuleRequiredValue(i, NewValue.ToString().Left(30));
							    UpdateGraphNode();
						    })
                        ]
                        + SVerticalBox::Slot()
                        .AutoHeight()
                        [
                            SNew(SSeparator)
                            .Orientation(Orient_Horizontal)
                        ]
					]
				]
			]
		];

		// Button to remove row
        Content->AddSlot(4, i)
		    .Padding(0, 0, 0, FNarraStyle::Get()->PV_AdvancedContent * 0.5f)
		    .HAlign(HAlign_Fill)
		    .VAlign(VAlign_Fill)
		    [
    			SNew(SBorder)
			    .BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeAdvancedRecordBg"))
			    [
    				RemoveButton
			    ]
		    ];
	}

	auto AddButton = CreateAddOrRemoveButton(true);
	AddButton->SetContent(
		SNew(SHorizontalBox)
		+ SHorizontalBox::Slot()
		.AutoWidth()
		.VAlign(VAlign_Center)
		[
			AddButton->GetContent()
		]
		+ SHorizontalBox::Slot()
		.VAlign(VAlign_Center)
		.Padding(10, 0, 0, 0)
		[
			SNew(STextBlock)
			.Text(FText::FromString("Add new rule"))
			.Font(FNarraStyle::Get()->GetFontStyle("LR14"))
			.ColorAndOpacity(FNarraStyle::Get()->C_RecordLabel)
		]);

	AddButton->SetOnClicked(FOnClicked::CreateLambda([this, GetCase, CaseIdx]()
	{
        FScopedTransaction const Transaction(LOCTEXT("StoryEditBranchAddCondition", "Change Branch Add Rule"));
        GetStoryNode()->Modify();

		GetCase()->AddRule();
        GetAdditionalData<UNBranchNodeFactData>()->OnAddRule(CaseIdx);

		UpdateGraphNode();
		return FReply::Handled();
	}));

    auto RemoveCaseButton = CreateAddOrRemoveButton(false);
    RemoveCaseButton->SetOnClicked(FOnClicked::CreateLambda([this, CaseIdx]()
	{
        FScopedTransaction const Transaction(LOCTEXT("StoryEditBranchRemoveCase", "Remove Branch Case"));
        GetStoryNode()->Modify();

        auto* Block = Cast<UNStoryBlock_Condition>(GetBlock());
        auto* Impl = Cast<UNConditionBranch>(Block->GetImplementation());
        Impl->RemoveCase(CaseIdx);
        GetAdditionalData<UNBranchNodeFactData>()->OnRemoveCase(CaseIdx);

		UpdateGraphNode();
		return FReply::Handled();
	}));

	TSharedPtr<SVerticalBox> MainContentBox = SNew(SVerticalBox)
        + SVerticalBox::Slot()
        .Padding(5)
        .AutoHeight()
        [
            SNew(SSeparator)
            .Orientation(Orient_Horizontal)
        ]
        + SVerticalBox::Slot()
        .Padding(5, 0, 0, 5)
        .AutoHeight()
        [
            SNew(SHorizontalBox)
            + SHorizontalBox::Slot()
            .HAlign(HAlign_Left)
            [
                SNew(SEditableText)
                .SelectAllTextWhenFocused(true)
                .Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeContent))
                .ColorAndOpacity(FNarraStyle::Get()->C_RecordLabel)
                .Text_Lambda([GetCase]() { return FText::FromString(GetCase()->GetDisplayName()); })
                .OnTextCommitted_Lambda([this, GetCase](const FText& NewValue, ETextCommit::Type)
			    {
                    FScopedTransaction const Transaction(LOCTEXT("StoryEditBranchCaseName", "Change Branch case name"));
                    GetStoryNode()->Modify();
    
                    GetCase()->SetDisplayName(NewValue.ToString());
			    })
            ]
            + SHorizontalBox::Slot()
            .HAlign(HAlign_Right)
            [
                RemoveCaseButton
            ]
        ]
		+ SVerticalBox::Slot()
		.Padding(5, 0, 0, 5)
		.AutoHeight()
		[
			Content.ToSharedRef()
		]
		+ SVerticalBox::Slot()
		.AutoHeight()
		[
			AddButton
		]
        + SVerticalBox::Slot()
        .AutoHeight()
        .Padding(5)
        [
            SNew(SSeparator)
            .Orientation(Orient_Horizontal)
        ];

    auto* Pin = GetPinFromDirIndex(GetStoryNode(), CaseIdx + 1, EGPD_Output);
    TSharedRef<SGraphPin> NewPin = MakePinWidget(Pin);
    AddContentPin(NewPin);

    return SNew(SHorizontalBox)
        + SHorizontalBox::Slot()
        .AutoWidth()
        [
            MainContentBox.ToSharedRef()
        ]
        + SHorizontalBox::Slot()
        .HAlign(HAlign_Fill)
        [
            SNew(SSpacer)
        ]
        + SHorizontalBox::Slot()
        .AutoWidth()
        .VAlign(VAlign_Center)
        .Padding(10, 0, 0, 0)
        [
            OutputPins.Last()
        ];
}

#undef LOCTEXT_NAMESPACE

