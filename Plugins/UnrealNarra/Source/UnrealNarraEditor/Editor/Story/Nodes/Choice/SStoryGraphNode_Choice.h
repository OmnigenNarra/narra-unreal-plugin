#pragma once
#include "../SStoryGraphNode.h"

class SNStoryGraphNode_Choice : public SNStoryGraphNode
{
    // SGraphNode interface
    virtual TSharedRef<SWidget> CreateNodeContentArea() override;
    // End of SGraphNode interface
};

