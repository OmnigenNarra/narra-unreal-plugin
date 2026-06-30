#include "SStoryGraphHelper_StickyNote.h"
#include "StoryGraphHelper_StickyNote.h"
#include "NarraEditorPCH.h"
#include "Runtime/Story/Helpers/StickyNote/StoryHelper_StickyNote.h"

#include "ScopedTransaction.h"
#include "Editor/Common/NarraStyle.h"
#include "Editor/Story/SStoryGraphPanel.h"

void SNStoryGraphHelper_StickyNote::Construct(const FArguments& InArgs, UNStoryGraphHelper* InHelper)
{
    SNStoryGraphHelper::Construct(InArgs, InHelper);
    UpdateGraphNode();
}

void SNStoryGraphHelper_StickyNote::UpdateGraphNode()
{
    SNStoryGraphHelper::UpdateGraphNode();

    static const FSlateBrush* Background = FNarraStyle::Get()->CreateBackgroundBrush(FLinearColor::Yellow);

    this->GetOrAddSlot(ENodeZone::Center)
    [
            SNew(SBorder)
            .ToolTipText(this, &SGraphNode::GetNodeTooltip)
            .BorderImage(Background)
            [
                SNew(SOverlay)
                + SOverlay::Slot()
                [
                    SNew(SBox)
                    .WidthOverride(UserSize.X)
                    .HeightOverride(UserSize.Y)
                ]
                + SOverlay::Slot()
                [
                    SNew(SBox)
                    .MaxDesiredWidth(UserSize.X)
                    .MaxDesiredHeight(UserSize.Y)
                    .Padding(10)
                    [
                        SAssignNew(TextBox, SMultiLineEditableTextBox)
                            .Visibility_Lambda([this]() { return GetOwnerPanel()->SelectionManager.IsNodeSelected(GetStoryGraphHelper()) ? EVisibility::Visible : EVisibility::HitTestInvisible; })
                            .ForegroundColor(FColor(117, 34, 1))
                            .BackgroundColor(FLinearColor::Transparent)
                            .AllowMultiLine(true)
                            .Font(FNarraStyle::Get()->GetFontStyle("LI16"))
                            .Style(&FNarraStyle::Get()->GetWidgetStyle<FEditableTextBoxStyle>("StickyNote"))
                            .Text_Lambda([this]()
                            {
                                return Cast<UNStoryHelper_StickyNote>(GetStoryGraphHelper()->GetHelper())->GetText();
                            })
                            .OnTextCommitted_Lambda([this](const FText& NewText, ETextCommit::Type)
                            {
                                if (NewText.EqualTo(Cast<UNStoryHelper_StickyNote>(GetStoryGraphHelper()->GetHelper())->GetText()))
                                    return;
        
                                FScopedTransaction const Transaction(FText::FromString(TEXT("Sticky Note changed")));
                                GetStoryGraphHelper()->Modify();
    
                                Cast<UNStoryHelper_StickyNote>(GetStoryGraphHelper()->GetHelper())->SetText(NewText);
                            })
                    ]
                ]
            ]
    ];
}

float SNStoryGraphHelper_StickyNote::GetTitleBarHeight() const
{
    return UserSize.Y;
}

FReply SNStoryGraphHelper_StickyNote::OnMouseButtonDoubleClick(const FGeometry& InMyGeometry, const FPointerEvent& InMouseEvent)
{
    auto Reply = SNStoryGraphHelper::OnMouseButtonDoubleClick(InMyGeometry, InMouseEvent);

    if (!InMouseEvent.IsMouseButtonDown(EKeys::LeftMouseButton))
        return Reply;

    //TextBlock->EnterEditingMode();
    return FReply::Handled();
}
