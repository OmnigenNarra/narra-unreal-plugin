//$ Copyright 2015-18, Code Respawn Technologies Pvt Ltd - All Rights Reserved $//

#include "SStoryGraphNode.h"
#include "NarraEditorPCH.h"

#include "AssetRegistryModule.h"
#include "AssetThumbnail.h"
#include "GraphEditor.h"
#include "Widgets/Input/SNumericEntryBox.h"
#include "Widgets/Text/SInlineEditableTextBlock.h"
#include "StoryGraphPins.h"
#include "SNodePanel.h"
#include "Editor/Story/SStoryGraphPanel.h"

#include "SLevelOfDetailBranchNode.h"
#include "Widgets/SToolTip.h"
#include "IDocumentation.h"
#include "TutorialMetaData.h"

#include "IContentBrowserSingleton.h"
#include "Editor/Common/SAssetMenuThumbnail.h"
#include "Editor/Common/SAssetSearchBox.h"
#include "Editor/Common/NarraStyle.h"
#include "Runtime/Story/Blocks/Condition/StoryBlock_Condition.h"
#include "Runtime/Story/Blocks/Story/StoryBlock_Story.h"
#include "Runtime/Narra.h"
#include "Editor/Story/StoryEditor.h"
#include "Editor/Story/Details/SDetails.h"

#include "Runtime/Entity/NarraEntity.h"
#include "Engine/AssetManager.h"

#include "SGraphPanel.h"
#include "Widgets/Layout/SScaleBox.h"
#include "Editor.h"

#include "UnrealEdGlobals.h"
#include "Editor/UnrealEdEngine.h"
#include "Editor/Common/StoryNodeDragDropOp.h"

#define LOCTEXT_NAMESPACE "SNStoryGraphNode"

void SNComponentButton::Construct(FArguments InArgs, UNStoryBlock* InComponentBlock)
{
    bPressed = false;
    ComponentBlock = InComponentBlock;

    SBox::Construct(SBox::FArguments()
    [
        InArgs._Content.Widget
    ]);
}

FReply SNComponentButton::OnMouseButtonDown(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent)
{
    if (!bPressed)
    {
        bPressed = true;

        auto DetailsView = FUnrealNarraEditorModule::GetEditor<FNStoryEditor>(ComponentBlock->GetStory())->GetDetailsView();
        if (DetailsView)
            DetailsView->SetBlock(ComponentBlock);
    }

    return SBox::OnMouseButtonDown(MyGeometry, MouseEvent);
}

FReply SNComponentButton::OnMouseButtonUp(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent)
{
    bPressed = false;
    return SBox::OnMouseButtonUp(MyGeometry, MouseEvent);
}

void SNStoryGraphNode::UpdateGraphNode()
{
    if (GetBlock() == nullptr) return;

	InputPins.Empty();
	OutputPins.Empty();
	
	// Reset variables that are going to be exposed, in case we are refreshing an already setup node.
	RightNodeBox.Reset();
	LeftNodeBox.Reset();
    ContentPinBox.Reset();

	//
	//             ________________________
	//          ->| NodeType			   |
	//			->| TITLE				   |
	//            |------------------------|
	//            +>      Description      +>
	//            +>		CONTENT		   +>
	//            +>                       +>
	//            |------------------------|
	//			  |		  VALIDATION       |
	//			  |________________________|

	TSharedPtr<SVerticalBox> MainVerticalBox;

	SetupErrorReporting();

	static UEnum* const TractionEnum = FindObjectChecked<UEnum>(ANY_PACKAGE, TEXT("ENNodeTraction"));

	TSharedPtr<SNodeTitle> NodeTitle = SNew(SNodeTitle, GraphNode);

	const FSlateColor& HeaderFontColor = GetStoryNode()->InvertHeaderTextColor() 
		? FNarraStyle::Get()->C_HeaderInverted 
		: FNarraStyle::Get()->C_Header;

	SAssignNew(MainVerticalBox, SVerticalBox)
	+ SVerticalBox::Slot()
	[
		// Header
		SNew(SBorder)
		.BorderImage(GetHeaderImage())
		[
            SNew(SHorizontalBox)
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.HAlign(HAlign_Left)
			[
				// Left node box
				SAssignNew(LeftNodeBox, SVerticalBox)
			]
            + SHorizontalBox::Slot()
			.AutoWidth()
			.HAlign(HAlign_Fill)
			[
			    // Header content
			    SNew(SVerticalBox)
			    + SVerticalBox::Slot()
			    .AutoHeight()
			    .HAlign(HAlign_Fill)
			    [
    				SNew(SBox)
				    .Padding(FMargin(FNarraStyle::Get()->PH_HeaderLeft, FNarraStyle::Get()->PV_HeaderTopToTypeName, FNarraStyle::Get()->PH_HeaderRight, FNarraStyle::Get()->PV_TypeNameToNodeName))
				    .RenderTransform(FVector2D(4, 0))
				    [
    					SNew(STextBlock)
					    .Text_Lambda([this]() { return GetStoryNode()->GetNodeTitle(ENodeTitleType::MenuTitle); })
					    .Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeType))
					    .ColorAndOpacity(HeaderFontColor)
				    ]
			    ]
			    + SVerticalBox::Slot()
			    .AutoHeight()
			    .HAlign(HAlign_Fill)
			    [
				    SNew(SBox)
				    .Padding(FMargin(FNarraStyle::Get()->PH_HeaderLeft, 0, FNarraStyle::Get()->PH_HeaderRight, 10))
				    [
    					SNew(SHorizontalBox)
					    + SHorizontalBox::Slot()
					    .HAlign(HAlign_Left)
					    .AutoWidth()
					    [
						    SAssignNew(NodeTitleBox, SBorder)
						    .BorderBackgroundColor_Lambda([this]() { return NodeTitleBox->IsHovered() || InlineEditableText->HasKeyboardFocus() ? FLinearColor::White : FLinearColor::Transparent; })
						    [
    							SAssignNew(InlineEditableText, SInlineEditableTextBlock)
							    .Text_Lambda([this]() { return FText::FromString(GetBlock()->GetEditorName()); })
							    .Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeName))
							    .ColorAndOpacity(HeaderFontColor)
                                .IsReadOnly_Lambda([this]() { return !GetOwnerPanel()->SelectionManager.IsNodeSelected(GetStoryNode()); })
							    .OnTextCommitted_Lambda([this](const FText& NewText, ETextCommit::Type)
                                {
                                    if (NewText.ToString() == GetBlock()->GetEditorName())
                                        return;
    
                                    const FScopedTransaction Transaction(LOCTEXT("StoryEditModifyWidget", "Rename Node"));
                                    GetBlock()->SetEditorName(NewText.ToString().Left(30));
                                })
						    ]
					    ]
					    + SHorizontalBox::Slot()
					    .HAlign(HAlign_Left)
					    .AutoWidth()
					    [
    						SNew(STextBlock)
						    .Text(GetStoryNode()->GetTraction() == ENNodeTraction::Hidden ? FText::GetEmpty() : TractionEnum->GetDisplayNameTextByValue(static_cast<int64>(GetStoryNode()->GetTraction())))
					    ]
				    ]
			    ]
			    + SVerticalBox::Slot()
			    .AutoHeight()
			    .HAlign(HAlign_Fill)
			    [
    				SNew(SBox)
				    .Padding(FMargin(FNarraStyle::Get()->PH_HeaderLeft, 0, FNarraStyle::Get()->PH_HeaderRight, FNarraStyle::Get()->PV_Node_NameToHeaderBottom))
                    .Visibility_Lambda([this]() { return GetBlock()->GetTags().Num() ? EVisibility::Visible : EVisibility::Collapsed; })
				    [
    					SAssignNew(TagBox, SHorizontalBox)
				    ]
			    ]
                + SVerticalBox::Slot()
			    .AutoHeight()
			    .HAlign(HAlign_Fill)
			    [
    				SNew(SBox)
				    .Padding(FMargin(FNarraStyle::Get()->PH_HeaderLeft, 0, FNarraStyle::Get()->PH_HeaderRight, FNarraStyle::Get()->PV_Node_NameToHeaderBottom))
                    .Visibility_Lambda([this]() { return GetBlock()->GetTriggerTags().Num() ? EVisibility::Visible : EVisibility::Collapsed; })
				    [
    					SAssignNew(TriggerTagBox, SHorizontalBox)
				    ]
			    ]
		    ]
            + SHorizontalBox::Slot()
            .HAlign(HAlign_Right)
            [
                // Right node box
                SAssignNew(RightNodeBox, SVerticalBox)
            ]
        ]
	];

	for (auto&& BlockTag : GetBlock()->GetTags())
	{
		TagBox->AddSlot()
		.AutoWidth()
		.HAlign(HAlign_Right)
		.VAlign(VAlign_Center)
		.Padding(5, 0)
		[
			SNew(SBorder)
			.BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeAdvancedRecordValueBg"))
			[	
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot()
				.AutoWidth()
				.VAlign(VAlign_Center)
				.Padding(5, 0)
				[
					SNew(SEditableText)
					.Text(FText::FromString(BlockTag))
					.Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeType))
					.ColorAndOpacity(FLinearColor::White)
                    .MinDesiredWidth(20.0f)
					.OnTextCommitted_Lambda([this, BlockTag](const FText& NewValue, ETextCommit::Type CommitInfo)
					{
                        FScopedTransaction const Transaction(LOCTEXT("StoryEditRenameTag", "Rename Tag"));

                        // Rename all instances of the tag to the new value
                        for (auto* Node : GetStoryNode()->GetGraph()->Nodes)
                        {
                            auto* StoryNode = Cast<UNStoryGraphNode>(Node);
                            if (!StoryNode)
                                continue;

                            if (!StoryNode->GetBlock()->GetTags().Contains(BlockTag) && !StoryNode->GetBlock()->GetTriggerTags().Contains(BlockTag))
                                continue;

                            StoryNode->Modify();
                            StoryNode->GetBlock()->RenameTag(BlockTag, NewValue.ToString().Left(20));
                            StoryNode->OnNodeChanged.ExecuteIfBound();
                        }
					})
				]
				+ SHorizontalBox::Slot()
				.AutoWidth()
				[
					SNew(SButton)
					.OnClicked_Lambda([this, BlockTag]()
					{
                        FScopedTransaction const Transaction(LOCTEXT("StoryEditRemoveTag", "Remove Tag"));
                        GetStoryNode()->Modify();

						GetBlock()->RemoveTag(BlockTag);
						UpdateGraphNode();
						return FReply::Handled();
					})
					[
						SNew(STextBlock)
						.Text(FText::FromString("X"))
						.Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeType))
					]
				]
			]
		];
	}

    for (auto&& BlockTriggerTag : GetBlock()->GetTriggerTags())
	{
		TriggerTagBox->AddSlot()
		.AutoWidth()
		.HAlign(HAlign_Right)
		.VAlign(VAlign_Center)
		.Padding(5, 0)
		[
			SNew(SBorder)
			.BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeTriggerTagBg"))
			[	
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot()
				.AutoWidth()
				.VAlign(VAlign_Center)
				.Padding(5, 0)
				[
					SNew(STextBlock)
					.Text(FText::FromString(BlockTriggerTag))
					.Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeType))
					.ColorAndOpacity(FLinearColor::White)
				]
				+ SHorizontalBox::Slot()
				.AutoWidth()
				[
					SNew(SButton)
					.OnClicked_Lambda([this, BlockTriggerTag]()
					{
                        FScopedTransaction const Transaction(LOCTEXT("StoryEditRemoveTriggerTag", "Remove Trigger Tag"));
                        GetStoryNode()->Modify();

						GetBlock()->RemoveTriggerTag(BlockTriggerTag);
						UpdateGraphNode();
						return FReply::Handled();
					})
					[
						SNew(STextBlock)
						.Text(FText::FromString("X"))
						.Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeType))
					]
				]
			]
		];
	}

    Fields.Empty();
    BodyFields.Empty();

	if (GetStoryNode()->HasAdvancedView())
		MainVerticalBox->AddSlot()
		.HAlign(HAlign_Fill)
		.AutoHeight()
		[
			SNew(SBorder)
			.BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeBgAdvanced"))
			[
				SNew(SVerticalBox)
						+SVerticalBox::Slot()
						.Padding(FMargin(FNarraStyle::Get()->PH_NodeLeft, FNarraStyle::Get()->PV_AdvancedContent, FNarraStyle::Get()->PH_NodeRight, FNarraStyle::Get()->PV_AdvancedContent) + GetContentPadding())
						.AutoHeight()
						[
							SAssignNew(NodeDescriptionBox, SBorder)
							.BorderBackgroundColor_Lambda([this]() { return NodeDescriptionBox->IsHovered() || NodeDescriptionTextBox->HasKeyboardFocus() ? FLinearColor::White : FLinearColor::Transparent; })
							[	
								SAssignNew(NodeDescriptionTextBox, SMultiLineEditableTextBox)
								.SelectAllTextWhenFocused(true)
								.ForegroundColor(FNarraStyle::Get()->C_Description)
								.BackgroundColor(FSlateColor(FLinearColor::Transparent))
                                .ModiferKeyForNewLine(EModifierKey::Shift)
								.Text_Lambda([this]() 
								{ 
									auto& Desc = GetBlock()->GetEditorDescription();
									return FText::FromString(Desc.IsEmpty() ? TEXT("[Description]") : Desc);
								})
								.Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeDesc))
								.OnTextCommitted_Lambda([this](const FText& NewText, ETextCommit::Type)
                                {
                                    // [Warning] Enter doesn't commit the text here.
                                    FScopedTransaction const Transaction(LOCTEXT("StoryEditDescriptionStory", "Change description"));
                                    GetStoryNode()->Modify();

                                    GetBlock()->SetEditorDescription(NewText.ToString().Left(200));
                                })
							]
						]
						+SVerticalBox::Slot()
						.AutoHeight()
						.Padding(FNarraStyle::Get()->PH_NodeLeft, 0, FNarraStyle::Get()->PH_NodeRight, 0)
						[
							SNew(SBox)
                            .Padding(GetContentPadding())
							[
								CreateNodeContentArea()
							]
						]
						+SVerticalBox::Slot()
						.AutoHeight()
						.Padding(FNarraStyle::Get()->PH_NodeLeft, 0, FNarraStyle::Get()->PH_NodeRight, 0)
						[
							SAssignNew(DragDropBox, SDragAndDropVerticalBox)
							.OnDragDetected_Lambda([this](const FGeometry& MyGeometry, const FPointerEvent& MouseEvent, int32 SlotIndex, SVerticalBox::FSlot* Slot)
							{
								return FReply::Handled().BeginDragDrop(FDragDropStoryNodeComponentBoxOperation::New(SlotIndex, Slot, AsShared(), FVector2D::ZeroVector));
							})
							.OnCanAcceptDrop_Lambda([](const FDragDropEvent& DragDropEvent, SDragAndDropVerticalBox::EItemDropZone DropZone, SVerticalBox::FSlot* Slot)
							{
								return DragDropEvent.GetOperation().IsValid() ? DropZone : TOptional<SDragAndDropVerticalBox::EItemDropZone>();
							})
							.OnAcceptDrop_Lambda([this](FDragDropEvent const& DragDropEvent, SDragAndDropVerticalBox::EItemDropZone DropZone, int32 SlotIndex, SVerticalBox::FSlot* Slot)
							{
								auto Op = DragDropEvent.GetOperationAs<FDragDropStoryNodeComponentBoxOperation>();
								if (!Op.IsValid())
									return FReply::Unhandled();

								auto* Block = Op->SourceNodeWidget->GetBlock();
								Block->MoveComponent(Op->SlotIndexBeingDragged, SlotIndex);
								return FReply::Handled();
							})
						]
			]
        ];

	DragDropBox->SetDropIndicator_Above(*FEditorStyle::GetBrush("LandscapeEditor.TargetList.DropZone.Above"));
	DragDropBox->SetDropIndicator_Below(*FEditorStyle::GetBrush("LandscapeEditor.TargetList.DropZone.Below"));

	// Fill the dragdrop box
	for(int32 i=0; i<GetBlock()->GetComponents().Num(); ++i)
    {
        auto* ComponentBlock = GetBlock()->GetComponents()[i];
        auto* NodeClass = FNStoryEditor::GetMatchingNodeClass(ComponentBlock->GetClass());

        DragDropBox->AddSlot()
        [
            SNew(SNComponentButton, ComponentBlock)
            [
                NodeClass->GetDefaultObject<UNStoryGraphNode>()->CreateComponentPreview(GetStoryNode(), ComponentBlock).ToSharedRef()
            ]
		];
    }

	static const auto* V_Warning = new FSlateColorBrush(FLinearColor::Yellow);
	static const auto* V_Error = new FSlateColorBrush(FLinearColor::Red);
	static const auto* V_EndUnreachable = new FSlateColorBrush(FLinearColor::Blue);

	const FSlateColorBrush* V_Brush = nullptr;
	FString V_Label;
	switch (GetStoryNode()->GetValidationState())
	{
		case ENValidationState::Warning: V_Brush = V_Warning; V_Label = TEXT("Warning"); break;
		case ENValidationState::Error: V_Brush = V_Error; V_Label = TEXT("Error"); break;
		case ENValidationState::EndUnreachable: V_Brush = V_EndUnreachable; V_Label = TEXT("End Unreachable"); break;
	}

	// Validator
	if (V_Brush)
		MainVerticalBox->AddSlot()
		.AutoHeight()
		[
			SNew(SBorder)
			.BorderImage(V_Brush)
			[
				SNew(SBox)
				.HeightOverride(20)
				.HAlign(HAlign_Center)
				[
					SNew(STextBlock)
					.Text(FText::FromString(V_Label))
                    .Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeDesc))
                    .ColorAndOpacity((GetStoryNode()->GetValidationState() == ENValidationState::Warning) ? FColor::Black : FColor::White)
				]
			]
		];

	this->GetOrAddSlot(ENodeZone::Center)
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		[
            SNew(SLevelOfDetailBranchNode)
            .ToolTipText(GetStoryNode()->GetTooltipText())
            .UseLowDetailSlot_Lambda([this]() { return GetOwnerPanel()->GetZoomAmount() < ICON_VIEW_THRESHOLD; })
            .HighDetail()
            [
                MainVerticalBox.ToSharedRef()
            ]
            .LowDetail()
            [
                CreateIconView()
            ]
		];

	CreateBelowWidgetControls(MainVerticalBox);
	CreatePinWidgets();
}



const float SNStoryGraphNode::MIN_NODE_WIDTH = 100.0f;
const float SNStoryGraphNode::PIN_BOX_WIDTH = 15.0f;
const float SNStoryGraphNode::ICON_VIEW_THRESHOLD = 0.2f;

TSharedPtr<SWidget> FDragDropStoryNodeComponentBoxOperation::GetDefaultDecorator() const
{
    auto* Component = SourceNodeWidget->GetBlock()->GetComponents()[SlotIndexBeingDragged];
    auto* NodeClass = FNStoryEditor::GetMatchingNodeClass(Component->GetClass());
    auto* NodeDO = NodeClass->GetDefaultObject<UNStoryGraphNode>();

	return SNew(SBox)
	[
        NodeDO->CreateComponentPreview(SourceNodeWidget->GetStoryNode(), Component).ToSharedRef()
	];
}

void FDragDropStoryNodeComponentBoxOperation::OnDrop(bool bDropWasHandled, const FPointerEvent& MouseEvent)
{
	if (bDropWasHandled)
		return;

	auto Geometry = MouseEvent.FindGeometry(SourceNodeWidget.ToSharedRef());
	if (Geometry != FArrangedWidget::GetNullWidget().Geometry)
		return;

	SourceNodeWidget->GetStoryNode()->Modify();

	// Restore node to the graph and story.
	auto* Block = SourceNodeWidget->GetBlock();
	auto* Component = Block->GetComponents()[SlotIndexBeingDragged];
	auto* StoryGraph = SourceNodeWidget->GetStoryNode()->GetStoryGraph();
	
	// Move the block from Component to Story.
	StoryGraph->GetStory()->AddBlock(Component);
	Block->RemoveComponent(SlotIndexBeingDragged);
    Component->Rename(*Component->GetName(), StoryGraph->GetStory());

	// Position the block on the graph.
	auto Panel = SourceNodeWidget->GetOwnerPanel();
	FVector2D PositionOnPanel = Panel->PanelCoordToGraphCoord(Panel->GetCachedGeometry().AbsoluteToLocal(MouseEvent.GetScreenSpacePosition()));
	Component->SetEditorLocation(FIntPoint(PositionOnPanel.X, PositionOnPanel.Y));

	// Create the node.
	auto* NewNode = StoryGraph->LoadStoryBlock(Component);
	
	// Update source node.
	SourceNodeWidget->UpdateGraphNode();
}

TSharedRef<FDragDropStoryNodeComponentBoxOperation> FDragDropStoryNodeComponentBoxOperation::New(int32 InSlotIndexBeingDragged, SVerticalBox::FSlot* InSlotBeingDragged, TSharedPtr<SWidget> InNodeWidget, const FVector2D& InGrabOffset)
{
	TSharedRef<FDragDropStoryNodeComponentBoxOperation> Operation = MakeShareable(new FDragDropStoryNodeComponentBoxOperation);
	Operation->SourceNodeWidget = StaticCastSharedPtr<SNStoryGraphNode>(InNodeWidget);

    auto* Node = Operation->SourceNodeWidget->GetStoryNode();
    Node->Modify();
    Node->GetStory()->Modify();
    Node->GetGraph()->Modify();

	Operation->GrabOffset = InGrabOffset;
	Operation->SlotBeingDragged = InSlotBeingDragged;
	Operation->SlotIndexBeingDragged = InSlotIndexBeingDragged;
	Operation->Construct();
	return Operation;
}

FDragDropStoryNodeComponentBoxOperation::FDragDropStoryNodeComponentBoxOperation()
	: Transaction(FText::AsCultureInvariant(TEXT("Node components rearranged")))
{
}

void SNStoryGraphNode::Initialize(UNStoryGraphNode* Node)
{
	GraphNode = Node;
    GetStoryNode()->OnNodeChanged.BindSP(SharedThis(this), &SNStoryGraphNode::UpdateGraphNode);
	SetCursor(EMouseCursor::CardinalCross);
	UpdateGraphNode();
}

//*************************************************************************************************************************

FReply SNStoryGraphNode::OnDragDetected(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent)
{
	if (MouseEvent.IsMouseButtonDown(EKeys::LeftMouseButton))
	{
		float ZoomAmount = GetOwnerPanel()->GetZoomAmount();
		const FVector2D MousePositionInNode = MyGeometry.AbsoluteToLocal(MouseEvent.GetScreenSpacePosition()) * ZoomAmount;
		TSharedRef<FStoryNodeDragDropOp> Operation = FStoryNodeDragDropOp::New(SharedThis(this), MousePositionInNode, -1);
		return FReply::Handled().BeginDragDrop(Operation);
	}

	return FReply::Unhandled();
}

FReply SNStoryGraphNode::OnDrop(const FGeometry& MyGeometry, const FDragDropEvent& DragDropEvent)
{
    FReply BaseResult = SGraphNode::OnDrop(MyGeometry, DragDropEvent);

	auto Op = DragDropEvent.GetOperationAs<FStoryNodeDragDropOp>();
	if (!Op.IsValid())
		return BaseResult;

	auto Widget = Op->SourceNodeWidget;
	if (Widget.Get() == this)
		return BaseResult;

    const FScopedTransaction Transaction(LOCTEXT("StoryEditor", "Converted Node to Component"));

	auto* DroppedNode = Op->SourceNodeWidget->GetStoryNode();
	auto* DroppedBlock = DroppedNode->GetBlock();

	// Erase all links.
	DroppedBlock->ClearLinks();

	// Convert block to component.
	DroppedNode->GetGraph()->RemoveNode(DroppedNode);
	GetBlock()->AddComponent(DroppedBlock);
	DroppedBlock->GetStory()->RemoveBlock(DroppedBlock);
    DroppedBlock->Rename(*DroppedBlock->GetName(), GetBlock());

	// Hard node update.
	GetStoryNode()->GetGraph()->NotifyGraphChanged();
	return FReply::Handled();
}

void SNStoryGraphNode::OnDragEnter(const FGeometry& MyGeometry, const FDragDropEvent& DragDropEvent)
{
	auto Op = DragDropEvent.GetOperationAs<FStoryNodeDragDropOp>();
	if (!Op.IsValid() || Op->bIsInserting)
		return;

    if (!GetStoryNode()->CanHaveComponents())
        return;

	// Incoming drag event carrying another node!
	// Convert node to drag indicator.
	Op->bIsInserting = true;
	auto* Node = Op->SourceNodeWidget->GetStoryNode();
	auto* Panel = Op->SourceNodeWidget->GetStoryPanel();
	Panel->RemoveNode(Node);
	//UE_LOG(LogNarra, Warning, TEXT("Inserting Begin"));
}

void SNStoryGraphNode::OnDragLeave(const FDragDropEvent& DragDropEvent)
{
	auto Op = DragDropEvent.GetOperationAs<FStoryNodeDragDropOp>();
	if (!Op.IsValid() || !Op->bIsInserting)
		return;

	// Leaving drag event carrying another node!
	// End insert mode.
	Op->bIsInserting = false;
	//UE_LOG(LogNarra, Error, TEXT("Inserting End"));
}

FReply SNStoryGraphNode::OnMouseButtonDown(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent)
{
    if (GetOwnerPanel()->SelectionManager.SelectedNodes.Num() > 1 || !MouseEvent.IsMouseButtonDown(EKeys::LeftMouseButton) || !GetStoryNode()->CanConvertToComponent())
		return SGraphNode::OnMouseButtonDown(MyGeometry, MouseEvent);

	GetOwnerPanel()->SelectionManager.SelectSingleNode(GetStoryNode());
	return FReply::Handled().DetectDrag(SharedThis(this), EKeys::LeftMouseButton);
}

FReply SNStoryGraphNode::OnMouseButtonUp(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent)
{
	return FReply::Handled().EndDragDrop();
}

//*************************************************************************************************************************

void SNStoryGraphNode::Construct(const FArguments& InArgs, UNStoryGraphNode* InNode)
{
	Initialize(InNode);
}

TSharedRef<SWidget> SNStoryGraphNode::CreateNodeContentArea()
{
	// NODE CONTENT AREA
	return SNew(SBorder)
		.BorderImage(FEditorStyle::GetBrush("NoBorder"))
		.HAlign(HAlign_Fill)
		.VAlign(VAlign_Fill);
}

FSlateColor SNStoryGraphNode::GetBorderBackgroundColor() const
{
	return FLinearColor();
}

const FSlateBrush* SNStoryGraphNode::GetNameIcon() const
{
	return FEditorStyle::GetBrush(TEXT("Graph.StateNode.Icon"));
}

UNStoryGraphNode* SNStoryGraphNode::GetStoryNode() const
{
	return CastChecked<UNStoryGraphNode>(GraphNode);
}

UNStoryBlock* SNStoryGraphNode::GetBlock() const
{
    return GetStoryNode()->GetBlock();
}

SStoryGraphPanel* SNStoryGraphNode::GetStoryPanel() const
{
	return static_cast<SStoryGraphPanel*>(GetOwnerPanel().Get());
}

void SNStoryGraphNode::MoveTo(const FVector2D& NewPosition, FNodeSet& NodeFilter)
{
	SGraphNode::MoveTo(NewPosition, NodeFilter);

	auto* Node = GetStoryNode();
	Cast<UNStoryBlock>(Node->GetBlock())->SetEditorLocation({ Node->NodePosX, Node->NodePosY });

	// Handle tor level change
	TArray<UEdGraphNode*> Nodes;
	for (auto SNode : NodeFilter)
		if (SNode.Pin()->GetType().ToString().StartsWith(TEXT("SNStory")))
			Nodes.Push(static_cast<SNStoryGraphNode*>(SNode.Pin().Get())->GraphNode);

	GetStoryNode()->UpdateHelpers();
}

void SNStoryGraphNode::GetOverlayBrushes(bool bSelected, const FVector2D WidgetSize, TArray<FOverlayBrushInfo>& Brushes) const
{
	auto* Node = Cast<UNStoryGraphNode>(GraphNode);
	auto* Block = Node->GetBlock();
	FNarra* Narra = FNarra::GetInstance();

	//Draw breakpoint mark
	if (Node->GetBlock()->GetBreakpointStatus() != UNStoryBlock::ENBreakpointState::None)
	{
		FOverlayBrushInfo BreakpointOverlayInfo;
		//TODO add invalid breakpoint after validator is done
		if (Node->GetBlock()->GetBreakpointStatus() == UNStoryBlock::ENBreakpointState::Enabled)
		{
			BreakpointOverlayInfo.Brush = FEditorStyle::GetBrush(TEXT("Kismet.DebuggerOverlay.Breakpoint.EnabledAndValid"));
		}
		else if (Node->GetBlock()->GetBreakpointStatus() == UNStoryBlock::ENBreakpointState::Disabled)
		{
			BreakpointOverlayInfo.Brush = FEditorStyle::GetBrush(TEXT("Kismet.DebuggerOverlay.Breakpoint.Disabled"));
		}

		if (BreakpointOverlayInfo.Brush != NULL)
		{
			BreakpointOverlayInfo.OverlayOffset -= BreakpointOverlayInfo.Brush->ImageSize / 2.f;
		}

		Brushes.Add(BreakpointOverlayInfo);
	}

	//if PIE  is active 
	//TODO change to red only!!! if editor is paused!!!!
	if ((GEditor->bIsSimulatingInEditor || GEditor->PlayWorld != nullptr) && Block->IsActive())
	{
		FOverlayBrushInfo IPOverlayInfo;

		//is sesson paused
		if (GUnrealEd->PlayWorld && GUnrealEd->PlayWorld->bDebugPauseExecution)
			IPOverlayInfo.Brush = (Node->GetBlock()->GetBreakpointStatus() == UNStoryBlock::ENBreakpointState::Enabled) ?
			FEditorStyle::GetBrush(TEXT("Kismet.DebuggerOverlay.InstructionPointerBreakpoint")) : FEditorStyle::GetBrush(TEXT("Kismet.DebuggerOverlay.InstructionPointer"));
		else
			IPOverlayInfo.Brush = FEditorStyle::GetBrush(TEXT("Kismet.DebuggerOverlay.InstructionPointer"));

		//IPOverlayInfo.Brush = FEditorStyle::GetBrush(TEXT("Kismet.DebuggerOverlay.InstructionPointer"));
		//IPOverlayInfo.Brush = FEditorStyle::GetBrush(bIsOnHitBreakpoint ? TEXT("Kismet.DebuggerOverlay.InstructionPointerBreakpoint") : TEXT("Kismet.DebuggerOverlay.InstructionPointer"));

		if (IPOverlayInfo.Brush != NULL)
		{
			float Overlap = 10.f;
			IPOverlayInfo.OverlayOffset.X = (WidgetSize.X / 2.f) - (IPOverlayInfo.Brush->ImageSize.X / 2.f);
			IPOverlayInfo.OverlayOffset.Y = (Overlap - IPOverlayInfo.Brush->ImageSize.Y);

			if (Node->GetBlock()->IsCurrentDebugBlock())
			{
				float Time = FPlatformTime::Seconds() - GStartTime;
				IPOverlayInfo.OverlayOffset.Y += 12.0f * FMath::Sin(Time*4.20f);
			}

		}
		IPOverlayInfo.AnimationEnvelope = FVector2D(0.f, 10.f);

		Brushes.Add(IPOverlayInfo);
	}
}

FMargin SNStoryGraphNode::GetContentPadding() const
{
    return FMargin(10);
}

FSlateColor SNStoryGraphNode::GetNodeTitleInactiveColor() const
{
	return FLinearColor::Gray;
}

TSharedRef<SButton> SNStoryGraphNode::CreateAddOrRemoveButton(bool IsAdd, const FText& Text DV(""))
{
	TSharedPtr<SWidget> ButtonContent;

	SAssignNew(ButtonContent, SHorizontalBox)
		+ SHorizontalBox::Slot()
		.AutoWidth()
		.HAlign(HAlign_Left)
		[
			SNew(STextBlock)
			.Text(Text)
			.ColorAndOpacity(FLinearColor::White)
		]
		+ SHorizontalBox::Slot()
		.AutoWidth()
		.VAlign(VAlign_Center)
		.Padding(7, 0, 0, 0)
		[
			SNew(SImage)
			.Image(FEditorStyle::GetBrush(IsAdd ? TEXT("PropertyWindow.Button_AddToArray") : TEXT("PropertyWindow.Button_RemoveFromArray")))
		];

	TSharedRef<SButton> AddButton = SNew(SButton)
		.ContentPadding(0.0f)
		.ButtonStyle(FEditorStyle::Get(), "NoBorder")
		[
			ButtonContent.ToSharedRef()
		];

	AddButton->SetCursor(EMouseCursor::Hand);

	return AddButton;
}

void SNStoryGraphNode::AddAdvancedContentRow(TSharedPtr<class SGridPanel> Panel, int32 Row, const FString& Label, TSharedPtr<SWidget> Value)
{
	AddAdvancedContentLabel(Panel, Row, Label);
	AddAdvancedContentValue(Panel, Row, 1, Value);
}

void SNStoryGraphNode::AddAdvancedContentLabel(TSharedPtr<class SGridPanel> Panel, int32 Row, const FString& Label, bool UseDefaultPadding)
{
	AddAdvancedContentLabel(
		Panel,
		Row,
		SNew(STextBlock).Text(FText::FromString(Label))
		.Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeContent))
		.ColorAndOpacity(FNarraStyle::Get()->C_RecordLabel),
		UseDefaultPadding
	);
}

void SNStoryGraphNode::AddAdvancedContentLabel(TSharedPtr<class SGridPanel> Panel, int32 Row, TSharedPtr<SWidget> Label, bool UseDefaultPadding)
{
	Panel->AddSlot(0, Row)
	.Padding(0,0,0,FNarraStyle::Get()->PV_AdvancedContent)
	.HAlign(HAlign_Right)
	[
		SNew(SBorder)
		.BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeAdvancedRecordBg"))
		[
			SNew(SBox)
			.Padding(FMargin(0, 0, UseDefaultPadding ? FNarraStyle::Get()->PH_LabelValueSpacing : 0, 0))
			.WidthOverride(FNarraStyle::Get()->SH_AdvancedRecordLabel)
			.HeightOverride(FNarraStyle::Get()->SV_AdvancedRecord)
			.HAlign(HAlign_Right)
			.VAlign(VAlign_Center)
			[
				Label.ToSharedRef()
			]
		]
	];
}

void SNStoryGraphNode::AddAdvancedContentValue(TSharedPtr<class SGridPanel> Panel, int32 Row, int32 Column, TSharedPtr<SWidget> Value, bool UseDefaultPadding)
{
	Panel->AddSlot(1, Row)
	.Padding(0, 0, 0, FNarraStyle::Get()->PV_AdvancedContent)
	.HAlign(HAlign_Left)
	.VAlign(VAlign_Fill)
	[
		SNew(SBorder)
		.BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeAdvancedRecordBg"))
		[
			SNew(SBorder)
			.Padding(FNarraStyle::Get()->P_AdvancedRecordValueBorder)
			.BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeAdvancedRecordValueBg"))
			[
				SNew(SBox)
				.WidthOverride(Fields[Row]->IsNumericInput() ? FNarraStyle::Get()->SH_AdvancedRecordValue*0.5f : FNarraStyle::Get()->SH_AdvancedRecordValue)
				.HeightOverride(FNarraStyle::Get()->SV_AdvancedRecord)
				.Padding(FMargin(UseDefaultPadding ? FNarraStyle::Get()->PH_LabelValueSpacing : 0, 0, 0, 0))
				.VAlign(VAlign_Fill)
				[
					Value.ToSharedRef()
				]
			]
		]
	];
}

TSharedRef<SWidget> SNStoryGraphNode::MakeContentArea()
{
    // Grid content
    GridContent = SNew(SGridPanel);

    for (int32 i = 0; i < Fields.Num(); ++i)
        AddAdvancedContentRow(GridContent, i, Fields[i]->GetLabel(), Fields[i]->GetCompleteFieldWidget());

    // Body content
    TSharedPtr<SVerticalBox> FinalContent = SNew(SVerticalBox)
        + SVerticalBox::Slot()
        .AutoHeight()
        .VAlign(VAlign_Center)
        .HAlign(HAlign_Fill)
        [
            GridContent.ToSharedRef()
        ];

    for (int32 i = 0; i < BodyFields.Num(); ++i)
    {
        FinalContent->AddSlot()
            .VAlign(VAlign_Center)
            .HAlign(HAlign_Fill)
            .Padding(FNarraStyle::Get()->PH_NodeLeft, 0, FNarraStyle::Get()->PH_NodeRight, FNarraStyle::Get()->PV_AdvancedContent * 0.5f)
            [
                SNew(STextBlock)
                .Text(FText::FromString(BodyFields[i]->GetLabel()))
                .Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeContent))
                .ColorAndOpacity(FNarraStyle::Get()->C_DialogueRecordLabel)
            ];

        FinalContent->AddSlot()
            .AutoHeight()
		    .VAlign(VAlign_Center)
            .HAlign(HAlign_Fill)
            .Padding(FNarraStyle::Get()->PH_NodeLeft, 0, FNarraStyle::Get()->PH_NodeRight, FNarraStyle::Get()->PV_AdvancedContent)
		    [
                BodyFields[i]->GetCompleteFieldWidget()
		    ];
    }

    return FinalContent.ToSharedRef();
}

bool SNStoryGraphNode::UseLowDetailNodeTitles() const
{
	return false;
}

TSharedRef<SGraphPin> SNStoryGraphNode::MakePinWidget(UEdGraphPin* Pin)
{
    TSharedPtr<SGraphPin> NewPin;
	if (Pin->PinType.PinCategory == UNStoryGraphSchema::PC_Exec || Pin->PinType.PinCategory == UNStoryGraphSchema::PC_CustomExec || Pin->PinType.PinCategory == UNStoryGraphSchema::PC_ContentExec)
	{
		NewPin = SNew(SStoryGraphPinExec, Pin);
	}
    else if (Pin->PinType.PinCategory == UNStoryGraphSchema::PC_PhantomAdd || Pin->PinType.PinCategory == UNStoryGraphSchema::PC_ContentPhantomAdd)
    {
        NewPin = SNew(SStoryGraphPinAdd, Pin);
    }

	check(NewPin.IsValid());

    NewPin->SetOwner(SharedThis(this));
    NewPin->SetIsEditable(IsEditable);

	return NewPin.ToSharedRef();
}

void SNStoryGraphNode::CreatePinWidgets()
{
	auto* Node = CastChecked<UNStoryGraphNode>(GraphNode);

    for (auto* Pin : Node->GetAllPins())
    {
        if (Pin->PinType.PinCategory == UNStoryGraphSchema::PC_ContentExec || Pin->PinType.PinCategory == UNStoryGraphSchema::PC_ContentPhantomAdd)
            continue;

        if (Pin->Direction == EGPD_Output)
        {
            CreateOutputPinWidget(Pin);
        }
        else
        {
            CreateInputPinWidget(Pin);
        }
    }
	    
}

void SNStoryGraphNode::CreateInputPinWidget(UEdGraphPin* Pin)
{
	TSharedRef<SGraphPin> NewPin = MakePinWidget(Pin);
	AddPin(NewPin);
	InputPins.Add(NewPin);
}

void SNStoryGraphNode::CreateOutputPinWidget(UEdGraphPin* Pin)
{
	TSharedRef<SGraphPin> NewPin = MakePinWidget(Pin);
	AddPin(NewPin);
	OutputPins.Add(NewPin);
}

const FSlateBrush* SNStoryGraphNode::GetPinImage(const FLinearColor& MainColor, ENPinWidgetState State)
{
#define IMAGE_BRUSH( RelativePath, ... ) FSlateImageBrush( FNarraStyle::Get()->RootToContentDir( RelativePath, TEXT(".png") ), __VA_ARGS__ )

    FLinearColor HoveredColor = (MainColor + FLinearColor(0.1f, 0.1f, 0.1f, 0.1f)).GetClamped();
    FVector2D PinSize = { FNarraStyle::Get()->SH_Pin, FNarraStyle::Get()->SV_Pin };

    static TMap<FLinearColor, TArray<const FSlateBrush*>> Images;
    if (!Images.Contains(MainColor))
    {
        Images.FindOrAdd(MainColor) =
        {
            new IMAGE_BRUSH("Editor/Icons/Pin_Active_BgMain", PinSize, MainColor),
            new IMAGE_BRUSH("Editor/Icons/Pin_BgMain_H", PinSize, HoveredColor)
        };
    }

    switch (State)
    {
        case ENPinWidgetState::Active: return Images[MainColor][0];
        case ENPinWidgetState::Default: return FNarraStyle::Get()->GetBrush(TEXT("Pin.Exec"));
        default: return Images[MainColor][1];
    }

#undef IMAGE_BRUSH
}

const FSlateBrush* SNStoryGraphNode::GetAddPinImage(const FLinearColor& MainColor, ENPinWidgetState State)
{
#define IMAGE_BRUSH( RelativePath, ... ) FSlateImageBrush( FNarraStyle::Get()->RootToContentDir( RelativePath, TEXT(".png") ), __VA_ARGS__ )

    FLinearColor HoveredColor = (MainColor + FLinearColor(0.1f, 0.1f, 0.1f, 0.1f)).GetClamped();
    FVector2D PinSize = { FNarraStyle::Get()->SH_Pin, FNarraStyle::Get()->SV_Pin };

    static TMap<FLinearColor, TArray<const FSlateBrush*>> Images;
    if (!Images.Contains(MainColor))
    {
        Images.FindOrAdd(MainColor) =
        {
            new IMAGE_BRUSH("Editor/Icons/AddPin_BgMain", PinSize, MainColor),
            new IMAGE_BRUSH("Editor/Icons/AddPin_BgMain_H", PinSize, HoveredColor)
        };
    }

    switch (State)
    {
    case ENPinWidgetState::Active: return Images[MainColor][0];
    case ENPinWidgetState::Default: return FNarraStyle::Get()->GetBrush(TEXT("Pin.Add"));
    default: return Images[MainColor][1];
    }

#undef IMAGE_BRUSH
}

const FSlateBrush* SNStoryGraphNode::GetHeaderImage()
{
    FLinearColor MainColor = GetStoryNode()->GetNodeTitleColor();

    static TMap<FLinearColor, const FSlateBrush*> Images;
    if (!Images.Contains(MainColor))
        Images.FindOrAdd(MainColor) = FNarraStyle::Get()->CreateBackgroundBrush(MainColor);

    return Images[MainColor];
}

FNFieldAsset::Filter SNStoryGraphNode::CreateEntityAssetFilter(const TSet<TSubclassOf<UNEntityType>>& AllowedClasses)
{
    return FNFieldAsset::Filter::CreateLambda([AllowedClasses](UObject* Asset)
        {
            auto* Entity = Cast<UNEntity>(Asset);
            if (!Entity)
                return false;

            // Allow uninitialized entities.
            if (!Entity->EntityTypes.Num())
                return true;

            for (auto AllowedClass : AllowedClasses)
                for (auto EntityType : Entity->EntityTypes)
                    if (EntityType->IsChildOf(AllowedClass))
                        return true;

            return false;
        });
}

FNFieldAsset::OnSetAsset SNStoryGraphNode::CreateEntityOnSetAsset(TSubclassOf<UNEntityType> DefaultType)
{
    return FNFieldAsset::OnSetAsset::CreateLambda([DefaultType](UObject* Asset)
        {
            auto* Entity = Cast<UNEntity>(Asset);
            if (!Entity)
                return;

            Entity->Modify();
            Entity->EntityTypes.Add(DefaultType);
        });
}

TSharedRef<SWidget> SNStoryGraphNode::CreateIconView()
{
    auto Result = SNew(SOverlay)
        + SOverlay::Slot()
        .VAlign(VAlign_Center)
        .HAlign(HAlign_Center)
        [
            LeftNodeBox.ToSharedRef()
        ]
        + SOverlay::Slot()
        .VAlign(VAlign_Center)
        .HAlign(HAlign_Center)
        [
            RightNodeBox.ToSharedRef()
        ]
        + SOverlay::Slot()
        .VAlign(VAlign_Center)
        .HAlign(HAlign_Center)
        [
            SNew(SBox)
            .MinDesiredHeight(256)
            .MinDesiredWidth(256)
            [
                SNew(SBorder)
                .BorderImage(GetStoryNode()->GetIconBrush(256))
            ]
        ];

    if (ContentPinBox)
        Result->AddSlot(-100)
        .VAlign(VAlign_Center)
        .HAlign(HAlign_Center)
        [
            ContentPinBox.ToSharedRef()
        ];

    return Result;
}

void SNStoryGraphNode::AddPin(const TSharedRef<SGraphPin>& PinToAdd)
{
	const UEdGraphPin* PinObj = PinToAdd->GetPinObj();

	if (PinToAdd->GetDirection() == EEdGraphPinDirection::EGPD_Input)
	{
		LeftNodeBox->AddSlot()
			.HAlign(HAlign_Left)
			.VAlign(VAlign_Center)
			//.Padding(0, 10, 0, 0)
			[
				PinToAdd
			];

		InputPins.Add(PinToAdd);
	}
	else // Direction == EEdGraphPinDirection::EGPD_Output
	{
		// Case pin spec
		if (!PinObj->bAdvancedView)
		{
			RightNodeBox->AddSlot()
				.HAlign(HAlign_Right)
				.VAlign(VAlign_Center)
				//.Padding(5, 10, 5, 0)
				[
					PinToAdd
				];
		}
		else
		{
			// Case pin with a static name. 
			// Used for Dialogue outputs.
			RightNodeBox->AddSlot()
				.HAlign(HAlign_Right)
				.VAlign(VAlign_Center)
				[
					SNew(SHorizontalBox)
					+ SHorizontalBox::Slot()
					.AutoWidth()
					.VAlign(VAlign_Center)
					.HAlign(HAlign_Right)
					[
						SNew(STextBlock)
						.Text(FText::FromString(PinObj->DefaultValue))
                        .ColorAndOpacity(Cast<UNStoryGraphNode>(PinObj->GetOwningNode())->GetNodeTitleColor().GetLuminance() > 0.75f ? FLinearColor::Black : FLinearColor::White)
					]
					+ SHorizontalBox::Slot()
					.VAlign(VAlign_Center)
					.AutoWidth()
					[
						PinToAdd
					]
				];
		}

		OutputPins.Add(PinToAdd);
	}
}



#undef LOCTEXT_NAMESPACE