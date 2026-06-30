#pragma once
#include "../SStoryGraphHelper.h"

class SNStoryGraphHelper_Image : public SNStoryGraphHelper
{
public:
    void Construct(const FArguments& InArgs, UNStoryGraphHelper* InHelper);
    virtual void UpdateGraphNode() override;

    virtual bool CanBeSelected(const FVector2D& MousePositionInNode) const override { return true; }
    virtual float GetTitleBarHeight() const override;

protected:
    TSharedPtr<class SWebBrowserView> WebWidget;
    TSharedPtr<class SCommentBubble> CommentBubble;
    TSharedPtr<SBorder> NodeDescriptionBox;
    TSharedPtr<class SMultiLineEditableTextBox> NodeDescriptionTextBox;
};