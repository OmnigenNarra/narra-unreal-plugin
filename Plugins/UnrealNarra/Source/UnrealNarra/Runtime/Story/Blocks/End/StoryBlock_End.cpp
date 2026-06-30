#include "StoryBlock_End.h"
#include "NarraPCH.h"
#include "Runtime/Narra.h"

void UNStoryBlock_End::Complete() const
{
    Super::Complete();
	FNarra::GetInstance()->EndStory(GetStory(), EditorName);
}
