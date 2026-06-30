#pragma once
#include "../StoryGraphNode.h"

#include "StoryGraphNode_Choice.generated.h"

namespace NSID
{
    namespace Node
    {
        namespace Option
        {
            const FString LABEL = "Label";
            const FString ORDER = "Order";
        }
    }
}

UCLASS()
class UNStoryGraphNode_Choice : public UNStoryGraphNode
{
	GENERATED_BODY()

public:
	virtual FString GetCategory() const override { return TEXT("Dialogue"); }
	virtual FString GetDesc() override { return TEXT("Represents one of the options to choose from"); }
    virtual FLinearColor GetNodeTitleColor() const override;
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;

    virtual bool InvertHeaderTextColor() const { return true; }
    virtual bool CanConvertToComponent() const override { return false; }
    virtual void SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const override;
    virtual void LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const override;
};