#pragma once
#include "../StoryGraphNode.h"

#include "StoryGraphNode_ChoiceTimeout.generated.h"

namespace NSID
{
    namespace Node
    {
        namespace TimeoutOption
        {
            const FString TIMEOUT = "Timeout";
        }
    }
}

UCLASS()
class UNStoryGraphNode_ChoiceTimeout : public UNStoryGraphNode
{
	GENERATED_BODY()

public:
	virtual FString GetCategory() const override { return TEXT("Dialogue"); }
	virtual FString GetDesc() override { return TEXT("Invisible option activated after a set time"); }
    virtual FLinearColor GetNodeTitleColor() const override;
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;

    virtual bool InvertHeaderTextColor() const { return true; }
    virtual bool CanConvertToComponent() const override { return false; }
    virtual void SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const override;
    virtual void LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const override;
};