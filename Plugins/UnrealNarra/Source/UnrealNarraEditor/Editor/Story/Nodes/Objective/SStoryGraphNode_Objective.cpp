#include "SStoryGraphNode_Objective.h"
#include "StoryGraphNode_Objective.h"
#include "NarraEditorPCH.h"
#include "Runtime/Objective/NarraObjective.h"
#include "Runtime/Story/Blocks/Objective/StoryBlock_Objective.h"


#include "GraphEditorSettings.h"
#include "SCommentBubble.h"
#include "IDocumentation.h"
#include "TutorialMetaData.h"
#include "Editor/KismetWidgets/Public/SLevelOfDetailBranchNode.h"
#include "Editor/KismetWidgets/Public/SPinTypeSelector.h"
#include "Editor/Story/Nodes/StoryGraphPins.h"
#include "Editor/Common/NarraStyle.h"

#define LOCTEXT_NAMESPACE "SNStoryGraphNode_Objective"

IMPLEMENT_UENUM_TEXT_CONVERSION(ENObjectiveState)

TSharedRef<SWidget> SNStoryGraphNode_Objective::CreateNodeContentArea()
{
    NFIELD_Asset("Objective", UNObjective::StaticClass());

    NFIELD_Combo_GS(NSID::Node::Objective::STATE, GET_ENUMS_FOR_COMBO_BOX(ENObjectiveState),
        TNFieldComboGS<ENObjectiveState>::Getter::CreateLambda([this]() { return Cast<UNStoryBlock_Objective>(GetBlock())->GetState(); }),
        TNFieldComboGS<ENObjectiveState>::Setter::CreateLambda([this](auto NewValue) { Cast<UNStoryBlock_Objective>(GetBlock())->SetState(NewValue); })
    );

    return MakeContentArea();
}

#undef LOCTEXT_NAMESPACE