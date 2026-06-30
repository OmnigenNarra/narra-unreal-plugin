#pragma once
#include "../StoryBlock.h"
#include "Runtime/Objective/NarraObjective.h"
#include "StoryBlock_Objective.generated.h"

UCLASS(BlueprintType)
class UNREALNARRA_API UNStoryBlock_Objective : public UNStoryBlock
{
	GENERATED_BODY()

public:
	UNStoryBlock_Objective();

	virtual void Activate() const override;
	virtual void Complete() const override;

	// Begin UObject Interface.
	FString GetDesc() override { return TEXT("Objective node desc"); };
    virtual void Serialize(FArchive& Ar) override;
    // End UObject Interface

	const auto& GetState() const { return State; }

#if WITH_EDITOR
    virtual FString GetComponentTranscript() const override;
	void SetState(ENObjectiveState NewState);
#endif

protected:
	UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "State")
	ENObjectiveState State;
};
