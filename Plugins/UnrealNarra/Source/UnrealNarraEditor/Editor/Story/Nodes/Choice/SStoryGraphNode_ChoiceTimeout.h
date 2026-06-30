#pragma once
#include "../SStoryGraphNode.h"

class SNStoryGraphNode_ChoiceTimeout : public SNStoryGraphNode
{
    // SGraphNode interface
    virtual TSharedRef<SWidget> CreateNodeContentArea() override;
    // End of SGraphNode interface
};

