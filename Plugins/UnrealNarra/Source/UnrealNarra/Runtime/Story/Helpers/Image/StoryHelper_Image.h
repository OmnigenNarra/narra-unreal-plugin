#pragma once
#include "../StoryHelper.h"
#include "StoryHelper_Image.generated.h"

UCLASS(BlueprintType)
class UNREALNARRA_API UNStoryHelper_Image : public UNStoryHelper
{
	GENERATED_BODY()

public:
    UNStoryHelper_Image();

    // Begin UObject interface
    virtual void Serialize(FArchive& Ar) override;
    // End UObject Interface

    const auto& GetURL() const { return URL; }
    void SetURL(const FString& InURL);

    const auto& GetDescription() const { return Description; }
    void SetDescription(const FString& InDescription);

protected:
    UPROPERTY()
    FString URL;

    UPROPERTY()
    FString Description;
};
