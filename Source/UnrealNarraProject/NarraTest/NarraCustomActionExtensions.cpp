#include "NarraCustomActionExtensions.h"

#include "UnrealNarra/Runtime/ProtagonistComponent.h"
#include "UObject/UObjectIterator.h"
#include "UnrealNarra/Runtime/Entity/NarraEntity.h"


void UNAction_Teleport::Implementation(const TArray<UObject*>& Assets) const
{
	//teleport player with narra component to the x=0, y=0, z=0 location 
	for (TObjectIterator<UNarraProtagonistComponent> P; P; ++P)
	{
		AActor* actor = P->GetOwner();
		if (actor)
			actor->SetActorLocation(FVector(0, 0, 0));
	}
}

UNAction_TeleportWithCondition::UNAction_TeleportWithCondition()
{
	RegisterParam("Object", UNEntity::StaticClass(), { UNEntityTypeObject::StaticClass() });
}