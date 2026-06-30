#include "StoryGraphNode_Sound.h"
#include "NarraEditorPCH.h"
#include "SStoryGraphNode_Sound.h"
#include "Editor/Common/NarraStyle.h"
#include "Runtime/Story/Blocks/Sound/StoryBlock_Sound.h"

FLinearColor UNStoryGraphNode_Sound::GetNodeTitleColor() const
{
    static FColor C = FColor(218, 188, 218,255);
    return C;
}

TSharedPtr<SGraphNode> UNStoryGraphNode_Sound::CreateVisualWidget()
{
	return SNew(SNStoryGraphNode_Sound, this);
}

void UNStoryGraphNode_Sound::SaveToJSONMeta(UNStoryBlock* BlockToSave, FJsonObject& JSONMeta) const
{
    auto* BlockISave = Cast<UNStoryBlock_Sound>(BlockToSave);

    JSONMeta.SetBoolField(NSID::Node::Sound::IS_3D, BlockISave->Is3D());
}

void UNStoryGraphNode_Sound::LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const
{
    auto* BlockILoad = Cast<UNStoryBlock_Sound>(BlockToLoad);

    BlockILoad->Set3D(MetaObj->GetBoolField(NSID::Node::Sound::IS_3D));
}
