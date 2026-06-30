#include "StoryHelper_StickyNote.h"
#include "NarraPCH.h"
#include "AssetData.h"

UNStoryHelper_StickyNote::UNStoryHelper_StickyNote()
{
    Size = { 240, 250 };
}

void UNStoryHelper_StickyNote::Serialize(FArchive& Ar)
{
    Super::Serialize(Ar);

    Ar << Text;
}

void UNStoryHelper_StickyNote::SetText(const FText& InText)
{
    Modify();
    Text = InText;
}
