#include "StoryGraphNode_Trigger.h"
#include "NarraEditorPCH.h"
#include "SStoryGraphNode_Trigger.h"
#include "Runtime/Story/NarraStory.h"
#include "Editor/Common/NarraStyle.h"
#include "Runtime/Story/Blocks/Trigger/StoryBlock_Trigger.h"

FLinearColor UNStoryGraphNode_Trigger::GetNodeTitleColor() const
{
    static FColor C = FColor(206, 129, 135);
    return C;
}

TSharedPtr<SGraphNode> UNStoryGraphNode_Trigger::CreateVisualWidget()
{
	return SNew(SNStoryGraphNode_Trigger, this);
}

void UNStoryGraphNode_Trigger::ReconstructNode()
{
	// Most likely we also need to make sure the new connections are ok
	Modify();

	// Clear previously set messages
	ErrorMsg.Reset();

	// Break any links to 'orphan' pins
	for (UEdGraphPin* Pin : Pins)
	{
		TArray<UEdGraphPin*>& LinkedToRef = Pin->LinkedTo;
		for (UEdGraphPin* OtherPin : LinkedToRef)
		{
			// If we are linked to a pin that its owner doesn't know about, break that link
			if (!OtherPin->GetOwningNode()->Pins.Contains(OtherPin))
			{
				Pin->LinkedTo.Remove(OtherPin);
			}
		}
	}
}

void UNStoryGraphNode_Trigger::SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const
{
    auto* BlockISave = Cast<UNStoryBlock_Trigger>(BlockToSave);

    static UEnum* const Enum = FindObjectChecked<UEnum>(ANY_PACKAGE, TEXT("ENTriggerActivationMode"));
    JSONMeta.SetStringField(NSID::Node::Trigger::MODE, Enum->GetNameStringByValue(static_cast<int64>(BlockISave->GetActivationMode())));
    JSONMeta.SetStringField(NSID::Node::Trigger::VALUE, BlockISave->GetAwaitedValue());
}

void UNStoryGraphNode_Trigger::LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const
{
    auto* BlockILoad = Cast<UNStoryBlock_Trigger>(BlockToLoad);

    static UEnum* const Enum = FindObjectChecked<UEnum>(ANY_PACKAGE, TEXT("ENTriggerActivationMode"));
    BlockILoad->SetActivationMode(static_cast<ENTriggerActivationMode>(Enum->GetValueByNameString(MetaObj->GetStringField(NSID::Node::Trigger::MODE))));
    BlockILoad->SetAwaitedValue(MetaObj->GetStringField(NSID::Node::Trigger::VALUE));
}
