#pragma once
#include "../StoryGraphNode.h"

#include "StoryGraphNode_Story.generated.h"

UCLASS()
class UNStoryGraphNode_Story : public UNStoryGraphNode
{
	GENERATED_BODY()

public:
	virtual FString GetDesc() override { return TEXT("Starts a sub story"); }
    virtual FString GetCategory() const override { return TEXT("General"); }
    virtual FLinearColor GetNodeTitleColor() const override;
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;
    virtual bool InvertHeaderTextColor() const { return true; }

    virtual bool CanConvertToComponent() const override { return false; }
    virtual void PostInitialize() override;
	virtual void ReconstructNode() override;
	virtual void CreateDefaultOutputPins() override;
};