#include "StoryGraphNode_Event.h"
#include "NarraEditorPCH.h"
#include "SStoryGraphNode_Event.h"
#include "Editor/Common/NarraStyle.h"
#include "Editor/Story/StoryEditor.h"

#include "Runtime/Story/Blocks/Event/StoryBlock_Event.h"

FLinearColor UNStoryGraphNode_Event::GetNodeTitleColor() const
{
    static FColor C = FColor(176, 204, 198,255);
    return C;
}

TSharedPtr<SGraphNode> UNStoryGraphNode_Event::CreateVisualWidget()
{
	return SNew(SNStoryGraphNode_Event, this);
}

void UNStoryGraphNode_Event::SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const
{
    auto* BlockISave = Cast<UNStoryBlock_Event>(BlockToSave);

    JSONMeta.SetStringField(NSID::Node::Event::ID, BlockISave->GetEventID());
}

void UNStoryGraphNode_Event::LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const
{
    auto* BlockILoad = Cast<UNStoryBlock_Event>(BlockToLoad);

    BlockILoad->SetEventID(MetaObj->GetStringField(NSID::Node::Event::ID));
}
