#pragma once
#include "Widgets/SCompoundWidget.h"
#include "Widgets/DeclarativeSyntaxSupport.h"
#include "Editor/Story/Nodes/StoryGraphNode.h"

class SNDetails : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SNDetails) {}
    SLATE_END_ARGS()

    void Construct(const FArguments& Args, class FNStoryEditor* InEditor);
    void SetNode(UNStoryGraphNode* InNode);
    void SetBlock(UNStoryBlock* InBlock);
    UNStoryGraphNode* GetNode() const { return Node; };

protected:
    TSharedPtr<class IDetailsView> DetailsView;

    UNStoryGraphNode* Node;
    UNStoryBlock* Block;
    void Update();
};