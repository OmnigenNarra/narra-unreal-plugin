#include "SStoryGraphNode_Start.h"
#include "NarraEditorPCH.h"

#include "GraphEditorSettings.h"
#include "SCommentBubble.h"
#include "IDocumentation.h"
#include "TutorialMetaData.h"
#include "Editor/KismetWidgets/Public/SLevelOfDetailBranchNode.h"
#include "Editor/KismetWidgets/Public/SPinTypeSelector.h"
#include  "Editor/Story/Nodes/StoryGraphPins.h"
#include "Editor/Common/NarraStyle.h"
#include "SGraphPanel.h"

void SNStoryGraphNode_Start::UpdateGraphNode()
{
    SAssignNew(LeftNodeBox, SVerticalBox);

    TSharedPtr<SWidget> MainContent = SNew(SOverlay)
			+SOverlay::Slot()
			.VAlign(VAlign_Fill)
			.HAlign(HAlign_Fill)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot()
				.AutoWidth()
				.VAlign(VAlign_Center)
				.Padding(0,0,10,0)
				[
					SNew(STextBlock)
					.Text(FText::FromString("Start"))
					.Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_BaseControlNode))
					.ColorAndOpacity(FNarraStyle::Get()->C_StoryStart)
				]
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
			]
			+ SOverlay::Slot()
			.VAlign(VAlign_Center)
			.HAlign(HAlign_Right)
			[
				SAssignNew(RightNodeBox, SVerticalBox)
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
