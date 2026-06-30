#pragma once
#include "../StoryBlock.h"
#include "StoryBlock_End.generated.h"


UCLASS(BlueprintType)
class UNREALNARRA_API UNStoryBlock_End : public UNStoryBlock
{
	GENERATED_BODY()

public:
	// Begin UObject Interface.
	FString GetDesc() override { return TEXT("End node desc"); };

	virtual void Complete() const override;
};
