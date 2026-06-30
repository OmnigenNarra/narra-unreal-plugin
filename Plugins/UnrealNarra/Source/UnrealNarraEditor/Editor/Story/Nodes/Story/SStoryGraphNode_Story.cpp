#include "SStoryGraphNode_Story.h"
#include "NarraEditorPCH.h"
#include "Runtime/Story/Blocks/Story/StoryBlock_Story.h"
#include "AssetRegistryModule.h"

TSharedRef<SWidget> SNStoryGraphNode_Story::CreateNodeContentArea()
{
    NFIELD_Asset("Story", UNStory::StaticClass(), 0, 
        FNFieldAsset::Filter::CreateLambda([this](UObject* Asset) { return !GetBlock()->GetStory()->IsSubOf(Cast<UNStory>(Asset)); }));

    return MakeContentArea();
}
