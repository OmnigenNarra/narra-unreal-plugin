#pragma once
#include "../StoryBlock.h"
#include "Runtime/Fact/NarraFact.h"
#include "StoryBlock_Trigger.generated.h"

UENUM()
enum class ENTriggerActivationMode
{
    OnChange,
    OnIncrease,
    OnDecrease,
    OnValueReached
};

UCLASS(BlueprintType)
class UNREALNARRA_API UNStoryBlock_Trigger : public UNStoryBlock
{
	GENERATED_BODY()

public:
	UNStoryBlock_Trigger();

	virtual bool IsBlocking() const { return true; }

	virtual void Activate() const override;
	virtual void Deactivate() const override;
	virtual void Complete() const override;

	// Begin UObject Interface.
	FString GetDesc() override { return TEXT("Trigger node desc"); };
    virtual void Serialize(FArchive& Ar) override;
    // End UObject Interface

    ENTriggerActivationMode GetActivationMode() const { return ActivationMode; }
    const FString& GetAwaitedValue() const { return AwaitedValue; }

#if WITH_EDITOR
    virtual FString GetComponentTranscript() const override;
    void SetActivationMode(ENTriggerActivationMode Mode);
    void SetAwaitedValue(const FString& NewValue);
#endif

private:
	UFUNCTION()
	void OnFactChanged(UNFact* Fact, const FString& PreviousValue);

    UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "Mode")
    ENTriggerActivationMode ActivationMode;

    UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "Value")
    FString AwaitedValue;
};
