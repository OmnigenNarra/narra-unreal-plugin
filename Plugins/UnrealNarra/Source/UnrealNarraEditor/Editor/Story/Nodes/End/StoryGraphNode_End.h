#pragma once
#include "../StoryGraphNode.h"

#include "StoryGraphNode_End.generated.h"

UCLASS()
class UNStoryGraphNode_End : public UNStoryGraphNode
{
    GENERATED_BODY()

public:
	virtual FString GetDesc() override { return TEXT("Ends this story, deactivating all active nodes including substories"); }
    virtual FString GetCategory() const override { return TEXT("General"); }
    virtual FLinearColor GetNodeTitleColor() const override;
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;
	virtual void AllocateDefaultPins() override;

    virtual void PostInitialize() override;
    virtual void PreDestroy() override;
 	virtual bool InvertHeaderTextColor() const { return true; }    
	virtual bool HasAdvancedView() const override { return false; }
    virtual bool CanConvertToComponent() const override { return false; }
    virtual bool CanHaveComponents() const override { return false; }
};