#include "StoryGraphNode_Start.h"
#include "NarraEditorPCH.h"
#include "SStoryGraphNode_Start.h"
#include "Editor/Common/NarraStyle.h"

FLinearColor UNStoryGraphNode_Start::GetNodeTitleColor() const
{
    static FColor C = FColor(171, 180, 221, 255);
    return C;
}

TSharedPtr<SGraphNode> UNStoryGraphNode_Start::CreateVisualWidget()
{
	return SNew(SNStoryGraphNode_Start, this);
}

void UNStoryGraphNode_Start::AllocateDefaultPins()
{
	check(Pins.Num() == 0);
	CreateOutputPin(UNStoryGraphSchema::PC_Exec, Pins::OutDefault);
	check(Pins.Num() == 1);
}
