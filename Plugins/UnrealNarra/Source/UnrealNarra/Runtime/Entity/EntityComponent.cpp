#include "EntityComponent.h"
#include "NarraPCH.h"
#include "Runtime/Entity/NarraEntity.h"
#include "Runtime/Narra.h"
#include "Components/PrimitiveComponent.h"

void UNarraEntityComponent::BeginPlay()
{
	if(!EntityID.LoadSynchronous())
		return Super::BeginPlay();

	if (AvailableActions.Contains(UNAction_Move::StaticClass()))
		if (auto* C = GetOwner()->FindComponentByClass<UPrimitiveComponent>())
			C->SetGenerateOverlapEvents(true);

    EntityID.LoadSynchronous()->ReferringComponents.Add(this);
	Super::BeginPlay();
}

void UNarraEntityComponent::EndPlay(const EEndPlayReason::Type Reason)
{
	if (!EntityID.LoadSynchronous())
		return Super::EndPlay(Reason);


    EntityID.LoadSynchronous()->ReferringComponents.Remove(this);

    /// We want it really ??? Who put this here ???
	if ((Reason == EEndPlayReason::Destroyed) && !FNarra::GetInstance()->ActionsBeingPerformedViaInput.Contains(UNAction_Destroy::StaticClass()))
        FNarra::GetInstance()->PerformAction(UNAction_Destroy::StaticClass(), { EntityID.LoadSynchronous() });

	Super::EndPlay(Reason);
}

UNEntity* UNarraEntityComponent::GetNarraEntity()
{
	return EntityID.LoadSynchronous();
}
