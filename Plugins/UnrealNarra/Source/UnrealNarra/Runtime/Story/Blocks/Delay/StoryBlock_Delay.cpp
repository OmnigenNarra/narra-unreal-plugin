#include "StoryBlock_Delay.h"
#include "NarraPCH.h"
#include "AssetData.h"
#include "Runtime/Narra.h"
#include "TimerManager.h"

UNStoryBlock_Delay::UNStoryBlock_Delay()
	: PauseTime(2.0f)
    , RemainingTime(-1.0f)
{
}

#if WITH_EDITOR
FString UNStoryBlock_Delay::GetComponentTranscript() const
{
    FString TimeStr = FString::SanitizeFloat(PauseTime, 3);
    while (TimeStr.RemoveFromEnd("0"));
    return TimeStr + "s";
}

void UNStoryBlock_Delay::SetPauseTime(float NewPauseTime)
{
    PauseTime = NewPauseTime;
    return;
}
#endif

void UNStoryBlock_Delay::Tick(float DeltaTime)
{
    RemainingTime -= DeltaTime;

    if (RemainingTime <= 0)
    {
        RemainingTime = -1.0f;
        Complete();
    }
}

bool UNStoryBlock_Delay::IsTickable() const
{
    return !IsDefaultSubobject()
        && !UNStory::bHoldExec
        && IsActive()
        && (RemainingTime >= 0);
}

void UNStoryBlock_Delay::Serialize(FArchive& Ar)
{
    Super::Serialize(Ar);

    Ar << PauseTime;
}

void UNStoryBlock_Delay::Initialize() const
{
    Super::Initialize();
    RemainingTime = -1.0f;
}

void UNStoryBlock_Delay::Complete() const
{
	Super::Complete();
}

void UNStoryBlock_Delay::Activate() const
{
    RemainingTime = PauseTime;

	Super::Activate();
}

void UNStoryBlock_Delay::SaveLoadInnerState(FArchive& Ar) const
{
    Super::SaveLoadInnerState(Ar);
    Ar << RemainingTime;
}
