#include "SStoryGraphNode_Event.h"
#include "NarraEditorPCH.h"

#include "GraphEditorSettings.h"
#include "SCommentBubble.h"
#include "IDocumentation.h"
#include "TutorialMetaData.h"
#include "Editor/KismetWidgets/Public/SLevelOfDetailBranchNode.h"
#include "Editor/KismetWidgets/Public/SPinTypeSelector.h"
#include "Editor/Story/Nodes/Event/StoryGraphNode_Event.h"
#include "Runtime/Story/Blocks/Event/StoryBlock_Event.h"
#include "Editor/Common/NarraStyle.h"

#include "UnrealNarraEditor/Editor/Story/StoryEditor.h"

#define LOCTEXT_NAMESPACE "SNStoryGraphNode_Event"

TSharedRef<SWidget> SNStoryGraphNode_Event::CreateNodeContentArea()
{
    NFIELD_GS(NSID::Node::Event::ID,
        TNFieldGS<FString>::Getter::CreateLambda([this]() { return Cast<UNStoryBlock_Event>(GetBlock())->GetEventID(); }),
        TNFieldGS<FString>::Setter::CreateLambda([this](auto NewValue) { Cast<UNStoryBlock_Event>(GetBlock())->SetEventID(NewValue.Left(100)); })
    );

    return MakeContentArea();
}

#undef LOCTEXT_NAMESPACE