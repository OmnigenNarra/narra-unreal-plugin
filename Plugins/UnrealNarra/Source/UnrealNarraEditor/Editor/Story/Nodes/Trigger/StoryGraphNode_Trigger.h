#pragma once
#include "../StoryGraphNode.h"

#include "StoryGraphNode_Trigger.generated.h"

namespace NSID
{
    namespace Node
    {
        namespace Trigger
        {
            const FString MODE = "Mode";
            const FString VALUE = "Value";
        }
    }
}

UCLASS()
class UNStoryGraphNode_Trigger : public UNStoryGraphNode
{
	GENERATED_BODY()

public:
	virtual FString GetDesc() override { return TEXT("Awaits a particular world state change"); }
    virtual FLinearColor GetNodeTitleColor() const override;
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;
    virtual bool InvertHeaderTextColor() const { return true; }

	virtual void ReconstructNode() override;
    virtual void SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const override;
    virtual void LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const override;
};