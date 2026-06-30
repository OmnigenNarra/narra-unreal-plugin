#include "NarraEntity.h"
#include "NarraPCH.h"
#include "Runtime/Story/Blocks/Action/NarraActions.h"
#include "Runtime/Narra.h"

bool UNEntity::IsActiveInStory(TSubclassOf<UNActionBase> Action)
{
    for (auto&& StoryIt : FNarra::GetInstance()->GetActiveStoryData())
        for (auto* Block : StoryIt.Value.ActiveBlocks)
            if (auto* ActionBlock = Cast<UNStoryBlock_Action>(Block))
                if (GetAssetFromBlock<UNEntity>(ActionBlock) == this)
                    return true;

    return false;
}
