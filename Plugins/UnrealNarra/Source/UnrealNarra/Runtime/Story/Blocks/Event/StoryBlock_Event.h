#pragma once
#include "../StoryBlock.h"
#include "StoryBlock_Event.generated.h"


UCLASS(BlueprintType)
class UNREALNARRA_API UNStoryBlock_Event : public UNStoryBlock
{
	GENERATED_BODY()

public:
	UNStoryBlock_Event();

	// Begin UObject Interface.
	FString GetDesc() override { return TEXT("End node desc"); };
    virtual void Serialize(FArchive& Ar) override;
    // End UObject Interface

	const auto& GetEventID() const { return EventID; }

	virtual void Complete() const override;
	virtual void Activate() const override;

#if WITH_EDITOR
    virtual FString GetComponentTranscript() const override;
	void SetEventID(const FString& NewID);
#endif

protected:
	UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "Event ID")
		FString EventID;
};
