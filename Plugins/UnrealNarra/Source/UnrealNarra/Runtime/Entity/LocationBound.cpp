#include "LocationBound.h"
#include "NarraPCH.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/Material.h"
#include "Runtime/Narra.h"
#include "Runtime/ProtagonistComponent.h"
#include "Runtime/Entity/NarraEntity.h"
#include "Runtime/Entity/EntityComponent.h"
#include "Engine/StaticMesh.h"



ANLocationBound::ANLocationBound()
{
	SetCanBeDamaged(false);

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BoundingPlane"));

	ConstructorHelpers::FObjectFinder<UStaticMesh> Plane(TEXT("StaticMesh'/UnrealNarra/Editor/LocationBoundingPlane.LocationBoundingPlane'"));
	ConstructorHelpers::FObjectFinder<UMaterial> Grid(TEXT("Material'/UnrealNarra/Editor/LocationBoundMaterial.LocationBoundMaterial'"));

	StaticMeshComponent->SetStaticMesh(Plane.Object);
	StaticMeshComponent->SetMaterial(0, Grid.Object);
    StaticMeshComponent->SetCollisionProfileName(UCollisionProfile::CustomCollisionProfileName);
    StaticMeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    StaticMeshComponent->SetCollisionObjectType(ECC_WorldStatic);
    StaticMeshComponent->SetCollisionResponseToAllChannels(ECR_Overlap);
	StaticMeshComponent->Mobility = EComponentMobility::Static;
	StaticMeshComponent->bIgnoreRadialImpulse = true;
	StaticMeshComponent->bIgnoreRadialForce = true;
	StaticMeshComponent->bApplyImpulseOnDamage = false;
	StaticMeshComponent->SetGenerateOverlapEvents(true);
	StaticMeshComponent->SetCanEverAffectNavigation(false);
	StaticMeshComponent->bHiddenInGame = true;

	RootComponent = StaticMeshComponent;
}

void ANLocationBound::NotifyActorBeginOverlap(AActor* OtherActor)
{
	auto Add = [this, OtherActor]() { CrossingActorsLocations.FindOrAdd(OtherActor) = OtherActor->GetActorLocation(); };

	// Protagonist
	if (OtherActor->FindComponentByClass<UNarraProtagonistComponent>())
		return Add();

    // Tracked objects (Entity)
    if (auto* C = OtherActor->FindComponentByClass<UNarraEntityComponent>())
        if (C->AvailableActions.Contains(UNAction_Move::StaticClass()))
            return Add();

}

void ANLocationBound::NotifyActorEndOverlap(AActor* OtherActor)
{
    if (!Orange_Location.LoadSynchronous() || !Blue_Location.LoadSynchronous())
    {
        UE_LOG(LogNarra, Error, TEXT("NLocationBound {%s} is not properly setup!"), *GetName());
        return;
    }

	if (!CrossingActorsLocations.Contains(OtherActor))
		return;

	FHitResult Hit(ForceInit);
	FCollisionObjectQueryParams TraceObjectParams = FCollisionObjectQueryParams(ECC_WorldStatic);
	FCollisionQueryParams TraceParams = FCollisionQueryParams(FName(TEXT("NLocationBoundTrace")), false, OtherActor);
	GetWorld()->LineTraceSingleByObjectType(Hit, CrossingActorsLocations[OtherActor], OtherActor->GetActorLocation(), TraceObjectParams, TraceParams);

	FVector ActorStartLocation = CrossingActorsLocations[OtherActor];
	
	CrossingActorsLocations.Remove(OtherActor);

	if (Hit.Actor != this)
		return;

	auto* Narra = FNarra::GetInstance();
	UNEntity* TargetLocation = nullptr;

	//actor crossed the plane from it's negative x side to the positive x side
	if (FVector::DotProduct(OtherActor->GetActorLocation() - ActorStartLocation, this->GetActorForwardVector()) > 0)
	{
		TargetLocation = Orange_Location.LoadSynchronous();
	}
	else
	{
		TargetLocation = Blue_Location.LoadSynchronous();
	}
	
	if (auto* Protagonist = OtherActor->FindComponentByClass<UNarraProtagonistComponent>())
	{
		Protagonist->SetLocation(TargetLocation);
		Narra->PerformAction(UNAction_Reach::StaticClass(), { TargetLocation });
	}
	else if (auto* ObjectOrCharacter = OtherActor->FindComponentByClass<UNarraEntityComponent>())
	{
		ObjectOrCharacter->EntityID.LoadSynchronous()->Info.CurrentLocation = TargetLocation;
		Narra->PerformAction(UNAction_Move::StaticClass(), { TargetLocation, ObjectOrCharacter->GetNarraEntity() });
	}
}

