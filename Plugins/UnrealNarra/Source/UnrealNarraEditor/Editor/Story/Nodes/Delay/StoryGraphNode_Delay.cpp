#include "StoryGraphNode_Delay.h"
#include "NarraEditorPCH.h"
#include "SStoryGraphNode_Delay.h"
#include "Editor/Common/NarraStyle.h"

#include "Runtime/Story/Blocks/Delay/StoryBlock_Delay.h"

FLinearColor UNStoryGraphNode_Delay::GetNodeTitleColor() const
{
    static FColor C = FColor(211, 196, 189,255);
    return C;
}

TSharedPtr<SGraphNode> UNStoryGraphNode_Delay::CreateVisualWidget()
{
	return SNew(SNStoryGraphNode_Delay, this);
}

void UNStoryGraphNode_Delay::SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const
{
    auto* BlockISave = Cast<UNStoryBlock_Delay>(BlockToSave);

    JSONMeta.SetNumberField(NSID::Node::Delay::TIME, BlockISave->GetPauseTime());
}

void UNStoryGraphNode_Delay::LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const
{
    auto* BlockILoad = Cast<UNStoryBlock_Delay>(BlockToLoad);

    BlockILoad->SetPauseTime(MetaObj->GetNumberField(NSID::Node::Delay::TIME));
}
