#pragma once
#include "KismetPins/SGraphPinExec.h"

/////////////////////////////////////////////////////////////
class SStoryGraphPinExec : public SGraphPinExec
{
public:
	void Construct(FArguments, UEdGraphPin*);

protected:
	const FSlateBrush* GetPinIcon() const override;
	FSlateColor GetPinColor() const override;
    virtual FReply OnPinMouseDown(const FGeometry& SenderGeometry, const FPointerEvent& MouseEvent);
};

class SStoryGraphPinAdd : public SStoryGraphPinExec
{
public:
    void Construct(FArguments, UEdGraphPin*);

protected:
    const FSlateBrush* GetPinIcon() const override;
};