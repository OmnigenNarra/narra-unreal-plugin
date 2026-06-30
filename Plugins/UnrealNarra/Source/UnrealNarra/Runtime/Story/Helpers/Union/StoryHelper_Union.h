#pragma once
#include "../StoryHelper.h"
#include "StoryHelper_Union.generated.h"

class UNStoryBlock;

UCLASS()
class UNREALNARRA_API UNStoryHelper_Union : public UNStoryHelper
{
    GENERATED_BODY()

public:
    UNStoryHelper_Union();

    // Begin UObject interface
    virtual void Serialize(FArchive& Ar) override;
    // End UObject Interface

    const auto& GetColor() const { return Color; }
    const auto& GetBlocks() const { return Blocks; }

    void SetColor(const FLinearColor& InColor);
    void AddBlock(UNStoryBlock* Block);
    void RemoveBlock(UNStoryBlock* Block);
    void Clear();

protected:
    UPROPERTY()
        FLinearColor Color;

    UPROPERTY()
        TArray<FSoftObjectPath> Blocks;
};