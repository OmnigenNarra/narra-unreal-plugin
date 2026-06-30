#pragma once
#include "../SStoryGraphHelper.h"

class SNStoryGraphHelper_StickyNote : public SNStoryGraphHelper
{
public:
    void Construct(const FArguments& InArgs, UNStoryGraphHelper* InHelper);
    virtual void UpdateGraphNode() override;

    virtual bool CanBeSelected(const FVector2D& MousePositionInNode) const override { return true; }
    virtual float GetTitleBarHeight() const override;

    virtual FReply OnMouseButtonDoubleClick(const FGeometry& InMyGeometry, const FPointerEvent& InMouseEvent) override;

protected:
    TSharedPtr<class SMultiLineEditableTextBox> TextBox;
};

