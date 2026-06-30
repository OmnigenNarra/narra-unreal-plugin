#include "StoryGraphNode_Action.h"
#include "NarraEditorPCH.h"
#include "Runtime/Story/Blocks/Action/StoryBlock_Action.h"
#include "SStoryGraphNode_Action.h"
#include "Editor/Common/NarraStyle.h"

FLinearColor UNStoryGraphNode_Action::GetNodeTitleColor() const
{
    static FColor C = FColor(255, 126, 138);
    return C;
}

TSharedPtr<SGraphNode> UNStoryGraphNode_Action::CreateVisualWidget()
{
    return SNew(SNStoryGraphNode_Action, this);
}

void UNStoryGraphNode_Action::ReconstructNode()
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

void UNStoryGraphNode_Action::SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const
{
    auto* BlockISave = Cast<UNStoryBlock_Action>(BlockToSave);

    FString ClassName = BlockISave->GetActionType()->GetName();
    ClassName.RemoveFromStart("NAction_");
    JSONMeta.SetStringField(NSID::Node::Action::TYPE, ClassName);
}

void UNStoryGraphNode_Action::LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const
{
    auto* BlockILoad = Cast<UNStoryBlock_Action>(BlockToLoad);

    TArray<UClass*> ActionClasses;
    GetDerivedClasses(UNActionBase::StaticClass(), ActionClasses);

    FString TargetClassName = TEXT("NAction_") + MetaObj->GetStringField(NSID::Node::Action::TYPE);
    UClass** TargetClassIt = ActionClasses.FindByPredicate([&TargetClassName](UClass* Class) {return Class->GetName() == TargetClassName; });

    if (TargetClassIt)
        BlockILoad->SetActionType(*TargetClassIt);
    else
        UE_LOG(LogNarra, Error, TEXT("Invalid Action Type!"));
}
