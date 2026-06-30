#pragma once
#include "../StoryGraphNode.h"

#include "StoryGraphNode_Delay.generated.h"

namespace NSID
{
    namespace Node
    {
        namespace Delay
        {
            const FString TIME = "Time";
        }
    }
}

UCLASS()
class UNStoryGraphNode_Delay : public UNStoryGraphNode
{
	GENERATED_BODY()

public:
	virtual FString GetDesc() override { return TEXT("Delays the next node's execution"); }
    virtual FLinearColor GetNodeTitleColor() const override;
    virtual bool InvertHeaderTextColor() const { return true; }
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;

    virtual void SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const override;
    virtual void LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const override;
};