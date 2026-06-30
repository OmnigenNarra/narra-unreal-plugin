#pragma once
#include "Components/ActorComponent.h"
#include "Runtime/Story/Blocks/Action/NarraActions.h"
#include "Components/SphereComponent.h"
#include "Entity/EntityComponent.h"
#include "ProtagonistComponent.generated.h"

// Config for actions
USTRUCT(BlueprintType)
struct FNActionParams
{
	GENERATED_BODY()

public:
	FNActionParams() : Range(200.0f), CurrentEntityComponent(nullptr) {}
	FNActionParams(TSubclassOf<UNActionBase> ActionType) : ActionType(ActionType), Range(200.0f), CurrentEntityComponent(nullptr) {}

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Narra")
        TSubclassOf<UNActionBase> ActionType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Narra")
		float Range;

    UPROPERTY(Transient, BlueprintReadWrite, Category = "Narra")
        UNarraEntityComponent* CurrentEntityComponent;
};

class UNarraProtagonistComponent;
DECLARE_DYNAMIC_DELEGATE_OneParam(FFindInteractableEntities, UNarraProtagonistComponent*, Protagonist);

UCLASS(ClassGroup = (Narra), meta = (BlueprintSpawnableComponent))
class UNREALNARRA_API UNarraProtagonistComponent : public UActorComponent
{
	GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "Narra|Protagonist")
    static void NarraBindFindInteractableEntities(const FFindInteractableEntities& Delegate);

	UFUNCTION(BlueprintCallable, Category = "Narra|Protagonist")
	void NarraSetLocation(UNEntity* Location);
	void SetLocation(UNEntity* Location);

	UFUNCTION(BlueprintCallable, Category = "Narra|Protagonist")
	UNEntity* NarraGetCurrentLocation() const;
	UNEntity* GetCurrentLocation() const { return CurrentLocation; }

    static FFindInteractableEntities FindInteractableEntities;

	UNarraProtagonistComponent();

	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction *ThisTickFunction);
	class UNarraEntityComponent* GetCurrentInteractiveEntityComponent(TSubclassOf<UNActionBase> Action) const;

    UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Narra|Protagonist")
    TArray<FNActionParams> AvailableActions;

	UPROPERTY(Transient)
	UNEntity* CurrentLocation = nullptr;
};