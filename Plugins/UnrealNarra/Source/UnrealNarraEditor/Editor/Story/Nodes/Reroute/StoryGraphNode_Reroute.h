#pragma once
#include "../StoryGraphNode.h"
#include "StoryGraphNode_Reroute.generated.h"

UCLASS()
class UNStoryGraphNode_Reroute : public UNStoryGraphNode
{
	GENERATED_BODY()

public:
    virtual bool CanConvertToComponent() const override { return false; }
    virtual FString GetCategory() const override { return TEXT("General"); }
	virtual FString GetDesc() override { return TEXT("Node with pins only"); }
    virtual bool HasAdvancedView() const { return false; }
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;
    virtual bool CanHaveComponents() const override { return false; }
    virtual const FSlateBrush* GetIconBrush(int32, const FLinearColor& = FLinearColor::Transparent) const override;
};