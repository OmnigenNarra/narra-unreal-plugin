#include "StoryGraphNode_Choice.h"
#include "NarraEditorPCH.h"
#include "SStoryGraphNode_Choice.h"
#include "Editor/Common/NarraStyle.h"

#include "Runtime/Story/Blocks/Choice/StoryBlock_Choice.h"

FLinearColor UNStoryGraphNode_Choice::GetNodeTitleColor() const
{
    static FColor C = FColor(87, 163, 189,255);
    return C;
}

TSharedPtr<SGraphNode> UNStoryGraphNode_Choice::CreateVisualWidget()
{
	return SNew(SNStoryGraphNode_Choice, this);
}

void UNStoryGraphNode_Choice::SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const
{
    auto* BlockISave = Cast<UNStoryBlock_Choice>(BlockToSave);

    JSONMeta.SetStringField(NSID::Node::Option::LABEL, BlockISave->GetLabel().ToString());
    JSONMeta.SetNumberField(NSID::Node::Option::ORDER, BlockISave->GetOrder());
}

void UNStoryGraphNode_Choice::LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const
{
    auto* BlockILoad = Cast<UNStoryBlock_Choice>(BlockToLoad);

    BlockILoad->SetLabel(FText::FromString(MetaObj->GetStringField(NSID::Node::Option::LABEL)));
    BlockILoad->SetOrder(MetaObj->GetNumberField(NSID::Node::Option::ORDER));
}
