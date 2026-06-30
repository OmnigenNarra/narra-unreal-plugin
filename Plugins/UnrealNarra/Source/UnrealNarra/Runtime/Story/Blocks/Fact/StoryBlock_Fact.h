#pragma once
#include "../StoryBlock.h"
#include "Runtime/Fact/NarraFact.h"
#include "Runtime/Common/RuntimeUtils.h"
#include "StoryBlock_Fact.generated.h"

UCLASS(BlueprintType)
class UNREALNARRA_API UNStoryBlock_Fact : public UNStoryBlock
{
	GENERATED_BODY()

public:
	UNStoryBlock_Fact();

	virtual void Activate() const override;
	virtual void Complete() const override;

	// Begin UObject Interface.
	FString GetDesc() override { return TEXT("Fact node desc"); };
    virtual void Serialize(FArchive& Ar) override;
    // End UObject Interface

	ENFactModificationMode GetModificationMode() const { return ModificationMode; }
	const FString& GetValue() const { return Value; }

#if WITH_EDITOR
    virtual FString GetComponentTranscript() const override;
	void SetModificationMode(ENFactModificationMode Mode);
	void SetValue(const FString& NewValue);
#endif

protected:
	UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "Modification Mode")
	ENFactModificationMode ModificationMode;

	UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "Value")
	FString Value;
};
