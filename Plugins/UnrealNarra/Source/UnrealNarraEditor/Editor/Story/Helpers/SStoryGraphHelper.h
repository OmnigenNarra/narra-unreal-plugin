#pragma once

#include "CoreMinimal.h"
#include "Widgets/DeclarativeSyntaxSupport.h"
#include "SNodePanel.h"
#include "SGraphNodeResizable.h"

class UNStoryGraphHelper;

class SNStoryGraphHelper : public SGraphNodeResizable
{
public:
    SLATE_BEGIN_ARGS(SNStoryGraphHelper) {}
    SLATE_END_ARGS()

    void Construct(const FArguments& InArgs, UNStoryGraphHelper* InHelper);
    virtual void Initialize(UNStoryGraphHelper* InHelper);

    virtual void UpdateGraphNode() override;

    virtual void HandleSelection(bool bSelected, bool bUpdateNodesUnderComment = false) const {};

    virtual FReply OnDrop(const FGeometry& MyGeometry, const FDragDropEvent& DragDropEvent) override;
    virtual void OnDragEnter(const FGeometry& MyGeometry, const FDragDropEvent& DragDropEvent) override;
    virtual FReply OnMouseButtonUp(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;

    virtual bool ShouldAllowCulling() const override { return false; }

    //~ Begin SGraphNodeResizable Interface
    virtual float GetTitleBarHeight() const override;
    virtual FSlateRect GetHitTestingBorder() const override;
    virtual FVector2D GetNodeMaximumSize() const override;
    //~ Begin SGraphNodeResizable Interface

    //~ Begin SNodePanel::SNode Interface
    virtual const FSlateBrush* GetShadowBrush(bool bSelected) const override;
    virtual void GetOverlayBrushes(bool bSelected, const FVector2D WidgetSize, TArray<FOverlayBrushInfo>& Brushes) const override;
    virtual void EndUserInteraction() const override;
    virtual FString GetNodeComment() const override;
    //~ End SNodePanel::SNode Interface

    // Begin SGraphNode interface
    virtual bool IsNameReadOnly() const override;
    // End SGraphNode interface

    /** return if the node can be selected, by pointing given location */
    virtual bool CanBeSelected(const FVector2D& MousePositionInNode) const override;

    virtual void MoveTo(const FVector2D& NewPosition, FNodeSet& NodeFilter) final override;
    virtual void OnHelperMoved(const FVector2D& NewPosition, const FVector2D& PositionDelta, FNodeSet& NodeFilter);

    /** return size of the title bar */
    virtual FVector2D GetDesiredSizeForMarquee() const override;

    //~ Begin SPanel Interface
    virtual FVector2D ComputeDesiredSize(float) const override;
    //~ End SPanel Interface

    /** return rect of the title bar */
    virtual FSlateRect GetTitleRect() const override;

    virtual void PopulateMetaTag(class FGraphNodeMetaData* TagMeta) const override;

    class UNStoryGraphHelper* GetStoryGraphHelper() const;

protected:
    /** the title bar, needed to obtain it's height */
    TSharedPtr<SBorder> TitleBar;

    /** The current selection state of the comment */
    mutable bool bIsSelected;
};