#include "SStoryGraphNode_End.h"
#include "NarraEditorPCH.h"

#include "GraphEditorSettings.h"
#include "SCommentBubble.h"
#include "IDocumentation.h"
#include "TutorialMetaData.h"
#include "Editor/KismetWidgets/Public/SLevelOfDetailBranchNode.h"
#include "Editor/KismetWidgets/Public/SPinTypeSelector.h"
#include "Editor/Story/Nodes/End/StoryGraphNode_End.h"
#include "Editor/Common/NarraStyle.h"
#include "Editor/Story/StoryEditor.h"

#define LOCTEXT_NAMESPACE "SNStoryGraphNode_End"

void SNStoryGraphNode_End::UpdateGraphNode()
{
    if (GetBlock() == nullptr) return;

    SAssignNew(RightNodeBox, SVerticalBox);
    
    TSharedPtr<SWidget> MainContent = SNew(SOverlay)
			+SOverlay::Slot()
			.VAlign(VAlign_Fill)
			.HAlign(HAlign_Fill)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot()
				.AutoWidth()
				[
					SNew(SBox)
					.WidthOverride(FNarraStyle::Get()->SH_MinBaseNode)
					.MinDesiredHeight(FNarraStyle::Get()->SV_MinBaseNode)
					[
						SNew(SBorder)
						.BorderImage(FNarraStyle::Get()->GetBrush("Story.StartNode"))
					]
				]
				+ SHorizontalBox::Slot()
				.AutoWidth()
				.VAlign(VAlign_Center)
				.Padding(10,0,0,0)
				[
					SAssignNew(NodeTitleBox, SBorder)
					.BorderBackgroundColor_Lambda([this]() { return NodeTitleBox->IsHovered() || InlineEditableText->HasKeyboardFocus() ? FLinearColor::White : FLinearColor::Transparent; })
					[
						SAssignNew(InlineEditableText, SInlineEditableTextBlock)
						.Text_Lambda([this]() { return FText::FromString(GetBlock()->GetEditorName()); })
						.Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeName))
						.ColorAndOpacity(FNarraStyle::Get()->C_Header)
						.OnTextCommitted_Lambda([this](const FText& NewText, ETextCommit::Type)
                        {
                            FScopedTransaction const Transaction(LOCTEXT("StoryEditEndRename", "Change End Name"));
                            GetStoryNode()->Modify();

                            GetBlock()->SetEditorName(NewText.ToString().Left(30));
                            FNStoryEditor::OnUpdateStoryNodes.Broadcast(GetStoryNode()->GetStory());
                        })
					]
				]
			]
			+ SOverlay::Slot()
			.VAlign(VAlign_Center)
			.HAlign(HAlign_Left)
			[
				SAssignNew(LeftNodeBox, SVerticalBox)
				.RenderTransform(FVector2D(FNarraStyle::Get()->S_PinTranslationLeft, 0))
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
                MainContent.ToSharedRef()
            ]
            .LowDetail()
            [
                CreateIconView()
            ]
		];

	CreatePinWidgets();
}

#undef LOCTEXT_NAMESPACE