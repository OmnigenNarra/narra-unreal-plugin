#include "StoryBlock_DialogueLine.h"
#include "NarraPCH.h"
#include "Runtime/Narra.h"
#include "Runtime/UI/NarraHUD.h"
#include "Runtime/Engine/Classes/Kismet/GameplayStatics.h"
#include "Runtime/Engine/Classes/Sound/SoundBase.h"
#include "Runtime/Narra.h"
#include "TimerManager.h"
#include "Runtime/Engine/Classes/Sound/SoundCue.h"
#include "Runtime/Entity/NarraEntity.h"
#include "Engine/World.h"
#include "GameFramework/HUD.h"
#include "Misc/ConfigCacheIni.h"

UNStoryBlock_DialogueLine::UNStoryBlock_DialogueLine()
    : bIsExpanded(false)
    , RemainingTime(-1.0f)
{
	check(GConfig);
	if (!GConfig->GetFloat(TEXT("/Script/UnrealNarraEditor.NarraSettings"), TEXT("DialogueLineDisplayTime"), Time, GGameIni))
	{
		//should be same as in NarraSettings, hovewer we handle this during editor module init
		Time = 5.0f;
	}
    RegisterAssetType(UNEntity::StaticClass());
}

void UNStoryBlock_DialogueLine::Serialize(FArchive& Ar)
{
    Super::Serialize(Ar);

    Ar << TextID;
    Ar << Text;
    Ar << Time;
    Ar << bIsExpanded;
}

#if WITH_EDITOR
FString UNStoryBlock_DialogueLine::GetComponentTranscript() const
{
    UNEntity* Character = GetAssetFromBlock<UNEntity>(this);
    return "{" + (Character ? Character->GetName() : "unset") + "}: " + Text.ToString();
}

void UNStoryBlock_DialogueLine::SetText(const FText& InText)
{
	Modify();
	Text = InText;

    if (TextID.IsEmpty())
        AutogenerateTextID();
}

void UNStoryBlock_DialogueLine::SetTextID(const FString& InTextID)
{
    Modify();
    TextID = InTextID;

    if (TextID.IsEmpty())
        AutogenerateTextID();
}

void UNStoryBlock_DialogueLine::SetTime(float InTime)
{
	Modify();
	Time = InTime;
}

void UNStoryBlock_DialogueLine::SetExpanded(bool InExpanded)
{
    Modify();
    bIsExpanded = InExpanded;
}

void UNStoryBlock_DialogueLine::AutogenerateTextID()
{
    Modify();

    FString Base = TCHAR_TO_ANSI(*Text.ToString().Left(16));
    Base.ReplaceCharInline(L'\n', L'_');
    Base.ReplaceCharInline(L'\r', L'_');
    Base.ReplaceCharInline(L' ', L'_');
    TextID = Base;
}
#endif // WITH_EDITOR

void UNStoryBlock_DialogueLine::Initialize() const
{
    Super::Initialize();
    RemainingTime = -1.0f;
}

void UNStoryBlock_DialogueLine::Complete() const
{
	Super::Complete();
}

void UNStoryBlock_DialogueLine::Activate() const
{
    // Start over unless load game occurred.
    if (RemainingTime == -1.0f)
        RemainingTime = Time;

    CALL_NARRA_HUD(AddDialogueLine, TextID, Text, GetAssetFromBlock<UNEntity>(this));
    Super::Activate();
}

void UNStoryBlock_DialogueLine::Deactivate() const
{
    Super::Deactivate();

    // Make sure the next tick is the last.
    RemainingTime = FLT_EPSILON;
}

void UNStoryBlock_DialogueLine::SaveLoadInnerState(FArchive& Ar) const
{
    Super::SaveLoadInnerState(Ar);
    Ar << RemainingTime;
}

void UNStoryBlock_DialogueLine::Tick(float DeltaTime)
{
    RemainingTime -= DeltaTime;

    if (RemainingTime <= 0)
    {
        RemainingTime = -1.0f;

        CALL_NARRA_HUD(RemoveDialogueLine, TextID);

        // Second pin activation.
        Complete();
    }
}

bool UNStoryBlock_DialogueLine::IsTickable() const
{
    return !IsDefaultSubobject()
        && !UNStory::bHoldExec
        && IsActive()
        && (RemainingTime >= 0);
}
