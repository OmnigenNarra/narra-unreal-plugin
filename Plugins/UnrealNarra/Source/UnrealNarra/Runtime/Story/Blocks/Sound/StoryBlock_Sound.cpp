#include "StoryBlock_Sound.h"
#include "NarraPCH.h"
#include "AssetData.h"
#include "Runtime/Narra.h"
#include "TimerManager.h"
#include "Components/AudioComponent.h"
#include "Runtime/ProtagonistComponent.h"

UNStoryBlock_Sound::UNStoryBlock_Sound()
    : bIs3D(true)
    , RemainingTime(-1.0f)
{
    RegisterAssetType(USoundCue::StaticClass());
    RegisterAssetType(UNEntity::StaticClass());
}

void UNStoryBlock_Sound::Serialize(FArchive& Ar)
{
    Super::Serialize(Ar);

    Ar << bIs3D;
}

void UNStoryBlock_Sound::Initialize() const
{
    Super::Initialize();
    RemainingTime = -1.0f;
    ActiveAudio = nullptr;
}

void UNStoryBlock_Sound::Complete() const
{
	Super::Complete();
}

void UNStoryBlock_Sound::Activate() const
{
    if (!FNarra::GetInstance()->GetPlayerController())
        return FNarra::GetInstance()->EmitNoControllerErrorMsg();

    auto* World = FNarra::GetInstance()->GetPlayerController()->GetWorld();

    if (bIs3D)
    {
        PlaySound3D(World);
    }
    else
    {
        PlaySound2D(World);
    }

	Super::Activate();
}

void UNStoryBlock_Sound::Deactivate() const
{
    Super::Deactivate();

    // Start sound fade out.
    RemainingTime = FLT_EPSILON;
}

void UNStoryBlock_Sound::Terminate() const
{
    if (!ActiveAudio)
        return;

    ActiveAudio->OnAudioFinished.RemoveDynamic(const_cast<UNStoryBlock_Sound*>(this), &UNStoryBlock_Sound::OnPlaybackFinished);
    ActiveAudio->SetActive(false, true);
}

void UNStoryBlock_Sound::SaveLoadInnerState(FArchive& Ar) const
{
    Super::SaveLoadInnerState(Ar);
    Ar << RemainingTime;
}

#if WITH_EDITOR
FString UNStoryBlock_Sound::GetComponentTranscript() const
{
    USoundCue* Sound = GetAssetFromBlock<USoundCue>(this);
    if (!Sound)
        return "(unset)";

    UNEntity* Emitter = GetAssetFromBlock<UNEntity>(this);
    if (bIs3D && Emitter)
        return Sound->GetName() + " @" + Emitter->GetName();
    else
        return Sound->GetName();
}

void UNStoryBlock_Sound::Set3D(bool In3D)
{
    Modify();
    bIs3D = In3D;
}
#endif // WITH_EDITOR

void UNStoryBlock_Sound::OnPlaybackFinished()
{
    Complete();
}

void UNStoryBlock_Sound::Tick(float DeltaTime)
{
    RemainingTime -= DeltaTime;

    // Fade out for Deactivate
    if (ActiveAudio && RemainingTime <= 0)
        ActiveAudio->VolumeMultiplier -= DeltaTime;
}

bool UNStoryBlock_Sound::IsTickable() const
{
    return !IsDefaultSubobject()
        && !UNStory::bHoldExec
        && IsActive()
        && ((RemainingTime > 0) || (ActiveAudio && ActiveAudio->VolumeMultiplier > 0.0f));
}

void UNStoryBlock_Sound::PlaySound2D(UWorld* World) const
{
    auto* Sound = GetAssetFromBlock<USoundCue>(this);
    if (!Sound)
    {
        UE_LOG(LogNarra, Warning, TEXT("Missing sound in story %s block %s"), *GetStory()->GetName(), *GetEditorName());
        Super::Activate();
        return Complete();
    }

    // Start over unless load game occurred.
    if (RemainingTime == -1.0f)
        RemainingTime = Sound->GetDuration();

    ActiveAudio = UGameplayStatics::SpawnSound2D(World, Sound, 1.0f, 1.0f, Sound->GetDuration() - RemainingTime);
    ActiveAudio->OnAudioFinished.AddDynamic(const_cast<UNStoryBlock_Sound*>(this), &UNStoryBlock_Sound::OnPlaybackFinished);
}

void UNStoryBlock_Sound::PlaySound3D(UWorld* World) const
{
    bool bSuccess = true;

    auto* EmitterID = GetAssetFromBlock<UNEntity>(this);
    if (!EmitterID)
    {
        UE_LOG(LogNarra, Error, TEXT("Missing sound emitter entity in story %s block %s"), *GetStory()->GetName(), *GetEditorName());
        bSuccess = false;
    }

    TArray<AActor*> PotentialEmitters = FindActorsByEntity(EmitterID);

    static auto GetAudioSubComponent = [](AActor* Actor) -> UAudioComponent*
    {
        TArray<USceneComponent*> RootComponentChildren;
        Actor->GetRootComponent()->GetChildrenComponents(false, RootComponentChildren);
        for (auto* RootChildComponent : RootComponentChildren)
            if (auto* AudioComponent = Cast<UAudioComponent>(RootChildComponent))
                return AudioComponent;

        return nullptr;
    };

    // Filter out candidates without audio subcomponents.
    for (int32 i = 0; i < PotentialEmitters.Num(); ++i)
        if (!GetAudioSubComponent(PotentialEmitters[i]))
            PotentialEmitters.RemoveAt(i--);

    if (!PotentialEmitters.Num())
    {
        UE_LOG(LogNarra, Error, TEXT("Sound Emitter not present on level! Story %s block %s"), *GetStory()->GetName(), *GetEditorName());
        bSuccess = false;
    }

    UE_LOG(LogNarra, Verbose, TEXT("Found %d potential emitters for Story %s block %s"), PotentialEmitters.Num(), *GetStory()->GetName(), *GetEditorName());

    if (!bSuccess)
    {
        Super::Activate();
        return Complete();
    }

    static auto SortByDistanceToProtagonist = [](const AActor& LHS, const AActor& RHS)
    {
        for (TObjectIterator<UNarraProtagonistComponent> P; P; ++P)
            if (auto * Owner = P->GetOwner())
                return LHS.GetDistanceTo(Owner) < RHS.GetDistanceTo(Owner);

        return true;
    };

    PotentialEmitters.Sort(SortByDistanceToProtagonist);
    auto* TargetEmitter = PotentialEmitters[0];

    // TODO: Allow component selection.
    ActiveAudio = GetAudioSubComponent(TargetEmitter);

    if (!ActiveAudio)
    {
        UE_LOG(LogNarra, Error, TEXT("Chosen Emitter (%s)'s root component does not have an AudioComponent! Story %s block %s"), *GetStory()->GetName(), *GetEditorName());
        Super::Activate();
        return Complete();
    }

    // Start over unless load game occurred.
    if (RemainingTime == -1.0f)
        RemainingTime = ActiveAudio->Sound->GetDuration();

    ActiveAudio->OnAudioFinished.AddDynamic(const_cast<UNStoryBlock_Sound*>(this), &UNStoryBlock_Sound::OnPlaybackFinished);
    ActiveAudio->Play(ActiveAudio->Sound->GetDuration() - RemainingTime);
}