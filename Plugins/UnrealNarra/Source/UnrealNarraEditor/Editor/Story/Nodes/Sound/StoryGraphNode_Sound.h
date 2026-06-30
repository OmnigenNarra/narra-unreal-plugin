#pragma once
#include "../StoryGraphNode.h"

#include "StoryGraphNode_Sound.generated.h"

namespace NSID
{
    namespace Node
    {
        namespace Sound
        {
            const FString IS_3D = "3D";
        }
    }
}

UCLASS()
class UNStoryGraphNode_Sound : public UNStoryGraphNode
{
	GENERATED_BODY()

public:
	virtual FString GetDesc() override { return TEXT("Plays a sound"); }
    virtual FLinearColor GetNodeTitleColor() const override;
    virtual bool InvertHeaderTextColor() const { return true; }
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;

    virtual void SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const override;
    virtual void LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const override;
};