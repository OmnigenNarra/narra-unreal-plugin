#pragma once
#include "StoryBlock.h"
#include "CustomStoryBlock.generated.h"

// Derived classes should be named UNCustomStoryBlock_NAME
UCLASS(BlueprintType, Abstract)
class UNREALNARRA_API UNCustomStoryBlock : public UNStoryBlock
{
	GENERATED_BODY()

public:
    // IsBlocking

    // Initialize
    // Activate
    // Deactivate
    // Complete
    // ShouldActivateOutLink
    // PostComplete
};
