#pragma once
#include "../StoryBlock.h"
#include "StoryBlock_Choice.generated.h"


UCLASS(BlueprintType)
class UNREALNARRA_API UNStoryBlock_Choice : public UNStoryBlock
{
	GENERATED_BODY()

public:
    UNStoryBlock_Choice();

	// Begin UObject Interface.
	FString GetDesc() override { return TEXT("End node desc"); };
    virtual void Serialize(FArchive& Ar) override;
    // End UObject Interface

	virtual bool IsBlocking() const { return true; }

	virtual void Complete() const override;
	virtual void Activate() const override;
    virtual void PostComplete() const override;

    float GetInvisibleTimeout() const { return InvisibleTimeout; }
    const auto& GetLabel() const { return Label; }
    const auto& GetOrder() const { return Order; }

    void SetLabel(const FText& InLabel);
    void SetOrder(int32 InOrder);
	
	UFUNCTION(BlueprintCallable, Category = "Narra|Story|Choice")
	void NarraOnChoiceMade() const;
	void OnChoiceMade() const;

protected:
    UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "Label")
    FText Label;

    UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "Order")
    int32 Order;

    UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "Timeout")
    float InvisibleTimeout = -1.0f;
};
