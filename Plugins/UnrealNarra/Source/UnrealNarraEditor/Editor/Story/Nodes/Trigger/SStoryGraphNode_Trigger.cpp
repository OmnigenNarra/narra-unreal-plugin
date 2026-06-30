#include "SStoryGraphNode_Trigger.h"
#include "NarraEditorPCH.h"
#include "Runtime/Story/Blocks/Trigger/StoryBlock_Trigger.h"
#include "Runtime/Story/NarraStory.h"


IMPLEMENT_UENUM_TEXT_CONVERSION(ENTriggerActivationMode);

TSharedRef<SWidget> SNStoryGraphNode_Trigger::CreateNodeContentArea()
{
    NFIELD_Asset("Fact", UNFact::StaticClass());

    NFIELD_Combo_GS("Mode", GET_ENUMS_FOR_COMBO_BOX(ENTriggerActivationMode),
        TNFieldComboGS<ENTriggerActivationMode>::Getter::CreateLambda([this]() { return Cast<UNStoryBlock_Trigger>(GetBlock())->GetActivationMode(); }),
        TNFieldComboGS<ENTriggerActivationMode>::Setter::CreateLambda([this](auto NewValue) { Cast<UNStoryBlock_Trigger>(GetBlock())->SetActivationMode(NewValue); UpdateGraphNode(); })
    );

    if (Cast<UNStoryBlock_Trigger>(GetBlock())->GetActivationMode() == ENTriggerActivationMode::OnValueReached)
    {
        NFIELD_GS("Value",
            TNFieldGS<FString>::Getter::CreateLambda([this]() { return Cast<UNStoryBlock_Trigger>(GetBlock())->GetAwaitedValue(); }),
            TNFieldGS<FString>::Setter::CreateLambda([this](auto NewValue) { Cast<UNStoryBlock_Trigger>(GetBlock())->SetAwaitedValue(NewValue.Left(100)); })
        );
    }

    return MakeContentArea();
}
