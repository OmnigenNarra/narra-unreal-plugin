#include "SSampleHUD_FPP.h"
#include "NarraPCH.h"
#include "SampleHUD_FPP.h"
#include "SlateOptMacros.h"
#include "Runtime/Objective/NarraObjective.h"
#include "Engine/Classes/Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Engine/World.h"
#include "Runtime/Entity/EntityComponent.h"
#include "Runtime/Story/Blocks/Choice/StoryBlock_Choice.h"

BEGIN_SLATE_FUNCTION_BUILD_OPTIMIZATION

void SSampleHUD_FPP::Construct(const FArguments& InArgs)
{
	HUDActor = InArgs._HUDActor;

	ChildSlot
		.VAlign(VAlign_Fill)
		.HAlign(HAlign_Fill)
		[
			SNew(SOverlay)

			// Dialogue line
			+ SOverlay::Slot()
			.VAlign(VAlign_Bottom)
			.HAlign(HAlign_Center)
			.Padding(0, 30)
			[
				SAssignNew(DialogueBoxWidget, SVerticalBox)
			]

			// Objectives
			+ SOverlay::Slot()
			.VAlign(VAlign_Top)
			.HAlign(HAlign_Right)
			.Padding(60, 20)
			[
				SAssignNew(ObjectiveBoxWidget, SVerticalBox)
			]

			// Interaction indicator
			+ SOverlay::Slot()
			.VAlign(VAlign_Top)
			.HAlign(HAlign_Center)
			.Padding(0, 20)
			[
				SAssignNew(InteractionIndicatorBoxWidget, SVerticalBox)
			]
		];
}

void SSampleHUD_FPP::CreateDialogueLine(const FText& Line)
{
	DialogueBoxWidget->ClearChildren();

	DialogueBoxWidget->AddSlot()
	[
		SNew(STextBlock)
		.ShadowColorAndOpacity(FLinearColor::Black)
		.ColorAndOpacity(FLinearColor::White)
		.ShadowOffset(FIntPoint(-1, 1))
		.Font(FCoreStyle::GetDefaultFontStyle("Bold", 32))
		.Text(Line)
	];
}

void SSampleHUD_FPP::UpdateObjectives()
{
	ObjectiveBoxWidget->ClearChildren();

	for (auto&& OData : HUDActor->GetActiveObjectives())
	{
		// Create the text block.
		ObjectiveBoxWidget->AddSlot()
		.Padding(HUDActor->GetObjectiveDepth(OData.Objective)*20.0f, 0, 0, 0)
		[
			SNew(STextBlock)
			.Text(OData.Objective->Text)
			.ShadowColorAndOpacity(FLinearColor::Black)
			.ColorAndOpacity_Lambda([this, &OData]() { return OData.Color; })
			.Visibility_Lambda([this, &OData]() 
			{
				return OData.Color == FLinearColor::Transparent ? EVisibility::Collapsed : EVisibility::HitTestInvisible; 
			})
			.ShadowOffset(FIntPoint(-1, 1))
			.Font(FCoreStyle::GetDefaultFontStyle("Bold", 24))
		];

		FLinearColor TargetFadeColor;

		if (OData.State == EObjectiveHUDState::Completed)
			TargetFadeColor = FLinearColor::Green;

		if (OData.State == EObjectiveHUDState::Failed)
			TargetFadeColor = FLinearColor::Red;

		if (OData.State == EObjectiveHUDState::Discarded)
			TargetFadeColor = FLinearColor::Transparent;

		float StartTime = UGameplayStatics::GetRealTimeSeconds(HUDActor->GetWorld());

		// Start flash animation.
		auto AnimateNewObjective = [this, &OData, StartTime]()
		{
			const static float FlashTime = 3.0f;
			const static float HalfFlashTime = FlashTime * 0.5f;

			float Time = UGameplayStatics::GetRealTimeSeconds(HUDActor->GetWorld()) - StartTime;

			if (Time <= HalfFlashTime)
				OData.Color = FLinearColor::LerpUsingHSV(FLinearColor::Yellow, FLinearColor::White, Time / HalfFlashTime);
			else
				OData.Color = FLinearColor::LerpUsingHSV(FLinearColor::White, FLinearColor::Yellow, (Time - HalfFlashTime) / HalfFlashTime);

			if (Time >= FlashTime)
				HUDActor->GetWorld()->GetTimerManager().ClearTimer(OData.AnimHandle);
		};

		// End fade animation.
		auto AnimateRemoveObjective = [this, &OData, TargetFadeColor, StartTime]()
		{
			const static float FadeTime = 2.0f;
			const static float HalfFadeTime = FadeTime * 0.5f;

			float Time = UGameplayStatics::GetRealTimeSeconds(HUDActor->GetWorld()) - StartTime;

			if (Time <= HalfFadeTime)
				OData.Color = FLinearColor::LerpUsingHSV(FLinearColor::Yellow, TargetFadeColor, Time / HalfFadeTime);
			else
				OData.Color = FLinearColor::LerpUsingHSV(TargetFadeColor, FLinearColor::Transparent, (Time - HalfFadeTime) / HalfFadeTime);

			if (Time >= FadeTime)
			{
				OData.Color = FLinearColor::Transparent;
				HUDActor->GetWorld()->GetTimerManager().ClearTimer(OData.AnimHandle);
				HUDActor->GetActiveObjectives().Remove(OData.Objective);
			}
		};

		switch (OData.State)
		{
			case EObjectiveHUDState::Normal: 
				break;

			case EObjectiveHUDState::New: 
				OData.State = EObjectiveHUDState::Normal;
				HUDActor->GetWorld()->GetTimerManager().SetTimer(OData.AnimHandle, FTimerDelegate::CreateLambda(AnimateNewObjective), 0.001f, true);
				break;

			default:
				HUDActor->GetWorld()->GetTimerManager().SetTimer(OData.AnimHandle, FTimerDelegate::CreateLambda(AnimateRemoveObjective), 0.001f, true);
				break;
		}
	}
}

END_SLATE_FUNCTION_BUILD_OPTIMIZATION

void SSampleHUD_FPP::UpdateInteractions()
{
	InteractionIndicatorBoxWidget->ClearChildren();

	for (auto&& Interaction : HUDActor->GetCurrentInteractions())
	{
		if (!Interaction.Value)
			continue;

		FString Label = Interaction.Key + TEXT("(") + Interaction.Value->GetOwner()->GetName() + TEXT(")");

		InteractionIndicatorBoxWidget->AddSlot()
		[
			SNew(STextBlock)
			.Text(FText::FromString(Label))
			.ShadowColorAndOpacity(FLinearColor::Black)
			.ColorAndOpacity(FLinearColor::MakeRandomColor())
			.ShadowOffset(FIntPoint(-1, 1))
			.Font(FCoreStyle::GetDefaultFontStyle("Bold", 24))
		];
	}
}

void SSampleHUD_FPP::CreateChoiceOption(int32 Idx)
{
    auto& Option = HUDActor->GetActiveDialogueOptions()[Idx];

    DialogueBoxWidget->AddSlot()
	[
	    SNew(SButton)
		.OnClicked_Lambda([&Option, this]() 
		{ 
			ClearDialogue();
			Option.OptionBlock->OnChoiceMade();
            HUDActor->GetWorld()->GetTimerManager().ClearTimer(HUDActor->ChoiceTimeoutHandle);
			return FReply::Handled(); 
		})
		.ButtonColorAndOpacity(FLinearColor::Transparent)
		.Content()
		[
			SNew(STextBlock)
			.ShadowColorAndOpacity(FLinearColor::Black)
			.ColorAndOpacity(FLinearColor::Yellow)
			.ShadowOffset(FIntPoint(-1, 1))
			.Font(FCoreStyle::GetDefaultFontStyle("Bold", 32))
			.Text(Option.Label)
		]
	];
}

void SSampleHUD_FPP::ClearDialogue()
{
	DialogueBoxWidget->ClearChildren();
}
