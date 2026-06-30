#include "SampleHUD_FPP.h"
#include "NarraPCH.h"
#include "Widgets/SWeakWidget.h"
#include "SSampleHUD_FPP.h"
#include "Runtime/Objective/NarraObjective.h"
#include "Runtime/Story/Blocks/Choice/StoryBlock_Choice.h"



ASampleHUD_FPP::ASampleHUD_FPP() 
	: AHUD()
{
	HUDWidget = SNew(SSampleHUD_FPP).HUDActor(this);
}

void ASampleHUD_FPP::AddDialogueLine(const FString& Key, const FText& TextToDisplay, class UNEntity* Character /*= nullptr*/)
{
	HUDWidget->CreateDialogueLine(TextToDisplay);
}

void ASampleHUD_FPP::RemoveDialogueLine(const FString& Key)
{
    HUDWidget->ClearDialogue();
}

void ASampleHUD_FPP::AddChoiceOption(const FText& Option, const UNStoryBlock_Choice* OptionBlock, float Timeout /*= -1.0f*/)
{
    if (Timeout < 0.0f)
    {
        int32 Idx = ActiveDialogueOptions.Add(FDialogueOptionData(Option, OptionBlock));
        HUDWidget->CreateChoiceOption(Idx);
    }
    else
    {
        GetWorld()->GetTimerManager().SetTimer(ChoiceTimeoutHandle, FTimerDelegate::CreateLambda([this, OptionBlock]()
            {
                HUDWidget->ClearDialogue();
                OptionBlock->OnChoiceMade();
            }
        ), 0.1f, false, Timeout);
    }
}

void ASampleHUD_FPP::UpdateObjective(UNObjective* Objective, ENObjectiveState PreviousState, ENObjectiveState NewState)
{
	switch (NewState)
	{
		case ENObjectiveState::Active:		return AddNewObjective(Objective);
		case ENObjectiveState::Completed:	return CompleteObjective(Objective, false);
		case ENObjectiveState::Failed:		return RemoveObjective(Objective, true);
		case ENObjectiveState::Inactive:	return RemoveObjective(Objective, false);
	}
}

void ASampleHUD_FPP::AddNewObjective(class UNObjective* Objective, bool AddSubObjectives)
{
	// Case 1: Insert directly before the first sibling of lower priority.
	auto GetInsertIndex1 = [Objective, this]()
	{
		for (int32 i = 0; i < ActiveObjectives.Num(); ++i)
			if (ActiveObjectives[i].Objective->Parent.LoadSynchronous() == Objective->Parent.LoadSynchronous() && ActiveObjectives[i].Objective->Priority > Objective->Priority)
				return i;

		return -1;
	};

	// Case 2: Insert directly after the parent.
	auto GetInsertIndex2 = [Objective, this]()
	{
		for (int32 i = 0; i < ActiveObjectives.Num(); ++i)
			if (ActiveObjectives[i].Objective->Parent.LoadSynchronous() == Objective->Parent.LoadSynchronous())
				return i+1;

		return -1;
	};

	int32 InsertIdx = GetInsertIndex1();

	if (InsertIdx == -1)
		InsertIdx = GetInsertIndex2();

	if (InsertIdx == -1)
		InsertIdx = ActiveObjectives.Num();
	
	ActiveObjectives.Insert(FObjectiveHUDData(Objective), InsertIdx);
	HUDWidget->UpdateObjectives();
	
    if (AddSubObjectives)
		for (auto&& SubObjectivePtr : Objective->SubObjectives)
			AddNewObjective(SubObjectivePtr.LoadSynchronous(), true);
}

void ASampleHUD_FPP::CompleteObjective(class UNObjective* Objective, bool TryCompleteParentObjective)
{
	auto ObjectiveIT = ActiveObjectives.FindByPredicate([Objective](const auto& O) { return O.Objective == Objective; });
	ObjectiveIT->State = EObjectiveHUDState::Completed;

	if (TryCompleteParentObjective && !Objective->Parent.IsNull())
	{
		bool ParentReady = true;

		for (auto&& OData : ActiveObjectives)
			if (OData.Objective->Parent.LoadSynchronous() == Objective->Parent.LoadSynchronous())
				if (OData.State != EObjectiveHUDState::Completed)
					ParentReady = false;

		if (ParentReady)
			CompleteObjective(Objective->Parent.LoadSynchronous(), true);
	}

	HUDWidget->UpdateObjectives();
}

void ASampleHUD_FPP::RemoveObjective(class UNObjective* Objective, bool Failed)
{
	auto ObjectiveIT = ActiveObjectives.FindByPredicate([Objective](const auto& O) { return O.Objective == Objective; });
    if (!ObjectiveIT)
        return;

	ObjectiveIT->State = Failed ? EObjectiveHUDState::Failed : EObjectiveHUDState::Discarded;

	HUDWidget->UpdateObjectives();
}

void ASampleHUD_FPP::SetCurrentInteractions(const TMap<FString, UNarraEntityComponent*>& Interactions)
{
	bool InteractionsEqual = true;
	auto It1 = CurrentInteractions.CreateConstIterator();
	auto It2 = Interactions.CreateConstIterator();

	while (true)
	{
		if (!It1 && !It2)
			break;

		if (!It1 || !It2 || It1->Value != It2->Value)
			InteractionsEqual = false;

		++It1;
		++It2;
	}
	
	if (InteractionsEqual)
		return;

	CurrentInteractions = Interactions;
	HUDWidget->UpdateInteractions();
}

void ASampleHUD_FPP::BeginPlay()
{
	// Pass our viewport a weak ptr to our widget
	// Viewport's weak ptr will not give Viewport ownership of Widget
	GEngine->GameViewport->AddViewportWidgetContent(
		SNew(SWeakWidget)
		.PossiblyNullContent(HUDWidget.ToSharedRef())
	);

	// Set widget's properties as visible (sets child widget's properties recursively)
	HUDWidget->SetVisibility(EVisibility::Visible);
}

int32 ASampleHUD_FPP::GetObjectiveDepth(UNObjective* Objective) const
{
	auto* ParentObjective = Objective->Parent.LoadSynchronous();

	if (ActiveObjectives.Contains(ParentObjective))
		return 1 + GetObjectiveDepth(ParentObjective);

	return 0;
}

