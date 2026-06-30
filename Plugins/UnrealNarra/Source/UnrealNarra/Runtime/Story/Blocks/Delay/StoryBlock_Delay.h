#pragma once
#include "../StoryBlock.h"
#include "Tickable.h"
#include "StoryBlock_Delay.generated.h"


UCLASS(BlueprintType)
class UNREALNARRA_API UNStoryBlock_Delay : public UNStoryBlock, public FTickableGameObject
{
	GENERATED_BODY()

public:
	UNStoryBlock_Delay();

	// Begin UObject Interface.
	FString GetDesc() override { return TEXT("End node desc"); };
    virtual void Serialize(FArchive& Ar) override;
    // End UObject Interface

	float GetPauseTime() const { return PauseTime; };

    virtual void Initialize() const override;
	virtual void Complete() const override;
	virtual void Activate() const override;
	virtual bool IsBlocking() const override { return true; }

    virtual void SaveLoadInnerState(FArchive& Ar) const override;

#if WITH_EDITOR
    virtual FString GetComponentTranscript() const override;
    void SetPauseTime(float NewPauseTime);
#endif

protected:
    //~ Begin FTickableObject Interface
    virtual void Tick(float DeltaTime) override;
    virtual bool IsTickable() const override;
    virtual TStatId GetStatId() const override { return TStatId(); }
    //~ End FTickableObject Interface

    UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "Time")
	float PauseTime;

    // Runtime var
    mutable float RemainingTime;
};
