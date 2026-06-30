#pragma once
#include "GameFramework/HUD.h"
#include "Runtime/UI/NarraHUD.h"
#include "SampleHUD_FPP.generated.h"

class UNObjective;

enum class EObjectiveHUDState
{
	New,
	Normal,
	Completed,
	Failed,
	Discarded
};

struct FObjectiveHUDData
{
	FObjectiveHUDData(UNObjective* O) 
		: Objective(O)
		, State(EObjectiveHUDState::New)
		, Color(FLinearColor::Yellow)
	{}

	UNObjective* Objective;
	EObjectiveHUDState State;
	FLinearColor Color;
	FTimerHandle AnimHandle;

	bool operator==(const FObjectiveHUDData& Other) const
	{
		return Objective == Other.Objective;
	}
};

struct FDialogueOptionData
{
	FDialogueOptionData(const FText& InText, const UNStoryBlock_Choice* InOptionBlock)
		: Label(InText)
		, OptionBlock(InOptionBlock)
	{}

	FText Label;
    const UNStoryBlock_Choice* OptionBlock;
};

UCLASS()
class ASampleHUD_FPP : public AHUD, public INarraHUDInterface
{
	GENERATED_BODY()

public:
	ASampleHUD_FPP();

	// Begin INarraHUDInterface
	virtual void AddDialogueLine(const FString& Key, const FText& TextToDisplay, class UNEntity* Character = nullptr) override;
	virtual void RemoveDialogueLine(const FString& Key) override;
	virtual void AddChoiceOption(const FText& Option, const UNStoryBlock_Choice* OptionBlock, float Timeout = -1.0f) override;

	virtual void UpdateObjective(class UNObjective* Objective, ENObjectiveState PreviousState, ENObjectiveState NewState) override;
	void AddNewObjective(UNObjective* Objective, bool AddSubObjectives = false);
	void CompleteObjective(UNObjective* Objective, bool TryCompleteParentObjective);
	void RemoveObjective(UNObjective* Objective, bool Failed);

	virtual void SetCurrentInteractions(const TMap<FString, UNarraEntityComponent*>& Interactions) override;
	// End INarraHUDInterface

	// Begin UObject Interface
	void BeginPlay() override;
	// End UObject Interface

	const auto& GetCurrentInteractions() const { return CurrentInteractions; }
	auto& GetActiveObjectives() { return ActiveObjectives; }
	const auto& GetActiveDialogueOptions() const { return ActiveDialogueOptions; }

	int32 GetObjectiveDepth(UNObjective* Objective) const;

    FTimerHandle ChoiceTimeoutHandle;

private:
	TSharedPtr<class SSampleHUD_FPP> HUDWidget;

	TMap<FString, class UNarraEntityComponent*> CurrentInteractions;
	TArray<FObjectiveHUDData> ActiveObjectives;
	TArray<FDialogueOptionData> ActiveDialogueOptions;
};
