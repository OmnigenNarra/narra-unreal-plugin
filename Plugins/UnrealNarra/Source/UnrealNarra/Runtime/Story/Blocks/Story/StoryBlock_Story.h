#pragma once
#include "../StoryBlock.h"
#include "StoryBlock_Story.generated.h"


UCLASS(BlueprintType)
class UNREALNARRA_API UNStoryBlock_Story : public UNStoryBlock
{
	GENERATED_BODY()

public:
	UNStoryBlock_Story();

	virtual bool IsBlocking() const override { return true; }
    virtual void Initialize() const override;
	virtual void Activate() const override;
    virtual void Deactivate() const override;
	virtual void Complete() const override;
	virtual void PostComplete() const override;
	virtual bool ShouldActivateOutLink(const FNStoryBlockLink& Link) const override;

	// Begin UObject Interface.
	FString GetDesc() override { return TEXT("Story node desc"); };

#if WITH_EDITOR
    virtual void PreSave(const class ITargetPlatform* TargetPlatform) override;
#endif

protected:
	UFUNCTION()
	void OnStoryCompleted(const FString& EndLabel);

private:
	mutable int32 ReachedEndPinIdx;
};
