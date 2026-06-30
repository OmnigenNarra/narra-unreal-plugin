#include "SStoryGraphNode_Delay.h"
#include "NarraEditorPCH.h"

#include "GraphEditorSettings.h"
#include "SCommentBubble.h"
#include "IDocumentation.h"
#include "TutorialMetaData.h"
#include "Editor/KismetWidgets/Public/SLevelOfDetailBranchNode.h"
#include "Editor/KismetWidgets/Public/SPinTypeSelector.h"
#include "Editor/Story/Nodes/Delay/StoryGraphNode_Delay.h"
#include "Runtime/Story/Blocks/Delay/StoryBlock_Delay.h"
#include "Editor/Common/NarraStyle.h"

#define LOCTEXT_NAMESPACE "SNStoryGraphNode_Delay"

TSharedRef<SWidget> SNStoryGraphNode_Delay::CreateNodeContentArea()
{
    NFIELD_GS(NSID::Node::Delay::TIME,
        TNFieldGS<float>::Getter::CreateLambda([this]() { return Cast<UNStoryBlock_Delay>(GetBlock())->GetPauseTime(); }),
        TNFieldGS<float>::Setter::CreateLambda([this](auto NewValue) { Cast<UNStoryBlock_Delay>(GetBlock())->SetPauseTime(FMath::Clamp(NewValue, 0.0f, FLT_MAX)); })
    );

    return MakeContentArea();
}

#undef LOCTEXT_NAMESPACE