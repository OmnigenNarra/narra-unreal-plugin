#include "NarraBlueprintLibrary.h"
#include "NarraPCH.h"
#include "ProtagonistComponent.h"
#include "Entity/EntityComponent.h"

void UNarraBlueprintLibrary::DestroyNarraInstance()
{
	FNarra::GetInstance()->DestroyInstance();
}

void UNarraBlueprintLibrary::NarraSetPlayerController(APlayerController* InPlayerController)
{
	FNarra::GetInstance()->SetPlayerController(InPlayerController);
}

void UNarraBlueprintLibrary::NarraBindInput(TSubclassOf<UNActionBase> NarraAction, const FKey InKey, EInputEvent InInputEvent, const bool bInShift, const bool bInCtrl, const bool bInAlt, const bool bInCmd)
{
	FNarra::GetInstance()->BindInput(NarraAction, InKey, InInputEvent, bInShift, bInCtrl, bInAlt, bInCmd);
}

void UNarraBlueprintLibrary::NarraBindEvent(UNStory* Story, const FString& EventID, const FNarraAssignableEvent& Callback)
{
	FNarra::GetInstance()->BindEvent(Story, EventID, Callback);
}

FNarraSaveGame UNarraBlueprintLibrary::NarraSave()
{
	return FNarra::GetInstance()->Save();
}

void UNarraBlueprintLibrary::NarraLoad(const FNarraSaveGame& SaveObj)
{
	FNarra::GetInstance()->Load(SaveObj);
}

void UNarraBlueprintLibrary::NarraStartStoryWithCallback(UNStory* Story, const FOnStoryCompletedAssignableEvent& Callback)
{
	FNarra::GetInstance()->StartStoryWithCallback(Story, Callback);
}

void UNarraBlueprintLibrary::NarraStartStory(UNStory* Story)
{
	FNarra::GetInstance()->StartStory(Story);
}

void UNarraBlueprintLibrary::NarraEndStory(UNStory* Story, const FString& EndLabel)
{
	FNarra::GetInstance()->EndStory(Story, EndLabel);
}

void UNarraBlueprintLibrary::NarraSetFactValue(UNFact* Fact, const FString& Value)
{
	FNarra::GetInstance()->SetFactValue(Fact, Value);
}

void UNarraBlueprintLibrary::NarraSetObjective(UNObjective* Objective, ENObjectiveState NewState)
{
	FNarra::GetInstance()->SetObjective(Objective, NewState);
}

TArray<UNObjective*> UNarraBlueprintLibrary::NarraGetActiveObjectives()
{
	return FNarra::GetInstance()->GetActiveObjectives();
}

const FString& UNarraBlueprintLibrary::NarraGetFactValue(UNFact* Fact)
{
	return FNarra::GetInstance()->GetFactValue(Fact);
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void FindInteractableEntitiesTraceFromTo(UNarraProtagonistComponent* Protagonist, const FVector& Start, const FVector& LookAt)
{
    TArray<FHitResult> Hits;
    FCollisionObjectQueryParams TraceObjectParams(FCollisionObjectQueryParams::AllObjects);
    FCollisionQueryParams TraceParams = FCollisionQueryParams(FName(TEXT("NInteractionTrace")), false, Protagonist->GetOwner());

    for (auto&& Action : Protagonist->AvailableActions)
    {
        Action.CurrentEntityComponent = nullptr;
        GEngine->AddOnScreenDebugMessage(99909, FLT_MAX, FColor::Yellow, TEXT(""));

        //DrawDebugLine (GetWorld(), Start, Start+LookAt*Action.Range, FColor(255, 0, 0), false, .1f, 0, 1.3f);

        // Perform the trace
        Protagonist->GetWorld()->LineTraceMultiByObjectType(Hits, Start, Start + LookAt * Action.Range, TraceObjectParams, TraceParams);

        // Look for relevant hit
        for (auto&& Hit : Hits)
        {
            if (!Hit.Actor.IsValid())
                continue;

            if (auto * C = Hit.Actor->FindComponentByClass<UNarraEntityComponent>())
            {
                Action.CurrentEntityComponent = C;
                break;
            }
        }
    }
}

void UNarraBlueprintLibrary::NarraFindInteractableEntitiesFPP(UNarraProtagonistComponent* Protagonist)
{
	auto* Narra = FNarra::GetInstance();
    FVector Start = Narra->GetPlayerController()->PlayerCameraManager->GetCameraLocation();
	FVector LookAt = Narra->GetPlayerController()->PlayerCameraManager->GetCameraRotation().Vector();

    FindInteractableEntitiesTraceFromTo(Protagonist, Start, LookAt);
}

void UNarraBlueprintLibrary::NarraFindInteractableEntitiesTPP(UNarraProtagonistComponent* Protagonist)
{
    FVector Start = Protagonist->GetOwner()->GetActorLocation();
    FVector LookAt = Protagonist->GetOwner()->GetActorForwardVector();

    FindInteractableEntitiesTraceFromTo(Protagonist, Start, LookAt);
}

void UNarraBlueprintLibrary::NarraPerformAction(TSubclassOf<UNActionBase> Action, const TArray<UObject*>& Assets)
{
	FNarra::GetInstance()->PerformAction(Action, Assets, false);
}

bool UNarraBlueprintLibrary::NarraIsActionAwaitedByStory(TSubclassOf<UNActionBase> Action, const TArray<UObject*>& Assets)
{
	auto BoundObjs = Action->GetDefaultObject<UNActionBase>()->OnActionPerformed.GetAllObjects();

	for (auto&& BoundObj : BoundObjs)
		if (auto* ActionBlock = Cast<UNStoryBlock_Action>(BoundObj))
			if (ActionBlock->IsMatching(Action, Assets))
				return true;

	return false;
}
