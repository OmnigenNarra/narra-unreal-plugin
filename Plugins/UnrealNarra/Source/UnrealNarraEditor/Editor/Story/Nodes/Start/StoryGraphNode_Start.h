#pragma once
#include "../StoryGraphNode.h"

#include "StoryGraphNode_Start.generated.h"

UCLASS()
class UNStoryGraphNode_Start : public UNStoryGraphNode
{
	GENERATED_BODY()

public:
    virtual bool IsRootNode() const override { return true; }
    virtual bool CanConvertToComponent() const override { return false; }
	virtual FString GetDesc() override { return TEXT("Begins this story"); }
    virtual FLinearColor GetNodeTitleColor() const override;
    virtual bool HasAdvancedView() const { return false; }
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;

    virtual void AllocateDefaultPins() override;
    virtual bool CanHaveComponents() const override { return false; }
};