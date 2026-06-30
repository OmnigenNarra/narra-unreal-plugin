#pragma once
#include "../StoryGraphNode.h"
#include "StoryGraphNode_DialogueLine.generated.h"

namespace NSID
{
    namespace Node
    {
        namespace DialogueLine
        {
            const FString TEXT = "Text";
            const FString ID = "Id";
            const FString TIME = "Time";
            const FString IS_EXPANDED = "IsExpanded";
        }
    }
}

UCLASS()
class UNStoryGraphNode_DialogueLine : public UNStoryGraphNode
{
	GENERATED_BODY()

public:
    virtual FString GetCategory() const override { return TEXT("Dialogue"); }
    virtual FString GetDesc() override { return TEXT("Represents a single dialogue line"); }
    virtual FLinearColor GetNodeTitleColor() const override;
    virtual bool InvertHeaderTextColor() const { return true; }
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;

    virtual void SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const override;
    virtual void LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const override;
};