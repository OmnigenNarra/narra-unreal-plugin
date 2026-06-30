#pragma once
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "LocationBound.generated.h"

UCLASS(ClassGroup = (Narra))
class ANLocationBound : public AActor
{
	GENERATED_BODY()

public:
	ANLocationBound();

	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
	virtual void NotifyActorEndOverlap(AActor* OtherActor) override;

	UPROPERTY()
	UStaticMeshComponent* StaticMeshComponent;

	UPROPERTY(EditAnywhere, Category = "Narra")
	//TSoftObjectPtr<UNLocation> Location;
		//first location
	TSoftObjectPtr<class UNEntity> Blue_Location;
		//second location
    UPROPERTY(EditAnywhere, Category = "Narra")
    TSoftObjectPtr<class UNEntity> Orange_Location;

	UPROPERTY(SkipSerialization)
	TMap<AActor*, FVector> CrossingActorsLocations;
};
