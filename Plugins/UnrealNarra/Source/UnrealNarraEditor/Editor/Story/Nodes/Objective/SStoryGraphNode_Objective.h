#pragma once
#include "../SStoryGraphNode.h"

class SNStoryGraphNode_Objective : public SNStoryGraphNode
{
	// SGraphNode interface
	virtual TSharedRef<SWidget> CreateNodeContentArea() override;
	// End of SGraphNode interface
};

