#include "StoryHelper.h"
#include "NarraPCH.h"
#include "Runtime/Story/NarraStory.h"

UNStoryHelper::UNStoryHelper()
    : Size(200, 300)
{
}

void UNStoryHelper::Serialize(FArchive& Ar)
{
    Version = Narra::CurrentVersion;
    Ar << Version;

    Ar << Label;
    Ar << Position;
    Ar << Size;
}

void UNStoryHelper::SetLabel(const FString& InLabel)
{
    Modify();
    Label = InLabel;
}

void UNStoryHelper::SetPosition(const FIntPoint& InPosition)
{
    Modify();
    Position = InPosition;
}

void UNStoryHelper::SetSize(const FIntPoint& InSize)
{
    Modify();
    Size = InSize;
}

UNStory* UNStoryHelper::GetStory() const
{
    return CastChecked<UNStory>(GetOuter());
}

bool UNStoryHelper::Modify(bool bAlwaysMarkDirty)
{
    if (auto* Story = GetStory())
        Story->Modify(bAlwaysMarkDirty);

    return Super::Modify();
}
