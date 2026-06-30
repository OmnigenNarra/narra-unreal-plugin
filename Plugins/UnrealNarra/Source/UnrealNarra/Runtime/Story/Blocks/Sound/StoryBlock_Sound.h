#pragma once
#include "../StoryBlock.h"
#include "Engine/Public/Tickable.h"
#include "Engine/Classes/Sound/SoundCue.h"
#include "StoryBlock_Sound.generated.h"

UCLASS(BlueprintType)
class UNREALNARRA_API UNStoryBlock_Sound : public UNStoryBlock, public FTickableGameObject
{
	GENERATED_BODY()

public:
	UNStoryBlock_Sound();

	// Begin UObject Interface.
	FString GetDesc() override { return TEXT("End node desc"); };
    virtual void Serialize(FArchive& Ar) override;
    // End UObject Interface

    virtual void Initialize() const override;
    virtual bool IsBlocking() const override { return true; };
    virtual void Complete() const override;
    virtual void Activate() const override;
    virtual void Deactivate() const override;
    virtual void Terminate() const override;

    virtual void SaveLoadInnerState(FArchive& Ar) const override;

    bool Is3D() const { return bIs3D; }

#if WITH_EDITOR
    virtual FString GetComponentTranscript() const override;
    void Set3D(bool In3D);
#endif // WITH_EDITOR

    UFUNCTION()
    void OnPlaybackFinished();

protected:
    //~ Begin FTickableObject Interface
    virtual void Tick(float DeltaTime) override;
    virtual bool IsTickable() const override;
    virtual TStatId GetStatId() const override { return TStatId(); }
    //~ End FTickableObject Interface

    void PlaySound2D(UWorld* World) const;
    void PlaySound3D(UWorld* World) const;

    UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "3D")
    bool bIs3D;

    // Runtime var
    mutable float RemainingTime;
    mutable class UAudioComponent* ActiveAudio;
};
