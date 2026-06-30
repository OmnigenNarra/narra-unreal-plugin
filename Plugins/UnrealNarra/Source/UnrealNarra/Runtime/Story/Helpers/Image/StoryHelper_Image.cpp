#include "StoryHelper_Image.h"
#include "NarraPCH.h"
#include "AssetData.h"

UNStoryHelper_Image::UNStoryHelper_Image()
{
    Size = { 300, 360 };
}

void UNStoryHelper_Image::Serialize(FArchive& Ar)
{
    Super::Serialize(Ar);

    Ar << URL;
    Ar << Description;
}

void UNStoryHelper_Image::SetURL(const FString& InURL)
{
    Modify();
    URL = InURL;
}

void UNStoryHelper_Image::SetDescription(const FString& InDescription)
{
    Modify();
    Description = InDescription;
}
