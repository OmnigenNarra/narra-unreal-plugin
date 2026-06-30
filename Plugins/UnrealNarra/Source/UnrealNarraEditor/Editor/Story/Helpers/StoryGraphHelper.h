#pragma once

#pragma once
#include "EdGraph/EdGraphNode.h"
#include "Runtime/Story/Helpers/StoryHelper.h"
#include "EdGraph/EdGraphNodeUtils.h"
#include "StoryGraphHelper.generated.h"

DECLARE_DELEGATE(FOnStoryGraphHelperChanged)

// Narra Serialization IDs
namespace NSID
{
    namespace Comment
    {
        const FString NAME = "Name";
        const FString POSX = "PosX";
        const FString POSY = "PosY";
        const FString SIZEX = "SizeX";
        const FString SIZEY = "SizeY";
    }

    namespace Group
    {
        const FString COLOR = "Color";
        const FString CONTAINED_NODES = "ContainedNodes";
    }
}

UCLASS()
class UNStoryGraphHelper : public UEdGraphNode
{
    GENERATED_BODY()

public:
    UNStoryGraphHelper(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

    //~ Begin UEdGraphNode Interface
    virtual void AllocateDefaultPins() override {}
    virtual FText GetTooltipText() const override;
    virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
    virtual void ResizeNode(const FVector2D& NewSize) override;
    virtual void OnRenameNode(const FString& NewName) override;
    //~ End UEdGraphNode Interface

    virtual void AddNode(UObject* Object) {};
    virtual void RemoveNode(UObject* Object) {};

    FVector2D GetPosition() const { return FVector2D(NodePosX, NodePosY); }
    void SetPosition(const FVector2D& InPosition);

    UNStoryHelper* GetHelper() const { return Helper; }
    void SetHelper(UNStoryHelper* InHelper);

    virtual void SaveToJSON(UNStoryHelper* HelperToSave, class FJsonObject& JSONObj);
    virtual void SaveToJSONMeta(UNStoryHelper* HelperToSave, class FJsonObject& MetaObj) const {};
    virtual void LoadHelperContentFromJSON(UNStoryHelper* HelperToLoad, TSharedPtr<FJsonObject> NodeJSON) const;
    virtual void LoadHelperMetadataFromJSON(UNStoryHelper* HelperToLoad, TSharedPtr<FJsonObject> MetaObj) const {};
    UClass* LoadGraphHelperClassFromJSON(TSharedPtr<FJsonObject> NodeJSON) const;

    FOnStoryGraphHelperChanged OnGraphHelperChanged;

protected:
    FNodeTextCache CachedTooltip;

    UPROPERTY()
        UNStoryHelper* Helper;
};
