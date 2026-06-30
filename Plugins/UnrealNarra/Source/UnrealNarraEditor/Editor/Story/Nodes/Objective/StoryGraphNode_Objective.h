#pragma once
#include "../StoryGraphNode.h"

#include "StoryGraphNode_Objective.generated.h"

namespace NSID
{
    namespace Node
    {
        namespace Objective
        {
            const FString STATE = "State";
        }
    }
}

UCLASS()
class UNStoryGraphNode_Objective : public UNStoryGraphNode
{
	GENERATED_BODY()

public:
	virtual FString GetDesc() override { return TEXT("Visualizes a goal for the player"); }
    virtual FLinearColor GetNodeTitleColor() const override;
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;
    virtual bool InvertHeaderTextColor() const { return true; }

    virtual void SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const override;
    virtual void LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const override;
};