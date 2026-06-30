#pragma once
#include "../Choice/StoryBlock_Choice.h"
#include "StoryBlock_ChoiceTimeout.generated.h"


UCLASS(BlueprintType)
class UNREALNARRA_API UNStoryBlock_ChoiceTimeout : public UNStoryBlock_Choice
{
	GENERATED_BODY()

public:
	// Begin UObject Interface.
	FString GetDesc() override { return TEXT("Timeout Option desc"); };

	virtual void Activate() const override;

    void SetInvisibleTimeout(float NewInvisibleTimeout);
};
