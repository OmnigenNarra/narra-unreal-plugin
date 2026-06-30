#pragma once
#include "../SStoryGraphNode.h"

class SNStoryGraphNode_DialogueLine : public SNStoryGraphNode
{
	// SGraphNode interface
	virtual TSharedRef<SWidget> CreateNodeContentArea() override;
    // End of SGraphNode interface
    void OnTextChanged();

    TSharedPtr<SBorder> NodeTextBox;
    TSharedPtr<SMultiLineEditableTextBox> NodeText;
};

