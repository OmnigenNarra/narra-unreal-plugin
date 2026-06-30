#include "StoryGraphNode_Reroute.h"
#include "NarraEditorPCH.h"
#include "SStoryGraphNode_Reroute.h"

TSharedPtr<SGraphNode> UNStoryGraphNode_Reroute::CreateVisualWidget()
{
	return SNew(SNStoryGraphNode_Reroute, this);
}

const FSlateBrush* UNStoryGraphNode_Reroute::GetIconBrush(int32, const FLinearColor&) const
{
    return FNarraStyle::Get()->GetBrush("Pin.Reroute");
}
