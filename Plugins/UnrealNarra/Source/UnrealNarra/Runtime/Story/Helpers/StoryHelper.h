#pragma once
#include "CoreMinimal.h"
#include "Core/Public/Math/IntPoint.h"
#include "CoreTypes.h"
#include "NarraVersion.h"
#include "StoryHelper.generated.h"

UCLASS()
class UNREALNARRA_API UNStoryHelper : public UObject
{
    GENERATED_BODY()

public:
    UNStoryHelper();

    // Begin UObject interface
    virtual void Serialize(FArchive& Ar) override;
    // End UObject Interface

    const auto& GetLabel() const { return Label; };
    const auto& GetPosition() const { return Position; };
    const auto& GetSize() const { return Size; };

    void SetLabel(const FString& InLabel);
    void SetPosition(const FIntPoint& InPosition);
    void SetSize(const FIntPoint& InSize);

    class UNStory* GetStory() const;
    virtual bool Modify(bool bAlwaysMarkDirty = true);

protected:
    UPROPERTY()
        FString Label;

    UPROPERTY()
        FIntPoint Position;

    UPROPERTY()
        FIntPoint Size;

    // Used in load
    Narra::EVersion Version;
};