#pragma once
#include "Widgets/SCompoundWidget.h"

class UNStoryGraphNode;
class UNStoryBlock;

class SNStoryNodeComponent : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SNStoryNodeComponent) {}
    SLATE_END_ARGS()

    const FSlateBrush* GetComponentBackground();

    virtual void UpdatePreview();

    void Construct(const FArguments& InArgs, UNStoryGraphNode* InNode, UNStoryBlock* InBlock);

    // NarraSlate compatibility
    UNStoryGraphNode* GetStoryNode() const;
    UNStoryBlock* GetBlock() const;

protected:
    UNStoryBlock* Block;
    UNStoryGraphNode* OwnerNode;
    UNStoryGraphNode* NodeDefaultObject;
    // TArray<TSharedPtr<struct FNFieldBase>> Fields;
    // TArray<TSharedPtr<struct FNFieldBase>> BodyFields;
    // TSharedPtr<class SGridPanel> GridContent;
};