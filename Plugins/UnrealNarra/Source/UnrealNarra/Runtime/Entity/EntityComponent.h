#pragma once
#include "Components/ActorComponent.h"
#include "Runtime/Story/Blocks/Action/StoryBlock_Action.h"
#include "Runtime/Entity/NarraEntity.h"
#include "EntityComponent.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnEntityActionPerformed)

UCLASS(BlueprintType, ClassGroup = (Narra), meta = (BlueprintSpawnableComponent))
class UNREALNARRA_API UNarraEntityComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;
	UNEntity* GetNarraEntity();

	AActor* Indicator;

	// What can the protagonist do with this Entity?
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Narra")
		TMap<TSubclassOf<UNActionBase>, bool> AvailableActions;

	// Reference to UNEntity
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Narra")
		TSoftObjectPtr<UNEntity> EntityID;
};
