#include "ProtagonistComponent.h"
#include "NarraPCH.h"
#include "Runtime/Narra.h"
#include "Runtime/UI/NarraHUD.h"

FFindInteractableEntities UNarraProtagonistComponent::FindInteractableEntities;

void UNarraProtagonistComponent::NarraSetLocation(UNEntity * Location)
{
	SetLocation(Location);
}

void UNarraProtagonistComponent::SetLocation(UNEntity * Location)
{
	CurrentLocation = Location;
}

UNEntity * UNarraProtagonistComponent::NarraGetCurrentLocation() const
{
	return GetCurrentLocation();
}

UNarraProtagonistComponent::UNarraProtagonistComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickInterval = 0.1f;
}

void UNarraProtagonistComponent::TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction *ThisTickFunction)
{
	auto* Narra = FNarra::GetInstance();

    if (!Narra->GetPlayerController())
        return Narra->EmitNoControllerErrorMsg(PrimaryComponentTick.TickInterval);

    if (!FindInteractableEntities.IsBound())
        return Narra->EmitNoInteractionModelErrorMsg(PrimaryComponentTick.TickInterval);

    // Fill CurrentEntityComponents in AvailableActions->Params
    FindInteractableEntities.Execute(this);

    // TODO: Refactor & Optimize
    TMap<FString, UNarraEntityComponent*> InteractionsMap;

	for (auto&& Action : AvailableActions)
	{
        if (!Action.CurrentEntityComponent)
            continue;

        // Either is available always (regardless of story) or is active in story.
        if (Action.CurrentEntityComponent->AvailableActions.Contains(Action.ActionType) && 
           (Action.CurrentEntityComponent->AvailableActions[Action.ActionType] || Action.CurrentEntityComponent->EntityID.LoadSynchronous()->IsActiveInStory(Action.ActionType)))
        {
            if (Action.ActionType == UNAction_Approach::StaticClass())
                Narra->PerformAction(UNAction_Approach::StaticClass(), { Action.CurrentEntityComponent->EntityID.LoadSynchronous() });
            else
                InteractionsMap.FindOrAdd(Action.ActionType->GetName()) = Action.CurrentEntityComponent;
        }
        else
        {
            Action.CurrentEntityComponent = nullptr;
        }
	}

    CALL_NARRA_HUD(SetCurrentInteractions, InteractionsMap);
}

class UNarraEntityComponent* UNarraProtagonistComponent::GetCurrentInteractiveEntityComponent(TSubclassOf<UNActionBase> Action) const
{
    auto FoundIt = AvailableActions.FindByPredicate([Action](auto&& Params) { return Params.ActionType == Action; });
    if (!FoundIt)
        return nullptr;

    return FoundIt->CurrentEntityComponent;
}

void UNarraProtagonistComponent::NarraBindFindInteractableEntities(const FFindInteractableEntities& Delegate)
{
    FindInteractableEntities = Delegate;
}
