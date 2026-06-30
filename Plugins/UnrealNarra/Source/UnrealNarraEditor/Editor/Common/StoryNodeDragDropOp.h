#pragma once

#include "DragAndDrop/DecoratedDragDropOp.h"

#include "ScopedTransaction.h"

//class SNStoryGraphNode;

class FStoryNodeDragDropOp : public FDecoratedDragDropOp
{
public:
	DRAG_DROP_OPERATOR_TYPE(FStoryNodeDragDropOp, FDecoratedDragDropOp)

	// Thumbnail
	int32 SourceInComponentIdx;
	TSharedPtr<class SNStoryGraphNode> SourceNodeWidget;
	TSharedPtr<class SGraphPanel> GraphPanel;
	FVector2D GrabOffset;
	FScopedTransaction Transaction;

	mutable TSharedPtr<class SScaleBox> ScaleBox;
	mutable bool bIsInserting;

	// FDragDropOperation interface
	virtual TSharedPtr<SWidget> GetDefaultDecorator() const override;
	virtual void OnDragged(const class FDragDropEvent& DragDropEvent) override;
	virtual void Construct() override;
	virtual void OnDrop(bool bDropWasHandled, const FPointerEvent& MouseEvent) override;
	// End of FDragDropOperation interface

	static TSharedRef<FStoryNodeDragDropOp> New(TSharedPtr<SNStoryGraphNode> InNodeWidget, const FVector2D& InGrabOffset, int32 InComponentIdx);
protected:
	FStoryNodeDragDropOp();
};
