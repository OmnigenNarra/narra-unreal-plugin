#pragma once
#include "../SStoryGraphNode.h"

class SNStoryGraphNode_Condition : public SNStoryGraphNode
{
	// SGraphNode interface
	virtual TSharedRef<SWidget> CreateNodeContentArea() override;
	virtual void AddPin(const TSharedRef<SGraphPin>& PinToAdd) override;
    void AddContentPin(TSharedRef<SGraphPin> PinToAdd);
    virtual FMargin GetContentPadding() const override;
    // End of SGraphNode interface

	TSharedRef<SWidget> CreateNodeContentArea_Branch();
	TSharedRef<SWidget> CreateNodeContentArea_Switch();
	TSharedRef<SWidget> CreateNodeContentArea_Random();
    TSharedRef<SWidget> CreateNodeContentArea_Iterate();
	TSharedRef<SWidget> CreateNodeContentArea_DoN();

	TSharedRef<SWidget> CreateBranchCase(int32 Idx);

    template<typename T>
    T* GetAdditionalData() const
    {
        return Cast<T>(Cast<UNStoryGraphNode_Condition>(GetStoryNode())->AdditionalData);
    }
};

