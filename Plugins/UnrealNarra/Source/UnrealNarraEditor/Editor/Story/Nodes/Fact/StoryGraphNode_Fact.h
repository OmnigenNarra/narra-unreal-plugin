#pragma once
#include "../StoryGraphNode.h"
#include "Runtime/Story/Blocks/Fact/StoryBlock_Fact.h"
#include "StoryGraphNode_Fact.generated.h"

namespace NSID
{
    namespace Node
    {
        namespace Fact
        {
            const FString MODE = "Mode";
            const FString VALUE = "Value";
        }
    }
}

UCLASS()
class UNStoryGraphNode_Fact : public UNStoryGraphNode
{
	GENERATED_BODY()

public:
	virtual FString GetDesc() override { return TEXT("Changes world state"); }
    virtual FLinearColor GetNodeTitleColor() const override;
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;
    virtual bool InvertHeaderTextColor() const { return true; }

    virtual void SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const override;
    virtual void LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const override;
};