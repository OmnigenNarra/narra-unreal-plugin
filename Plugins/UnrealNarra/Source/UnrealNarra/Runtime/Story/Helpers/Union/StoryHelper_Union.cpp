#include "StoryHelper_Union.h"
#include "NarraPCH.h"
#include "Runtime/Story/Blocks/StoryBlock.h"

UNStoryHelper_Union::UNStoryHelper_Union()
    : Color(FLinearColor::MakeRandomColor())
{
}

void UNStoryHelper_Union::Serialize(FArchive& Ar)
{
    Super::Serialize(Ar);

    Ar << Blocks;
    Ar << Color;
}

void UNStoryHelper_Union::SetColor(const FLinearColor& InColor)
{
    Modify();
    Color = InColor;
}

void UNStoryHelper_Union::AddBlock(UNStoryBlock* Block)
{
    Modify();
    Blocks.Add(Block);
}

void UNStoryHelper_Union::RemoveBlock(UNStoryBlock* Block)
{
    Modify();
    Blocks.Remove(Block);
}

void UNStoryHelper_Union::Clear()
{
    Modify();
    Blocks.Empty();
}
