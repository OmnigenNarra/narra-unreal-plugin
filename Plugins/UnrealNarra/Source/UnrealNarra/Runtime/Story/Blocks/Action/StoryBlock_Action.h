#pragma once
#include "../StoryBlock.h"
#include "NarraActions.h"
#include "StoryBlock_Action.generated.h"

UCLASS(BlueprintType)
class UNREALNARRA_API UNStoryBlock_Action : public UNStoryBlock
{
	GENERATED_BODY()

public:
	UNStoryBlock_Action();

	virtual bool IsBlocking() const { return true; }

	virtual void Activate() const override;
	virtual void Deactivate() const override;
	virtual void Complete() const override;

	// Begin UObject Interface.
	FString GetDesc() override { return TEXT("Action node desc"); };
    virtual void Serialize(FArchive& Ar) override;
    // End UObject Interface

    TSubclassOf<UNActionBase> GetActionType() const { return ActionClass ? ActionClass : UNActionBase::StaticClass(); }
    bool IsMatching(TSubclassOf<UNActionBase> ActionType, const TArray<UObject*>& Assets) const;
    auto GetFieldParams() { return GetActionType()->GetDefaultObject<UNActionBase>()->ParamsMap; };

#if WITH_EDITOR
    virtual FString GetComponentTranscript() const override;
	void SetActionType(TSubclassOf<UNActionBase> NewType);
#endif

private:
    UFUNCTION()
    void OnActionPerformed(const TArray<UObject*>& Assets);

	UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "Type")
    TSubclassOf<UNActionBase> ActionClass;

    friend class UNActionBase;
};
