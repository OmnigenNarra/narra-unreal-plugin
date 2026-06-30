#include "StoryBlock_Objective.h"
#include "NarraPCH.h"
#include "Runtime/Narra.h"
#include "Runtime/Objective/NarraObjective.h"

UNStoryBlock_Objective::UNStoryBlock_Objective()
	: State(ENObjectiveState::Active)
{
    RegisterAssetType(UNObjective::StaticClass());
}

void UNStoryBlock_Objective::Activate() const
{
	Super::Activate();
}

void UNStoryBlock_Objective::Complete() const
{
	auto* Objective = GetAssetFromBlock<UNObjective>(this);
    if (!Objective)
    {
        UE_LOG(LogNarra, Warning, TEXT("Missing objective in story %s block %s"), *GetStory()->GetName(), *GetEditorName());
        return Super::Complete();
    }

	static UEnum* const Enum = FindObjectChecked<UEnum>(ANY_PACKAGE, TEXT("ENObjectiveState"));
	UE_LOG(LogNarra, Warning, TEXT("[Objective:%s] [Complete] Objective %s state changed to: %s"), *EditorName, *Objective->GetName(), *Enum->GetNameByIndex(static_cast<int32>(State)).ToString());
	FNarra::GetInstance()->SetObjective(Objective, State);
	Super::Complete();
}

void UNStoryBlock_Objective::Serialize(FArchive& Ar)
{
    Super::Serialize(Ar);

    Ar << State;
}

#if WITH_EDITOR
FString UNStoryBlock_Objective::GetComponentTranscript() const
{
    UNObjective* Objective = GetAssetFromBlock<UNObjective>(this);
    if (!Objective)
        return "(unset)";

    static UEnum* const Enum = FindObjectChecked<UEnum>(ANY_PACKAGE, TEXT("ENObjectiveState"));
    return Objective->GetName() + " -> " + Enum->GetDisplayNameTextByIndex(static_cast<int32>(State)).ToString();
}

void UNStoryBlock_Objective::SetState(ENObjectiveState NewState)
{
	Modify();
	State = NewState;
}
#endif
