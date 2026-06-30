#include "StoryGraphNode_ChoiceTimeout.h"
#include "NarraEditorPCH.h"
#include "SStoryGraphNode_ChoiceTimeout.h"
#include "Editor/Common/NarraStyle.h"

#include "Runtime/Story/Blocks/Choice/StoryBlock_ChoiceTimeout.h"

FLinearColor UNStoryGraphNode_ChoiceTimeout::GetNodeTitleColor() const
{
    static FColor C = FColor(65, 128, 152,255);
    return C;
}

TSharedPtr<SGraphNode> UNStoryGraphNode_ChoiceTimeout::CreateVisualWidget()
{
	return SNew(SNStoryGraphNode_ChoiceTimeout, this);
}

void UNStoryGraphNode_ChoiceTimeout::SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const
{
    auto* BlockISave = Cast<UNStoryBlock_ChoiceTimeout>(BlockToSave);

    JSONMeta.SetNumberField(NSID::Node::TimeoutOption::TIMEOUT, BlockISave->GetInvisibleTimeout());
}

void UNStoryGraphNode_ChoiceTimeout::LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const
{
    auto* BlockILoad = Cast<UNStoryBlock_ChoiceTimeout>(BlockToLoad);

    BlockILoad->SetInvisibleTimeout(MetaObj->GetNumberField(NSID::Node::TimeoutOption::TIMEOUT));
}
