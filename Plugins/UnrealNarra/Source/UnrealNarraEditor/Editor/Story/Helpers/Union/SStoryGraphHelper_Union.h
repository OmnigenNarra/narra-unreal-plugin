#pragma once

#include "CoreMinimal.h"
#include "Styling/SlateColor.h"
#include "Widgets/DeclarativeSyntaxSupport.h"
#include "Layout/SlateRect.h"
#include "Input/Reply.h"
#include "SNodePanel.h"
#include "../SStoryGraphHelper.h"

class UNStoryGraphHelper;
class SCommentBubble;

class SNStoryGraphHelper_Union : public SNStoryGraphHelper
{
public:
    //~ Begin SWidget Interface
    virtual FReply OnMouseButtonDoubleClick(const FGeometry& InMyGeometry, const FPointerEvent& InMouseEvent) override;
    virtual FReply OnMouseButtonUp(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;
    virtual void Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime) override;
    //~ End SWidget Interface

    //~ Begin SNodePanel::SNode Interface
    virtual int32 GetSortDepth() const override;
    //~ End SNodePanel::SNode Interface

    //~ Begin SGraphNode Interface
    virtual FSlateColor GetCommentColor() const override { return GetCommentBodyColor(); }
    //~ End SGraphNode Interface

    void Construct(const FArguments& InArgs, class UNStoryGraphHelper* InNode);

protected:
    //~ Begin SGraphNode Interface
    virtual void UpdateGraphNode() override;

    /**
     * Helper method to update selection state of comment and any nodes 'contained' within it
     * @param bSelected	If true comment is being selected, false otherwise
     * @param bUpdateNodesUnderComment If true then force the rebuild of the list of nodes under the comment
     */
    void HandleSelection(bool bIsSelected, bool bUpdateNodesInUnion = false) const;

    /** called when user is moving the comment node */
    virtual void OnHelperMoved(const FVector2D& NewPosition, const FVector2D& PositionDelta, FNodeSet& NodeFilter) override;

private:

    /** @return the color to tint the comment body */
    FSlateColor GetCommentBodyColor() const;

    /** @return the color to tint the title bar */
    FSlateColor GetCommentTitleBarColor() const;

    /** Returns the width to wrap the text of the comment at */
    float GetWrapAt() const;

private:
    /** The comment bubble widget (used when zoomed out) */
    TSharedPtr<SCommentBubble> CommentBubble;

    /** Was the bubble desired to be visible last frame? */
    mutable bool bCachedBubbleVisibility;

    /** The current selection state of the comment */
    mutable bool bIsSelected;

    /** cached comment title */
    FString CachedCommentTitle;

    /** cached comment title */
    int32 CachedWidth;

    /** cached font size */
    int32 CachedFontSize;

    /** Local copy of the comment style */
    FInlineEditableTextBlockStyle CommentStyle;
};

