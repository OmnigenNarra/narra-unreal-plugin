#pragma once
#include "../StoryGraphNode.h"

#include "StoryGraphNode_Event.generated.h"

namespace NSID
{
    namespace Node
    {
        namespace Event
        {
            const FString ID = "Id";
        }
    }
}

UCLASS()
class UNStoryGraphNode_Event : public UNStoryGraphNode
{
	GENERATED_BODY()

public:
	virtual FString GetDesc() override { return TEXT("Dispatches a custom message. See FNarra::BindEvent"); }
    virtual FLinearColor GetNodeTitleColor() const override;
    virtual bool InvertHeaderTextColor() const { return true; }
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;

    virtual void SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const override;
    virtual void LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const override;
};