
#include "NarraActions.h"
#include "NarraPCH.h"
#include "Runtime/ProtagonistComponent.h"
#include "UObject/UObjectIterator.h"
#include "Runtime/Entity/EntityComponent.h"
#include "Runtime/Narra.h"
#include "Kismet/GameplayStatics.h"




FString UNActionBase::ActionInterfaceFunctionPrefixName = "NarraAction_";

/// Fake/empty params to run remote function by name
struct FDynamicsArgs {};


void UNActionBase::TryPerform(const TArray<UObject*>& Assets) const
{
    if (!CanPerform(Assets))
        return;

    // Only input-triggered actions can trigger gcd
    if (FNarra::GetInstance()->ActionsBeingPerformedViaInput.Contains(GetClass()))
        FNarra::GetInstance()->BeginGlobalActionCooldown();

    Implementation(Assets);
    OnActionPerformed.Broadcast(Assets);

    TryExecuteActionInterface(Assets);

}

void UNActionBase::ForcePerform(const TArray<UObject*>& Assets) const
{
    Implementation(Assets);
    OnActionPerformed.Broadcast(Assets);
}

void UNActionBase::RegisterParam(const FString& InLabel, UClass* AssetClass, TSet<TSubclassOf<UNEntityType>> EntityTypes /*= TSet<TSubclassOf<UNEntityType>>()*/, bool InMandatory /*=true*/)
{
    ParamsMap.Push(Params(InLabel, AssetClass, EntityTypes, InMandatory));
}

void UNActionBase::TryExecuteActionInterface(const TArray<UObject*>& Assets) const
{
    /// Try to perform additional user effect to this Action

    FString CleanActionName = this->GetClass()->GetName();          /// Example: "NAction_Destroy"
    CleanActionName.RemoveFromStart ("NAction_");                   /// Example: "Destroy"

    auto* Entity = Cast<UNEntity>(Assets[0]);                       /// We are interested only in the first asset, which corresponds to the interacted object
    if ( !Entity )
        return;

    /// Call user function of the actor that was interacted with.
    for (TObjectIterator<UNarraProtagonistComponent> P; P; ++P )
        if (auto* InteractiveEntityComponent = P->GetCurrentInteractiveEntityComponent(GetClass()))
            if (InteractiveEntityComponent->EntityID.LoadSynchronous() == Entity)
                if (auto* Actor = InteractiveEntityComponent->GetOwner())
                {
                    FName SearchFunctionName = FName(*FString::Printf(TEXT("%s%s"), *ActionInterfaceFunctionPrefixName, *CleanActionName));
                    UFunction* FFunction = Actor->FindFunction (SearchFunctionName);
                    if (FFunction)
                    {
                        /// User function found, call it
                        FDynamicsArgs Parameters = FDynamicsArgs();
                        Actor->ProcessEvent (FFunction, &Parameters);
                    }

                    break;
                };
}

UNAction_Collect::UNAction_Collect()
{
    RegisterParam("Object", UNEntity::StaticClass(), { UNEntityTypeObject::StaticClass() });
}

bool UNAction_Collect::CanPerform(const TArray<UObject*>& Assets) const
{
    // TODO Ownership check
    return true;
}

UNAction_Open::UNAction_Open()
{
    RegisterParam("Object", UNEntity::StaticClass(), { UNEntityTypeObject::StaticClass() });
}

bool UNAction_Open::CanPerform(const TArray<UObject*>& Assets) const
{
    auto* Entity = Cast<UNEntity>(Assets[0]);

    // Check if already opened.
    return !(Entity->Info.State & ENEntityState::Opened);
}

void UNAction_Open::Implementation(const TArray<UObject*>& Assets) const
{
    auto* Entity = Cast<UNEntity>(Assets[0]);

    // Open the object
    Entity->Info.State |= ENEntityState::Opened;
    Entity->Info.State &= ~ENEntityState::Closed;
}

UNAction_Close::UNAction_Close()
{
    RegisterParam("Object", UNEntity::StaticClass(), { UNEntityTypeObject::StaticClass() });
}

bool UNAction_Close::CanPerform(const TArray<UObject*>& Assets) const
{
    auto* Entity = Cast<UNEntity>(Assets[0]);

    // Check if already closed.
    return !(Entity->Info.State & ENEntityState::Closed);
}

void UNAction_Close::Implementation(const TArray<UObject*>& Assets) const
{
    auto* Entity = Cast<UNEntity>(Assets[0]);

    // Close the object.
    Entity->Info.State |= ENEntityState::Closed;
    Entity->Info.State &= ~ENEntityState::Opened;
}

UNAction_Reach::UNAction_Reach()
{
    RegisterParam("Destination", UNEntity::StaticClass(), { UNEntityTypeLocation::StaticClass() });
}

void UNAction_Reach::Implementation(const TArray<UObject*>& Assets) const
{
    auto* Location = Cast<UNEntity>(Assets[0]);
	//TODO change location of a given protagonist when graph will enable this functionality
	for (TObjectIterator<UNarraProtagonistComponent> ClassIt; ClassIt; ++ClassIt)
		ClassIt->SetLocation(Location);
}

bool UNAction_Reach::IsAlreadyPerformed(const TArray<UObject*>& Assets) const
{
	//TODO check Assets for null here otherwise crash!!!

    //auto* Location = Cast<UNEntity>(Assets[0]);
	//TODO should check indyvidual actor, should be able to pick protagonist from the graph
	//as location in narra does not exists anymore, we wont be checking this untill its fixed
    //return FNarra::GetInstance()->GetCurrentLocation() == Location;
	return false;
}

UNAction_Receive::UNAction_Receive()
{
    RegisterParam("Giver", UNEntity::StaticClass(), { UNEntityTypeCharacter::StaticClass() });
    RegisterParam("Object", UNEntity::StaticClass(), { UNEntityTypeObject::StaticClass() });
}

void UNAction_Receive::Implementation(const TArray<UObject*>& Assets) const
{
    auto* Giver = Cast<UNEntity>(Assets[0]);
    auto* Object = Cast<UNEntity>(Assets[1]);

    // Transfer ownership
    Giver->Info.OwnedEntities.Remove(Object);
    Object->Info.Owner = GetProtagonistEntity();
    GetProtagonistEntity()->Info.OwnedEntities.Push(Object);
}

UNAction_Transform::UNAction_Transform()
{
    RegisterParam("From", UNEntity::StaticClass(), { UNEntityTypeObject::StaticClass(), UNEntityTypeCharacter::StaticClass() });
    RegisterParam("To", UNEntity::StaticClass(), { UNEntityTypeObject::StaticClass(), UNEntityTypeCharacter::StaticClass() });
}

void UNAction_Transform::Implementation(const TArray<UObject*>& Assets) const
{
    auto* OldEntity = Cast<UNEntity>(Assets[0]);
    auto* NewEntity = Cast<UNEntity>(Assets[1]);

    // Update components referring to the entity.
    NewEntity->ReferringComponents = OldEntity->ReferringComponents;
    OldEntity->ReferringComponents.Empty();

    for (auto* RefComp : NewEntity->ReferringComponents)
        RefComp->EntityID = NewEntity;
}

UNAction_Destroy::UNAction_Destroy()
{
    RegisterParam("Object", UNEntity::StaticClass(), { UNEntityTypeObject::StaticClass() });
}

void UNAction_Destroy::Implementation(const TArray<UObject*>& Assets) const
{
    auto* Entity = Cast<UNEntity>(Assets[0]);

    // Destroy the actor that was interacted with.
    for (TObjectIterator<UNarraProtagonistComponent> P; P; ++P)
        if (auto* InteractiveEntityComponent = P->GetCurrentInteractiveEntityComponent(GetClass()))
            if (InteractiveEntityComponent->EntityID.LoadSynchronous() == Entity)
                if (auto* Actor = InteractiveEntityComponent->GetOwner())
                {
                    Actor->GetWorld()->DestroyActor(Actor);
                    break;
                }
}

UNAction_Interact::UNAction_Interact()
{
    RegisterParam("Object", UNEntity::StaticClass(), { UNEntityTypeObject::StaticClass() });
}

UNAction_Experience::UNAction_Experience()
{
    RegisterParam("Story", UNStory::StaticClass());
}

UNAction_Move::UNAction_Move()
{
    RegisterParam("Entity", UNEntity::StaticClass(), { UNEntityTypeObject::StaticClass(), UNEntityTypeCharacter::StaticClass() });
    RegisterParam("Destination", UNEntity::StaticClass(), { UNEntityTypeLocation::StaticClass() });
}

UNAction_Approach::UNAction_Approach()
{
    RegisterParam("Entity", UNEntity::StaticClass(), { UNEntityTypeObject::StaticClass(), UNEntityTypeCharacter::StaticClass() });
}

