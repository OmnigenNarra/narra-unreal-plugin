#include "StoryNodeDragDropOp.h"

#include "Editor/NarraSlate.inl"
#include "Widgets/Layout/SScaleBox.h"
#include "SGraphPanel.h"
#include "Editor.h"
#include "SLevelOfDetailBranchNode.h"

#include "Editor/Story/SStoryGraphPanel.h"
#include "Editor/Story/Nodes/SStoryGraphNode.h"

#define LOCTEXT_NAMESPACE "FStoryNodeDragDropOp"

TSharedPtr<SWidget> FStoryNodeDragDropOp::GetDefaultDecorator() const
{
	return SNew(SLevelOfDetailBranchNode)
		.UseLowDetailSlot_Lambda([this]()
	{
		return bIsInserting;
	})
		.LowDetail()
		[
			SAssignNew(ScaleBox, SScaleBox)
			.Stretch(EStretch::UserSpecified)
		.UserSpecifiedScale_Lambda([this]()
	{
		return GraphPanel->GetZoomAmount() * 0.25f;
	})
		[
			SourceNodeWidget.ToSharedRef()
		]
		]
	.HighDetail()
		[
			SAssignNew(ScaleBox, SScaleBox)
			.Stretch(EStretch::UserSpecified)
		.UserSpecifiedScale_Lambda([this]()
	{
		return GraphPanel->GetZoomAmount();
	})
		[
			SourceNodeWidget.ToSharedRef()
		]
		];
}

void FStoryNodeDragDropOp::OnDragged(const class FDragDropEvent& DragDropEvent)
{
	float ZoomAmount = GraphPanel->GetZoomAmount();

	if (CursorDecoratorWindow.IsValid())
		CursorDecoratorWindow->MoveWindowTo(DragDropEvent.GetScreenSpacePosition() - (bIsInserting ? FVector2D::ZeroVector : GrabOffset));

	SGraphNode::FNodeSet EmptyFilter;
	SourceNodeWidget->MoveTo(SourceNodeWidget->GetPosition() + DragDropEvent.GetCursorDelta() / ZoomAmount, EmptyFilter);
}

void FStoryNodeDragDropOp::Construct()
{
	MouseCursor = EMouseCursor::GrabHandClosed;

	FDragDropOperation::Construct();
}

void FStoryNodeDragDropOp::OnDrop(bool bDropWasHandled, const FPointerEvent& MouseEvent)
{
	auto* Node = SourceNodeWidget->GetStoryNode();

	if (bDropWasHandled)
		return;

	const FScopedTransaction Transaction2(LOCTEXT("StoryEditor", "Converted Component to Node"));

	// Add us back to our source, the drop fizzled
	auto* Panel = SourceNodeWidget->GetStoryPanel();
	Panel->AddNode(Node);

	SGraphNode::FNodeSet EmptyFilter;
	SourceNodeWidget->MoveTo(Node->GetPosition(), EmptyFilter);
}

TSharedRef<FStoryNodeDragDropOp> FStoryNodeDragDropOp::New(TSharedPtr<class SNStoryGraphNode> InNodeWidget, const FVector2D& InGrabOffset, int32 InComponentIdx)
{
	// Create the drag-drop op containing the key
	TSharedRef<FStoryNodeDragDropOp> Operation = MakeShareable(new FStoryNodeDragDropOp);
	Operation->SourceInComponentIdx = InComponentIdx;
	Operation->SourceNodeWidget = InNodeWidget;
	Operation->GrabOffset = InGrabOffset;
	Operation->GraphPanel = InNodeWidget->GetOwnerPanel();
	Operation->bIsInserting = false;
	Operation->Construct();

	return Operation;
}

FStoryNodeDragDropOp::FStoryNodeDragDropOp()
	: Transaction(FText::AsCultureInvariant(TEXT("Node dragged")))
{
}

#undef LOCTEXT_NAMESPACE