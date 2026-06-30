#include "StoryGraphNode_Story.h"
#include "NarraEditorPCH.h"
#include "SStoryGraphNode_Story.h"
#include "Editor/Common/NarraStyle.h"
#include "Runtime/Story/Blocks/End/StoryBlock_End.h"

void UNStoryGraphNode_Story::PostInitialize()
{
	Super::PostInitialize();

	if (!GetStoryGraph()->bIsPastingNodes)
		ResetOutputPins();
}

void UNStoryGraphNode_Story::ReconstructNode()
{
	Super::ReconstructNode();

	if (!GetStoryGraph()->bIsPastingNodes)
		ResetOutputPins();
}

void UNStoryGraphNode_Story::CreateDefaultOutputPins()
{
	static int32 DetailIdx = 0;

	if (auto* Story = GetAssetFromBlock<UNStory>(Block))
	{
		// Create labeled end pins
		for (auto* B : Story->GetBlocks())
			if (auto* EndBlock = Cast<UNStoryBlock_End>(B))
				CreateCasePin(UNStoryGraphSchema::PC_Exec, TEXT("labeled_end") + FString::FromInt(++DetailIdx), EndBlock->GetEditorName());
	}
	else
	{
		CreateOutputPin(UNStoryGraphSchema::PC_Exec, Pins::OutDefault);
	}
}

FLinearColor UNStoryGraphNode_Story::GetNodeTitleColor() const
{
    static FColor C = FColor(246, 239, 159, 255);
    return C;
}

TSharedPtr<SGraphNode> UNStoryGraphNode_Story::CreateVisualWidget()
{
	return SNew(SNStoryGraphNode_Story, this);
}
