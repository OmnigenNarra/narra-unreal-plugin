#include "Narra.h"
#include "NarraPCH.h"
#include "UObject/UObjectIterator.h"

#include "Runtime/Story/NarraStory.h"
#include "Runtime/Fact/NarraFact.h"
#include "Runtime/Entity/NarraEntity.h"
#include "Runtime/Objective/NarraObjective.h"
#include "ProtagonistComponent.h"

#include "Runtime/Entity/EntityComponent.h"
#include "Runtime/Entity/NarraEntityType.h"

#include "Runtime/Story/Blocks/Start/StoryBlock_Start.h"
#include "Runtime/Story/Blocks/Action/StoryBlock_Action.h"
#include "Runtime/Story/Blocks/Choice/StoryBlock_Choice.h"
#include "Runtime/Story/Blocks/Event/StoryBlock_Event.h"
#include "AssetRegistryModule.h"

#include "GameFramework/InputSettings.h"
#include "GameFramework/PlayerController.h"

#include "Runtime/Engine/Classes/Sound/SoundBase.h"
#include "TimerManager.h"
#include "Runtime/Projects/Public/Interfaces/IPluginManager.h"
#include "Runtime/UI/NarraHUD.h"
#include "NarraSaveGame.h"
#include "GameFramework/HUD.h"

#include "Core/Public/Serialization/BufferArchive.h"
#include "Core/Public/Serialization/MemoryReader.h"
#include "NarraBuildConfig.h"


TUniquePtr<FNarra> FNarra::Instance;
bool FNarra::bInitialized = false;

FOnNarraBlockBreakpointHit FNarra::OnBreakpointHit;
FOnDebuggerContainsBlock FNarra::OnDebuggerContainsBlock;

FNarra::FNarra()
    : PlayerController(nullptr)
    , LastActionTime(0.0f)
{
}

FNarra* FNarra::GetInstance(bool bCreate)
{
	if (!bInitialized && bCreate)
	{
        Instance = MakeUnique<FNarra>();
		Instance->Initialize();
		bInitialized = true;
	}

	return Instance.IsValid() ? Instance.Get() : nullptr;
}

void FNarra::DestroyInstance()
{
    Instance.Reset();
	bInitialized = false;
}

FNarraSaveGame FNarra::Save()
{
    FNarraSaveGame SaveObj;

    // Stories
    for (auto&& StoryIt : ActiveStoryData)
    {
        auto& StoryData = SaveObj.ActiveStoryData.Add(StoryIt.Key);

        for (auto* ActiveBlock : StoryIt.Value.ActiveBlocks)
        {
            FBufferArchive Data;
            ActiveBlock->SaveLoadInnerState(Data);
            StoryData.ActiveBlocks.Add(FNBlockSaveData(ActiveBlock, Data));
        }

        for (auto* CompletedBlock : StoryIt.Value.CompletedBlocks)
        {
            FBufferArchive Data;
            CompletedBlock->SaveLoadInnerState(Data);
            StoryData.CompletedBlocks.Add(FNBlockSaveData(CompletedBlock, Data));
        }
    }

    // Facts
    for (auto&& Fact : Facts)
        SaveObj.FactValues.Add(Fact.Key, Fact.Value);

    // Objectives
    for (auto* ActiveObjective : ActiveObjectives)
        SaveObj.ActiveObjectives.Add(ActiveObjective);

    // Entities
    for (TObjectIterator<UNEntity> EntityIt; EntityIt; ++EntityIt)
        SaveObj.EntityInfos.FindOrAdd(*EntityIt) = EntityIt->Info;

    return SaveObj;
}

void FNarra::Load(const FNarraSaveGame& SaveObj)
{
    ////////////////////////////////////////////////////////////////////////////
    // Reset all
    while (auto StoryIt = ActiveStoryData.CreateIterator())
    {
        for (auto* ActiveBlock : StoryIt->Value.ActiveBlocks)
            ActiveBlock->Terminate();

        EndStory(StoryIt->Key, "");
    }

    ActiveStoryData.Empty();
    Facts.Empty();
    ActiveObjectives.Empty();

    /////////////////////////////////////////////////////////////////////////////
    // Stories
    for (auto&& StoryIt : SaveObj.ActiveStoryData)
    {
        // Asset
        auto* Story = StoryIt.Key.LoadSynchronous();

        // May fail for composite story.
        if (!Story)
            continue;

        Story->PrepareLaunch();
        ActiveStoryData.Add(Story);

        for (auto&& CBlockData : StoryIt.Value.CompletedBlocks)
        {
            // Re-mark as completed
            auto* CompletedBlock = CBlockData.Block.LoadSynchronous();
            ActiveStoryData[Story].CompletedBlocks.AddUnique(CompletedBlock);

            // Load inner state
            FMemoryReader FromBinary = FMemoryReader(CBlockData.InnerState, true);
            FromBinary.Seek(0);
            CompletedBlock->SaveLoadInnerState(FromBinary);
        }

        for (auto&& ABlockData : StoryIt.Value.ActiveBlocks)
        {
            auto* ActiveBlock = ABlockData.Block.LoadSynchronous();

            // Load inner state
            FMemoryReader FromBinary = FMemoryReader(ABlockData.InnerState, true);
            FromBinary.Seek(0);
            ActiveBlock->SaveLoadInnerState(FromBinary);

            // Re-activate.
            if (TryMarkBlockAsActive(ActiveBlock))
            {
                if (ActiveBlock->CurrentActiveComponentIdx == -1)
                    ActiveBlock->Activate();
                else
                    ActiveBlock->ActivateComponents();
            }
        }
    }

    // Facts
    for (auto&& Fact : SaveObj.FactValues)
        Facts.Add(Fact.Key.LoadSynchronous(), Fact.Value);

    // Objectives
    for (auto&& ActiveObjective : SaveObj.ActiveObjectives)
    {
        auto* Objective = ActiveObjective.LoadSynchronous();
        ActiveObjectives.Add(Objective);
        Objective->State = ENObjectiveState::Active;

        CALL_NARRA_HUD(UpdateObjective, Objective, ENObjectiveState::Inactive, Objective->State);
        // TODO: Failed objectives
    }

    // Entities
    for (auto&& EntityData : SaveObj.EntityInfos)
        EntityData.Key.LoadSynchronous()->Info = EntityData.Value;
}

void FNarra::Initialize()
{
	LoadFacts();
	LoadCustomEvents();
    LoadEntities(NARRA_TRACKING);
}

void FNarra::BindDefaultActionHandles()
{
	if (!GetPlayerController())
		return;
	
	TArray<UClass*> Interactions; 
	GetDerivedClasses(UNActionBase::StaticClass(), Interactions);

	for (auto& i : Interactions)
	{
		FInputActionBinding NewBinding(i->GetFName(), IE_Pressed);
		FInputActionHandlerSignature Handler;
		Handler.BindLambda([i, this]()
		{
			ActionsBeingPerformedViaInput.Add(i->GetClass());

			TArray<UNEntity*> Entities = GetCurrentInteractiveEntities(i);
			if (Entities.Num())
				PerformAction(i, { Entities[0] }, true);

			ActionsBeingPerformedViaInput.Remove(i->GetClass());
		});

		NewBinding.ActionDelegate = Handler;
		NewBinding.bConsumeInput = false;

		PlayerController->InputComponent->AddActionBinding(NewBinding);
	}
}

void FNarra::SetPlayerController(APlayerController* InPlayerController)
{
	PlayerController = InPlayerController;
	BindDefaultActionHandles();
}

TArray<UNEntity*> GetCurrentInteractiveEntities(TSubclassOf<UNActionBase> ActionType)
{
    TArray<UNEntity*> Result;

    for (TObjectIterator<UNarraProtagonistComponent> P; P; ++P)
        if (auto* InteractiveEntityComponent = P->GetCurrentInteractiveEntityComponent(ActionType))
            Result.Push(InteractiveEntityComponent->GetNarraEntity());

    return Result;
}

void FNarra::BindInput(TSubclassOf<UNActionBase> NarraAction, const FKey InKey, EInputEvent InInputEvent,
								const bool bInShift, const bool bInCtrl, const bool bInAlt, const bool bInCmd)
{
	//TODO log error for user 
	if (!NarraAction)
	{
#//if WITH_EDITOR
//		UE_LOG(LogNarra, Warning, TEXT("NarraAction not set for NarraBindInput Function.");
//#endif
		return;
	}

	UInputSettings* Settings = GetMutableDefault<UInputSettings>();
	if (!Settings)
		return;

	// Add input mapping.
	FName ActionName = NarraAction->GetFName();

    TArray<FInputActionKeyMapping> ActionMappings;
    Settings->GetActionMappingByName(ActionName, ActionMappings);
	
	for (auto&& Mapping : ActionMappings)
		Settings->RemoveActionMapping(Mapping, false);

	FInputActionKeyMapping NewActionMapping(ActionName, InKey, bInShift, bInCtrl, bInAlt, bInCmd);
	Settings->AddActionMapping(NewActionMapping);
	Settings->ForceRebuildKeymaps();
	//Settings->SaveKeyMappings();
}

void FNarra::BeginGlobalActionCooldown()
{
    if (!GetPlayerController())
        return EmitNoControllerErrorMsg();

    LastActionTime = UGameplayStatics::GetRealTimeSeconds(PlayerController->GetWorld());
}

void FNarra::StartStoryWithCallback(UNStory* Story, const FOnStoryCompletedAssignableEvent& Callback /*= FOnStoryCompletedAssignableEvent()*/)
{
    if (!Story)
        return;

	if (ActiveStoryData.Contains(Story))
		return;

	ActiveStoryData.Add(Story);

	// Find the start block
	UNStoryBlock_Start* StartBlock = nullptr;
	if (!Story->GetBlocks().FindItemByClass<UNStoryBlock_Start>(&StartBlock))
		return;

	// Register listener.
	if (Callback.IsBound())
		Story->OnStoryCompleted.Add(Callback);

	// Pre-start setup.
	Story->PrepareLaunch();

	// Launch the story.
	if (TryMarkBlockAsActive(StartBlock))
		StartBlock->Activate();
}

void FNarra::StartStory(UNStory* Story)
{
	StartStoryWithCallback(Story, FOnStoryCompletedAssignableEvent());
}

void FNarra::EndStory(UNStory* Story, const FString& EndLabel)
{
    if (!ActiveStoryData.Contains(Story))
        return;

	// Cleanup.
    for (auto* Block : ActiveStoryData[Story].ActiveBlocks)
        Block->Deactivate();

    ActiveStoryData.Remove(Story);

    // Inform listeners about the ending.
    Story->OnStoryCompleted.Broadcast(EndLabel);

    // Perform experience action
    PerformAction(UNAction_Experience::StaticClass(), { Story });

	// Complete reset.
	Story->OnStoryCompleted = FOnStoryCompleted();
}

void FNarra::LoadFacts()
{
	FAssetRegistryModule& AssetRegistryModule = FModuleManager::GetModuleChecked<FAssetRegistryModule>("AssetRegistry");
	TArray<FAssetData> AssetData;
	AssetRegistryModule.Get().GetAssetsByClass(FName("NFact"), AssetData);
	for (auto&& Data : AssetData)
		Facts.Add(Cast<UNFact>(Data.GetAsset()));
}

void FNarra::LoadCustomEvents()
{
	TArray<UNStory*> Stories;

	FAssetRegistryModule& AssetRegistryModule = FModuleManager::GetModuleChecked<FAssetRegistryModule>("AssetRegistry");
	TArray<FAssetData> AssetData;
	AssetRegistryModule.Get().GetAssetsByClass(FName("NStory"), AssetData);
	for (auto&& Data : AssetData)
		Stories.Add(Cast<UNStory>(Data.GetAsset()));

    for (auto* Story : Stories)
        for(auto* Block : Story->GetBlocks())
            if(auto* EventBlock = Cast<UNStoryBlock_Event>(Block))
                Events.FindOrAdd(Story).Add(EventBlock->GetEventID(), FNarraEvent());
}

void FNarra::LoadEntities(FString LoadHash)
{
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::GetModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetData;
    AssetRegistryModule.Get().GetAssetsByClass(FName("NEntity"), AssetData);
//     for ( auto&& Data : AssetData )
//         Entities.Add(Cast<UNEntity>(Data.GetAsset()));    
}

void FNarra::PerformAction(TSubclassOf<UNActionBase> Action, const TArray<UObject*>& Assets, bool TriggeredByInput /*= false*/)
{
    // End game -> end story case.
    if (!PlayerController)
        return;

    // Actions triggered by input have cooldowns.
    float TimeSinceLastAction = UGameplayStatics::GetRealTimeSeconds(PlayerController->GetWorld()) - LastActionTime;
    if (TriggeredByInput && (TimeSinceLastAction >= 0) && (TimeSinceLastAction < 0.1f))
        return;

    GEngine->AddOnScreenDebugMessage(8881, 0.1f, FColor::Green, FString::Printf(TEXT("Performing %s"), *Action->GetName()));

    Action->GetDefaultObject<UNActionBase>()->TryPerform(Assets);
}

void FNarra::EmitNoControllerErrorMsg(float TickDelta) const
{
    static float ErrMsgDelay = 0.0f;
    ErrMsgDelay += TickDelta;

    if (ErrMsgDelay >= 3.0f)
    {
        UE_LOG(LogNarra, Error, TEXT("Narra has no player controller!"));
        ErrMsgDelay = 0.0f;
    }
}

void FNarra::EmitNoInteractionModelErrorMsg(float TickDelta) const
{
    static float ErrMsgDelay = 0.0f;
    ErrMsgDelay += TickDelta;

    if (ErrMsgDelay >= 3.0f)
    {
        UE_LOG(LogNarra, Error, TEXT("UNarraProtagonistComponent::FindInteractableEntities not bound!"));
        ErrMsgDelay = 0.0f;
    }
}

void FNarra::SetObjective(UNObjective* Objective, ENObjectiveState NewState)
{
	auto OldState = Objective->State;
	Objective->State = NewState;

    CALL_NARRA_HUD(UpdateObjective, Objective, OldState, Objective->State);
}

bool FNarra::TryMarkBlockAsActive(const UNStoryBlock* Block)
{
	if (ActiveStoryData.Contains(Block->GetStory()) && ActiveStoryData[Block->GetStory()].ActiveBlocks.Contains(Block))
	{
		UE_LOG(LogNarra, Log, TEXT("Failed to activate block: %s from story: %s"), *Block->GetEditorName(), *Block->GetStory()->GetName());
		return false;
	}

#if WITH_EDITOR
    BroadcastBreakpointHitEvent(Block);
#endif

    ActiveStoryData[Block->GetStory()].ActiveBlocks.Add(Block);
    ActivateTagLinkedBlocks(Block);
	return true;
}

bool FNarra::TryMarkBlockAsInactive(const class UNStoryBlock* Block)
{
	if (!ActiveStoryData.Contains(Block->GetStory()) || !ActiveStoryData[Block->GetStory()].ActiveBlocks.Contains(Block))
		return false;

    ActiveStoryData[Block->GetStory()].ActiveBlocks.Remove(Block);
	return true;
}

bool FNarra::TryMarkBlockAsCompleted(const UNStoryBlock* Block)
{
    if (!ActiveStoryData.Contains(Block->GetStory()) || !ActiveStoryData[Block->GetStory()].ActiveBlocks.Contains(Block))
        return false;

    ActiveStoryData[Block->GetStory()].ActiveBlocks.Remove(Block);
    ActiveStoryData[Block->GetStory()].CompletedBlocks.AddUnique(Block);
    DeactivateTagLinkedBlocks(Block);
    return true;
}

#if WITH_EDITOR
void FNarra::BroadcastBreakpointHitEvent(const UNStoryBlock* Block)
{
    if (Block->GetBreakpointStatus() == UNStoryBlock::ENBreakpointState::Enabled)
    {
        //Here we send an event to all instances of debuggers. 
        //Each debugger checks if the sent block is it its scope. If yes it will override bool 'contains' value ands set it to true.
        //Thanks to it we can check if there exist a debugger - in other words editor, which is currently opened and contains given block with the breakpoint. 
        //If yes we can be positive that one of the existing debuggers will handle the breakpoint. If not we should initialize new istance of an editor (with a debugger) which has the block. 
        bool contains = false;
        OnDebuggerContainsBlock.Broadcast(Block, contains);
        if (!contains)
        {
            //TODO: open story here
            //FNStoryEditor::CreateEditor(EToolkitMode::Standalone, EditWithinLevelEditor, story);
        }
        OnBreakpointHit.Broadcast(Block);
    }
}
#endif

void FNarra::ActivateTagLinkedBlocks(const UNStoryBlock* Block)
{
    for (auto&& Tag : Block->GetTags())
        if (Block->GetStory()->GetTagActivatedBlocks().Contains(Tag))
            for (auto* BlockToActivate : Block->GetStory()->GetTagActivatedBlocks()[Tag])
                if (TryMarkBlockAsActive(BlockToActivate))
                    BlockToActivate->Activate();
}

void FNarra::DeactivateTagLinkedBlocks(const UNStoryBlock* Block)
{
    // Deactivate blocks triggering off this block's tags.
    for (auto&& Tag : Block->GetTags())
        if (Block->GetStory()->GetTagActivatedBlocks().Contains(Tag))
            for (auto* BlockToDeactivate : Block->GetStory()->GetTagActivatedBlocks()[Tag])
                if (TryMarkBlockAsInactive(BlockToDeactivate))
                    BlockToDeactivate->Deactivate();
}

void FNarra::SetFactValue(UNFact* Fact, const FString& Value)
{
	if (!Fact)
		return;

    FString PreviousValue = Facts.FindOrAdd(Fact);
	Facts[Fact] = Value;
	OnFactChanged.Broadcast(Fact, PreviousValue);
}

const FString& FNarra::GetFactValue(UNFact* Fact)
{
	return Facts.FindOrAdd(Fact);
}

AHUD* FNarra::GetHUD() const
{
    if (!GetPlayerController())
    {
        EmitNoControllerErrorMsg();
        return nullptr;
    }

    return PlayerController->GetHUD();
}

INarraHUDInterface* FNarra::GetHUDInterface() const
{
    if (!GetPlayerController())
    {
        EmitNoControllerErrorMsg();
        return nullptr;
    }

    return Cast<INarraHUDInterface>(PlayerController->GetHUD());
}

void FNarra::BindEvent(UNStory* Story, const FString& EventID, const FNarraAssignableEvent& Callback)
{
    if (!Story)
        return;

    if (!Events.Contains(Story) || !Events[Story].Contains(EventID))
    {
        UE_LOG(LogNarra, Error, TEXT("[%s] does not contain events with ID=[%s]!"), *Story->GetName(), *EventID);
        return;
    }

	auto& Event = Events[Story][EventID];
	Event.AddUnique(Callback);
}

