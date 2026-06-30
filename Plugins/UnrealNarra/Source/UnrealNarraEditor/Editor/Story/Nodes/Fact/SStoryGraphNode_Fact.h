#pragma once
#include "../SStoryGraphNode.h"
#include "Runtime/Story/Blocks/Fact/StoryBlock_Fact.h"

class SNStoryGraphNode_Fact : public SNStoryGraphNode
{
	// SGraphNode interface
	virtual TSharedRef<SWidget> CreateNodeContentArea() override;
	// End of SGraphNode interface
};

