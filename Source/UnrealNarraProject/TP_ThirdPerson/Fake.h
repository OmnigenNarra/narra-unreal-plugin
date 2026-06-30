#pragma once
#include "GameFramework/Actor.h"
#include "UnrealNarra/Runtime/Narra.h"
#include "Fake.generated.h"

// Easy way to put Narra on the level and test the runtime.
UCLASS()
class ANarraFake : public AActor
{
	GENERATED_BODY()

public:
	ANarraFake();

	void BeginPlay() override;
	void BeginDestroy() override;
	void Tick(float) override;

	UPROPERTY()
	class UNStory* TestStory;

	//UPROPERTY()
	FNarra* Narra;
};