#pragma once
#include "CoreMinimal.h"
#include "UnrealNarra/Runtime/Story/Blocks/StoryBlock.h"
#include "UnrealNarra/Runtime/Story/Blocks/Choice/StoryBlock_Choice.h"
#include "InputCoreTypes.h"
#include "Engine/EngineBaseTypes.h"
#include "UnrealNarra/Runtime/Objective/NarraObjective.h"
#include "UnrealNarra/Runtime/Story/NarraStory.h"
#include "UnrealNarra/Runtime/NarraSaveGame.h"
#include "UnrealNarra/Runtime/Entity/NarraEntity.h"
#include "UnrealNarra/Runtime/Story/Blocks/Action/StoryBlock_Action.h"

#include "Narra.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnNarraBlockBreakpointHit, const UNStoryBlock*);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnDebuggerContainsBlock, const UNStoryBlock*, bool&);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnNarraFactChanged, UNFact*, Fact, const FString&, PreviousValue);
DECLARE_DYNAMIC_DELEGATE(FNarraAssignableEvent);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FNarraEvent);

USTRUCT()
struct FNStoryState
{
    GENERATED_BODY()

    UPROPERTY()
        TArray<const UNStoryBlock*> ActiveBlocks;

    UPROPERTY()
        TArray<const UNStoryBlock*> CompletedBlocks;
};

class UNEntity;
class UNFact;
class UNObjective;
class UNStoryBlock_Choice;
class USaveGame;

USTRUCT(Blueprintable)
struct UNREALNARRA_API FNarra
{
    GENERATED_BODY()

public:
	FNarra();

    static FNarra* GetInstance(bool bCreate = true);

	static void DestroyInstance();

    // Save and load
    FNarraSaveGame Save();

    void Load(const FNarraSaveGame& SaveObj);
	
	// Global config.
	void SetPlayerController(APlayerController* InPlayerController);

	void BindInput(TSubclassOf<UNActionBase> NarraAction, const FKey InKey, EInputEvent InInputEvent = IE_Pressed, const bool bInShift = false, const bool bInCtrl = false, const bool bInAlt = false, const bool bInCmd = false);
	
    // Prevents many actions being completed with one input.
    void BeginGlobalActionCooldown();

	///////////////////////// Story ////////////////////////////
	void StartStoryWithCallback(UNStory* Story, const FOnStoryCompletedAssignableEvent& Callback);

	void StartStory(UNStory* Story);

	void EndStory(UNStory* Story, const FString& EndLabel);
	//////////////////////////////////////////////////////////////

	void SetFactValue(UNFact* Fact, const FString& Value);

	void SetObjective(UNObjective* Objective, ENObjectiveState NewState);

    TArray<UNObjective*> GetActiveObjectives() { return ActiveObjectives; };

	const FString& GetFactValue(UNFact* Fact);

    const auto& GetActiveStoryData() const { return ActiveStoryData; }
	const auto& GetPlayerController() const { return PlayerController; }
    class AHUD* GetHUD() const;
    class INarraHUDInterface* GetHUDInterface() const;

	static FOnNarraBlockBreakpointHit OnBreakpointHit;
	static FOnDebuggerContainsBlock OnDebuggerContainsBlock;

    FOnNarraFactChanged OnFactChanged;
	TMap<UNStory*, TMap<FString, FNarraEvent>> Events;

	void BindEvent(UNStory* Story, const FString& EventID, const FNarraAssignableEvent& Callback);

    // Calling this might complete actions within blocks if their data matches.
    void PerformAction(TSubclassOf<UNActionBase> Action, const TArray<UObject*>& Assets, bool TriggeredByInput = false);

    void EmitNoInteractionModelErrorMsg(float TickDelta) const;
    void EmitNoControllerErrorMsg(float TickDelta = 3.0f) const;

    TArray<TSubclassOf<UNActionBase>> ActionsBeingPerformedViaInput;

private:
	void Initialize();
	void BindDefaultActionHandles();

	void LoadFacts();
	void LoadCustomEvents();
    void LoadEntities(FString LoadHash = "");

	bool TryMarkBlockAsActive(const class UNStoryBlock* Block);
	bool TryMarkBlockAsInactive(const class UNStoryBlock* Block);
	bool TryMarkBlockAsCompleted(const class UNStoryBlock* Block);

    void ActivateTagLinkedBlocks(const UNStoryBlock* Block);
    void DeactivateTagLinkedBlocks(const UNStoryBlock* Block);

#if WITH_EDITOR
    void BroadcastBreakpointHitEvent(const UNStoryBlock* Block);
#endif

	/////////////////////////////////////////////////////////////////////////
	// Static config
	/////////////////////////////////////////////////////////////////////////
	UPROPERTY()
	APlayerController* PlayerController;

	/////////////////////////////////////////////////////////////////////////
	// Current runtime
	/////////////////////////////////////////////////////////////////////////
	// Fact name -> Fact current value
	UPROPERTY()
	TMap<UNFact*, FString> Facts;

	UPROPERTY()
	TArray<UNObjective*> ActiveObjectives;

	UPROPERTY()
	TMap<UNStory*, FNStoryState> ActiveStoryData;

	/////////////////////////////////////////////////////////////////////////
	// Transients
	/////////////////////////////////////////////////////////////////////////
private:
	friend class FNarraEntityComponent;
	friend class UNStoryBlock;
    friend class UNStoryBlock_Condition;
	friend class UNStoryBlock_Choice;
    friend class UNStoryBlock_ChoiceTimeout;
	friend class UNStoryBlock_Objective;
	friend class UNStoryBlock_Action;
    friend class FNStoryEditor;

    float LastActionTime;

	static TUniquePtr<FNarra> Instance;
	static bool bInitialized;
};