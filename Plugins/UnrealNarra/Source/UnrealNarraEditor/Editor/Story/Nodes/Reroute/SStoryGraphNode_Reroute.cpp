#include "SStoryGraphNode_Reroute.h"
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

void SNStoryGraphNode_Reroute::UpdateGraphNode()
{
    InputPins.Empty();
    OutputPins.Empty();

    // Reset variables that are going to be exposed, in case we are refreshing an already setup node.
    RightNodeBox.Reset();
    LeftNodeBox.Reset();

    SAssignNew(LeftNodeBox, SVerticalBox);
    SAssignNew(RightNodeBox, SVerticalBox);

    static auto* HeaderImage = FNarraStyle::Get()->CreateBackgroundBrush(FNarraStyle::Get()->C_StoryStart);

	this->GetOrAddSlot(ENodeZone::Center)
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		[
            SNew(SLevelOfDetailBranchNode)
            .UseLowDetailSlot_Lambda([this]() { return GetOwnerPanel()->GetZoomAmount() < ICON_VIEW_THRESHOLD; })
            .HighDetail()
            [
                SNew(SVerticalBox)
                + SVerticalBox::Slot()
                .AutoHeight()
                [
                    SNew(SBox)
                    .HeightOverride(16)
                    [
                        SNew(SBorder)
                        .BorderImage(HeaderImage)
                    ]
                ]
                + SVerticalBox::Slot()
                .AutoHeight()
                [
                    SNew(SBorder)
                    .BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeAdvancedRecordBg"))
                    [
                        SNew(SBorder)
                        .Padding(1)
                        .BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeAdvancedRecordValueBg"))
                        [
                            SNew(SHorizontalBox)
                            + SHorizontalBox::Slot()
                            .VAlign(VAlign_Center)
                            .HAlign(HAlign_Left)
                            [
                                LeftNodeBox.ToSharedRef()
                            ]
                            + SHorizontalBox::Slot()
                            .VAlign(VAlign_Center)
                            [
                                RightNodeBox.ToSharedRef()
                            ]
                        ]
                    ]
                ]
            ]
            .LowDetail()
            [
                SNew(SOverlay)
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
                    .MinDesiredHeight(50)
                    .MinDesiredWidth(50)
                    [
                        SNew(SBorder)
                        .BorderImage(GetStoryNode()->GetIconBrush(0))
                    ]
                ]
            ]
		]; 

	CreatePinWidgets();
}
