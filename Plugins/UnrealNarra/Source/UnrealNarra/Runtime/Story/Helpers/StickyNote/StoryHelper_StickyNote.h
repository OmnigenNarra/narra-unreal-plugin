#pragma once
#include "../StoryHelper.h"
#include "StoryHelper_StickyNote.generated.h"

UCLASS(BlueprintType)
class UNREALNARRA_API UNStoryHelper_StickyNote : public UNStoryHelper
{
	GENERATED_BODY()

public:
    UNStoryHelper_StickyNote();

    // Begin UObject interface
    virtual void Serialize(FArchive& Ar) override;
    // End UObject Interface

    const auto& GetText() const { return Text; }
    void SetText(const FText& InText);

protected:
    UPROPERTY()
    FText Text;
};
