#include "StoryHelper_Sequence.h"
#include "NarraPCH.h"
#include "Runtime/Story/Blocks/StoryBlock.h"
#include "LevelSequence/Public/LevelSequence.h"

void UNStoryHelper_Sequence::Serialize(FArchive& Ar)
{
    Super::Serialize(Ar);

    Ar << Blocks;
    Ar << Sequence;
}

void UNStoryHelper_Sequence::AddBlock(UNStoryBlock* Block)
{
    Modify();
    Blocks.Add(Block);
}

void UNStoryHelper_Sequence::RemoveBlock(UNStoryBlock* Block)
{
    Modify();
    Blocks.Remove(Block);
}

void UNStoryHelper_Sequence::ClearBlocks()
{
    Modify();
    Blocks.Empty();
}

void UNStoryHelper_Sequence::SetSequence(ULevelSequence* InSequence)
{
    Modify();
    Sequence = InSequence;
}
