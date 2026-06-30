#pragma once
#include "../SStoryGraphNode.h"

class SNStoryGraphNode_Delay : public SNStoryGraphNode
{
	// SGraphNode interface
	virtual TSharedRef<SWidget> CreateNodeContentArea() override;
	// End of SGraphNode interface
};

