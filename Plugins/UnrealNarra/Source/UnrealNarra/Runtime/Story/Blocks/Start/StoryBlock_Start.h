#pragma once
#include "../StoryBlock.h"
#include "StoryBlock_Start.generated.h"


UCLASS(BlueprintType)
class UNREALNARRA_API UNStoryBlock_Start : public UNStoryBlock
{
	GENERATED_BODY()

public:
	// Begin UObject Interface.
	FString GetDesc() override { return TEXT("Start node desc"); };
};
