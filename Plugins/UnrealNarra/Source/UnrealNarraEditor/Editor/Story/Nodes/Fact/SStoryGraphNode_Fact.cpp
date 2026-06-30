#include "SStoryGraphNode_Fact.h"
#include "NarraEditorPCH.h"
#include "Editor/Story/Nodes/Fact/StoryGraphNode_Fact.h"
#include "Runtime/Story/Blocks/Fact/StoryBlock_Fact.h"


#include "GraphEditorSettings.h"
#include "SCommentBubble.h"
#include "IDocumentation.h"
#include "TutorialMetaData.h"
#include "Editor/KismetWidgets/Public/SLevelOfDetailBranchNode.h"
#include "Editor/KismetWidgets/Public/SPinTypeSelector.h"
#include "Editor/Story/Nodes/StoryGraphPins.h"
#include "Editor/Common/NarraStyle.h"

#define LOCTEXT_NAMESPACE "SNStoryGraphNode_Fact"

IMPLEMENT_UENUM_TEXT_CONVERSION(ENFactModificationMode);

TSharedRef<SWidget> SNStoryGraphNode_Fact::CreateNodeContentArea()
{
    NFIELD_Asset("Fact", UNFact::StaticClass());

    NFIELD_Combo_GS(NSID::Node::Fact::MODE, GET_ENUMS_FOR_COMBO_BOX(ENFactModificationMode),
        TNFieldComboGS<ENFactModificationMode>::Getter::CreateLambda([this]() { return Cast<UNStoryBlock_Fact>(GetBlock())->GetModificationMode(); }),
        TNFieldComboGS<ENFactModificationMode>::Setter::CreateLambda([this](auto NewValue) { Cast<UNStoryBlock_Fact>(GetBlock())->SetModificationMode(NewValue); })
    );

    NFIELD_GS(NSID::Node::Fact::VALUE,
        TNFieldGS<FString>::Getter::CreateLambda([this]() { return Cast<UNStoryBlock_Fact>(GetBlock())->GetValue(); }),
        TNFieldGS<FString>::Setter::CreateLambda([this](auto NewValue) { Cast<UNStoryBlock_Fact>(GetBlock())->SetValue(NewValue.Left(100)); })
    );

    return MakeContentArea();
}

#undef LOCTEXT_NAMESPACE
