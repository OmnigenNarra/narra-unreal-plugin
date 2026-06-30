#include "StoryBlock_Event.h"
#include "NarraPCH.h"
#include "AssetData.h"
#include "Runtime/Narra.h"
#include "TimerManager.h"



UNStoryBlock_Event::UNStoryBlock_Event()
{
}

void UNStoryBlock_Event::Serialize(FArchive& Ar)
{
	Super::Serialize(Ar);

	Ar << EventID;
}

void UNStoryBlock_Event::Complete() const
{
	if (!EventID.IsEmpty())
	{
		auto Events = FNarra::GetInstance()->Events.Find(GetStory());
		Events->Find(EventID)->Broadcast();
	}
	Super::Complete();
}

void UNStoryBlock_Event::Activate() const
{
	Super::Activate();
}

#if WITH_EDITOR

FString UNStoryBlock_Event::GetComponentTranscript() const
{
	return "\"" + EventID + "\"";
}

void UNStoryBlock_Event::SetEventID(const FString& NewID)
{
	Modify();

	EventID = NewID;
	FNarra::GetInstance()->Events.FindOrAdd(GetStory()).Add(EventID, FNarraEvent());
}
#endif
