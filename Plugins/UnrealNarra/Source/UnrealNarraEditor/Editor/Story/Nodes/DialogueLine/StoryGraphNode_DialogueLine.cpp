#include "StoryGraphNode_DialogueLine.h"
#include "NarraEditorPCH.h"
#include "SStoryGraphNode_DialogueLine.h"
#include "Runtime/Story/Blocks/DialogueLine/StoryBlock_DialogueLine.h"
#include "Editor/Common/NarraStyle.h"

FLinearColor UNStoryGraphNode_DialogueLine::GetNodeTitleColor() const
{
    static FColor C = FColor(151, 213, 236,255);
    return C;
}

TSharedPtr<SGraphNode> UNStoryGraphNode_DialogueLine::CreateVisualWidget()
{
	return SNew(SNStoryGraphNode_DialogueLine, this);
}

void UNStoryGraphNode_DialogueLine::SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const
{
    auto* BlockISave = Cast<UNStoryBlock_DialogueLine>(BlockToSave);

    JSONMeta.SetStringField(NSID::Node::DialogueLine::TEXT, BlockISave->GetText().ToString());
    JSONMeta.SetStringField(NSID::Node::DialogueLine::ID, BlockISave->GetTextID());
    JSONMeta.SetNumberField(NSID::Node::DialogueLine::TIME, BlockISave->GetTime());
    JSONMeta.SetBoolField(NSID::Node::DialogueLine::IS_EXPANDED, BlockISave->IsExpanded());
}

void UNStoryGraphNode_DialogueLine::LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const
{
    auto* BlockILoad = Cast<UNStoryBlock_DialogueLine>(BlockToLoad);

    BlockILoad->SetTextID(MetaObj->GetStringField(NSID::Node::DialogueLine::ID));
    BlockILoad->SetText(FText::FromString(MetaObj->GetStringField(NSID::Node::DialogueLine::TEXT)));
    BlockILoad->SetTime(MetaObj->GetNumberField(NSID::Node::DialogueLine::TIME));
    BlockILoad->SetExpanded(MetaObj->GetBoolField(NSID::Node::DialogueLine::IS_EXPANDED));
}
