#include "StoryGraphNode_Objective.h"
#include "NarraEditorPCH.h"
#include "SStoryGraphNode_Objective.h"
#include "Editor/Common/NarraStyle.h"
#include "Runtime/Story/Blocks/Objective/StoryBlock_Objective.h"

FLinearColor UNStoryGraphNode_Objective::GetNodeTitleColor() const
{
    static FColor C = FColor(159, 222, 159);
    return C;
}

TSharedPtr<SGraphNode> UNStoryGraphNode_Objective::CreateVisualWidget()
{
	return SNew(SNStoryGraphNode_Objective, this);
}

void UNStoryGraphNode_Objective::SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const
{
    auto* BlockISave = Cast<UNStoryBlock_Objective>(BlockToSave);

    static UEnum* const Enum = FindObjectChecked<UEnum>(ANY_PACKAGE, TEXT("ENObjectiveState"));
    JSONMeta.SetStringField(NSID::Node::Objective::STATE, Enum->GetNameStringByValue(static_cast<int64>(BlockISave->GetState())));
}

void UNStoryGraphNode_Objective::LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const
{
    auto* BlockILoad = Cast<UNStoryBlock_Objective>(BlockToLoad);

    static UEnum* const Enum = FindObjectChecked<UEnum>(ANY_PACKAGE, TEXT("ENObjectiveState"));
    BlockILoad->SetState(static_cast<ENObjectiveState>(Enum->GetValueByNameString(MetaObj->GetStringField(NSID::Node::Objective::STATE))));
}
