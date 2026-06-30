#pragma once

#include "CoreMinimal.h"
#include "UObject/ObjectMacros.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Narra.h"
#include "NarraBlueprintLibrary.generated.h"


class UNarraProtagonistComponent;

UCLASS(meta = (ScriptName = "NarraLibrary"))
class UNREALNARRA_API UNarraBlueprintLibrary : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Narra")
	static void DestroyNarraInstance();
	
	//Global config.
	UFUNCTION(BlueprintCallable, Category = "Narra")
	static void NarraSetPlayerController(APlayerController* InPlayerController);
	
	UFUNCTION(BlueprintCallable, Category = "Narra")
	static void NarraBindInput(TSubclassOf<UNActionBase> NarraAction, const FKey InKey, EInputEvent InInputEvent = IE_Pressed, const bool bInShift = false, const bool bInCtrl = false, const bool bInAlt = false, const bool bInCmd = false);
	
	UFUNCTION(BlueprintCallable, Category = "Narra")
	static void NarraBindEvent(UNStory* Story, const FString& EventID, const FNarraAssignableEvent& Callback);
	
	//save and load
	UFUNCTION(BlueprintCallable, Category = "Narra")
	static FNarraSaveGame NarraSave();

	UFUNCTION(BlueprintCallable, Category = "Narra")
	static void NarraLoad(const FNarraSaveGame& SaveObj);

	//story
	UFUNCTION(BlueprintCallable, Category = "Narra|Story")
	static void NarraStartStoryWithCallback(UNStory* Story, const FOnStoryCompletedAssignableEvent& Callback);

	UFUNCTION(BlueprintCallable, Category = "Narra|Story")
	static void NarraStartStory(UNStory* Story);

	UFUNCTION(BlueprintCallable, Category = "Narra|Story")
	static void NarraEndStory(UNStory* Story, const FString& EndLabel);
	
	// get set narra objects
	UFUNCTION(BlueprintCallable, Category = "Narra|Story")
	static void NarraSetFactValue(UNFact* Fact, const FString& Value);

	UFUNCTION(BlueprintCallable, Category = "Narra|Story")
	static void NarraSetObjective(UNObjective* Objective, ENObjectiveState NewState);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Narra|Story")
	TArray<UNObjective*> NarraGetActiveObjectives();

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Narra|Story")
	static const FString& NarraGetFactValue(UNFact* Fact);
	
	//------------------------------------------------------------

    UFUNCTION(BlueprintCallable, Category = "Narra|Interaction")
    static void NarraFindInteractableEntitiesFPP(UNarraProtagonistComponent* Protagonist);

    UFUNCTION(BlueprintCallable, Category = "Narra|Interaction")
    static void NarraFindInteractableEntitiesTPP(UNarraProtagonistComponent* Protagonist);

	//Assets are needed for the logic associated with the given action
	UFUNCTION(BlueprintCallable, Category = "Narra|Interaction")
	static void NarraPerformAction(TSubclassOf<UNActionBase> Action, const TArray<UObject*>& Assets);

	UFUNCTION(BlueprintCallable, Category = "Narra|Interaction")
	static bool NarraIsActionAwaitedByStory(TSubclassOf<UNActionBase> Action, const TArray<UObject*>& Assets);	
};