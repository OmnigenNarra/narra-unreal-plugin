#pragma once
#include "StoryGraphNode.h"

#include "CustomStoryGraphNode.generated.h"

// Derived classes should be named UNStoryGraphCustomNode_NAME
UCLASS()
class UNREALNARRAEDITOR_API UNCustomStoryGraphNode : public UNStoryGraphNode
{
	GENERATED_BODY()

public:
    virtual FString GetCategory() const override final { return TEXT("Custom"); }
    virtual FLinearColor GetNodeTitleColor() const override;

    virtual const FSlateBrush* GetIconBrush(int32 Size, const FLinearColor& Color = FLinearColor::Transparent) const override;
    virtual void SaveToJSON(UNStoryBlock* BlockToSave, class FJsonObject& JSONObj) const override;
    virtual void SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& MetaObj) const override;
};