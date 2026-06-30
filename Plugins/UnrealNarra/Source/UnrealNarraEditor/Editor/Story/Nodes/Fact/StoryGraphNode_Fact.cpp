#include "StoryGraphNode_Fact.h"
#include "NarraEditorPCH.h"
#include "SStoryGraphNode_Fact.h"
#include "Editor/Common/NarraStyle.h"

FLinearColor UNStoryGraphNode_Fact::GetNodeTitleColor() const
{
    static FColor C = FColor(154, 185, 153);
    return C;
}

TSharedPtr<SGraphNode> UNStoryGraphNode_Fact::CreateVisualWidget()
{
	return SNew(SNStoryGraphNode_Fact, this);
}

void UNStoryGraphNode_Fact::SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const
{
    auto* BlockISave = Cast<UNStoryBlock_Fact>(BlockToSave);

    static UEnum* const Enum = FindObjectChecked<UEnum>(ANY_PACKAGE, TEXT("ENFactModificationMode"));
    JSONMeta.SetStringField(NSID::Node::Fact::MODE, Enum->GetNameStringByValue(static_cast<int64>(BlockISave->GetModificationMode())));
    JSONMeta.SetStringField(NSID::Node::Fact::VALUE, BlockISave->GetValue());
}

void UNStoryGraphNode_Fact::LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const
{
    auto* BlockILoad = Cast<UNStoryBlock_Fact>(BlockToLoad);

    static UEnum* const Enum = FindObjectChecked<UEnum>(ANY_PACKAGE, TEXT("ENFactModificationMode"));
    BlockILoad->SetModificationMode(static_cast<ENFactModificationMode>(Enum->GetValueByNameString(MetaObj->GetStringField(NSID::Node::Fact::MODE))));
    BlockILoad->SetValue(MetaObj->GetStringField(NSID::Node::Fact::VALUE));
}
