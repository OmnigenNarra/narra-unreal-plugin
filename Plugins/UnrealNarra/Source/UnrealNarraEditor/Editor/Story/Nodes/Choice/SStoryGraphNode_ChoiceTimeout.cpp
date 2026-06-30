#include "SStoryGraphNode_ChoiceTimeout.h"
#include "StoryGraphNode_ChoiceTimeout.h"
#include "NarraEditorPCH.h"
#include "Runtime/Story/Blocks/Choice/StoryBlock_ChoiceTimeout.h"

TSharedRef<SWidget> SNStoryGraphNode_ChoiceTimeout::CreateNodeContentArea()
{
    NFIELD_GS(NSID::Node::TimeoutOption::TIMEOUT,
        TNFieldGS<float>::Getter::CreateLambda([this]() { return Cast<UNStoryBlock_ChoiceTimeout>(GetBlock())->GetInvisibleTimeout(); }),
        TNFieldGS<float>::Setter::CreateLambda([this](auto NewValue) { Cast<UNStoryBlock_ChoiceTimeout>(GetBlock())->SetInvisibleTimeout(FMath::Clamp(NewValue, 0.0f, FLT_MAX)); })
    );

    return MakeContentArea();
}
