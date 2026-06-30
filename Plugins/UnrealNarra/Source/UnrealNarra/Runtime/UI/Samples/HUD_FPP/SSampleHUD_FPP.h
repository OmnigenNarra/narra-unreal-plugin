#pragma once
#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class SSampleHUD_FPP : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SSampleHUD_FPP)
	{}
	SLATE_ARGUMENT(TWeakObjectPtr<class ASampleHUD_FPP>, HUDActor);
	SLATE_END_ARGS();

	void Construct(const FArguments& InArgs);

	void CreateDialogueLine(const FText& Line);
	void UpdateObjectives();
	void UpdateInteractions();
	void CreateChoiceOption(int32 Idx);
	void ClearDialogue();

private:
	TWeakObjectPtr<class ASampleHUD_FPP> HUDActor;

	TSharedPtr<class SVerticalBox> DialogueBoxWidget;
	TSharedPtr<class SVerticalBox> ObjectiveBoxWidget;
	TSharedPtr<class SVerticalBox> InteractionIndicatorBoxWidget;
};
