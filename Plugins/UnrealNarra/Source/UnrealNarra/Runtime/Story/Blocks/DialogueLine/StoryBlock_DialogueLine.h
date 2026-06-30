#pragma once
#include "../StoryBlock.h"
#include "Tickable.h"
#include "StoryBlock_DialogueLine.generated.h"

UCLASS(BlueprintType)
class UNREALNARRA_API UNStoryBlock_DialogueLine : public UNStoryBlock, public FTickableGameObject
{
	GENERATED_BODY()

public:
	UNStoryBlock_DialogueLine();

	// Begin UObject Interface.
	FString GetDesc() override { return TEXT("DialogueLine node desc"); };
    virtual void Serialize(FArchive& Ar) override;
    // End UObject Interface

	const auto& GetText() const { return Text; }
    const auto& GetTextID() const { return TextID; }
	const auto& GetTime() const { return Time; }
	const auto& IsExpanded() const { return bIsExpanded; }

#if WITH_EDITOR
    virtual FString GetComponentTranscript() const override;
	void SetText(const FText& InText);
	void SetTextID(const FString& InTextID);
	void SetTime(float InTime);
    void SetExpanded(bool InExpanded);
    void AutogenerateTextID();
#endif

    virtual bool IsBlocking() const override { return true; };
    virtual void Initialize() const override;
	virtual void Complete() const override;
	virtual void Activate() const override;
    virtual void Deactivate() const override;

    virtual void SaveLoadInnerState(FArchive& Ar) const override;

protected:
    //~ Begin FTickableObject Interface
    virtual void Tick(float DeltaTime) override;
    virtual bool IsTickable() const override;
    virtual TStatId GetStatId() const override { return TStatId(); }
    //~ End FTickableObject Interface

    UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "TextID")
    FString TextID;

	UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "Text")
	FText Text;

	UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "Time")
	float Time;

    UPROPERTY()
    bool bIsExpanded;

    // Runtime var
    mutable float RemainingTime;
};
