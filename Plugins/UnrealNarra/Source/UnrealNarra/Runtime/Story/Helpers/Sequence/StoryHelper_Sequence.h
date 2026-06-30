#pragma once
#include "../StoryHelper.h"
#include "StoryHelper_Sequence.generated.h"

class UNStoryBlock;
class ULevelSequence;

UCLASS()
class UNREALNARRA_API UNStoryHelper_Sequence : public UNStoryHelper
{
    GENERATED_BODY()

public:
    // Begin UObject interface
    virtual void Serialize(FArchive& Ar) override;
    // End UObject Interface

    const auto& GetBlocks() const { return Blocks; }
    const auto& GetSequence() const { return Sequence; }

    void AddBlock(UNStoryBlock* Block);
    void RemoveBlock(UNStoryBlock* Block);
    void ClearBlocks();
    void SetSequence(ULevelSequence* InSequence);

protected:
    UPROPERTY()
        TArray<FSoftObjectPath> Blocks;

    UPROPERTY()
        TSoftObjectPtr<ULevelSequence> Sequence;
};