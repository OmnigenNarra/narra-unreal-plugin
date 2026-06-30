#pragma once
#include "../StoryGraphNode.h"

#include "StoryGraphNode_Action.generated.h"

namespace NSID
{
    namespace Node
    {
        namespace Action
        {
            const FString TYPE = "Type";
        }
    }
}

UCLASS()
class UNStoryGraphNode_Action : public UNStoryGraphNode
{
	GENERATED_BODY()

public:
    virtual FString GetDesc() override { return TEXT("Awaits a particular player activity"); }
    virtual FLinearColor GetNodeTitleColor() const override;
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;
    virtual bool InvertHeaderTextColor() const { return true; }

	virtual void ReconstructNode() override;
    virtual void SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const override;
    virtual void LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const override;
};