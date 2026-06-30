#pragma once
#include "../SStoryGraphNode.h"
#include "Runtime/Story/Blocks/Action/StoryBlock_Action.h"

class SNStoryGraphNode_Action : public SNStoryGraphNode
{
	// SGraphNode interface
	virtual TSharedRef<SWidget> CreateNodeContentArea() override;
	// End of SGraphNode interface

	void CreateActionSpecificContent();
    void TryReinsertAsset(UObject* Asset);
};

