#include "StoryBlock_ChoiceTimeout.h"
#include "NarraPCH.h"
#include "AssetData.h"
#include "Runtime/Narra.h"
#include "Runtime/UI/NarraHUD.h"
#include "GameFramework/HUD.h"

void UNStoryBlock_ChoiceTimeout::Activate() const
{
	UE_LOG(LogNarra, Log, TEXT("[TimeoutOption] [Activate] Timeout option added: %s"), *EditorName);

    CALL_NARRA_HUD(AddChoiceOption, FText::GetEmpty(), this, InvisibleTimeout);

	UNStoryBlock::Activate();
	// Do not complete now. See OnChoiceMade()
}

void UNStoryBlock_ChoiceTimeout::SetInvisibleTimeout(float NewInvisibleTimeout)
{
    Modify();
    InvisibleTimeout = NewInvisibleTimeout;
}
