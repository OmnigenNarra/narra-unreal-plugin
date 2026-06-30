#include "CustomStoryGraphNode.h"
#include "NarraEditorPCH.h"
#include "Editor/Common/NarraStyle.h"

void UNCustomStoryGraphNode::SaveToJSON(UNStoryBlock* BlockToSave, class FJsonObject& JSONObj) const
{
    UNStoryGraphNode::SaveToJSON(BlockToSave, JSONObj);

    // Overwrite type.
    JSONObj.SetStringField("Type", "Custom");
}

void UNCustomStoryGraphNode::SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& MetaObj) const
{
    UNStoryGraphNode::SaveToJSONMeta(BlockToSave, MetaObj);

    MetaObj.SetStringField("Type", BlockToSave->GetClass()->GetName().Mid(strlen("NCustomStoryBlock_")));
}

FLinearColor UNCustomStoryGraphNode::GetNodeTitleColor() const
{
    static FColor C = FColor(140, 140, 128,255);
    return C;
}

const FSlateBrush* UNCustomStoryGraphNode::GetIconBrush(int32 Size, const FLinearColor& Color) const
{
    auto* Icon = FNarraStyle::Get()->CreateColoredImageBrush(FString("Editor/Icons/Node/Custom") + FString::FromInt(Size), { (float)Size, (float)Size }, (Color == FLinearColor::Transparent) ? GetNodeTitleColor() : Color);
    return Icon;
}
