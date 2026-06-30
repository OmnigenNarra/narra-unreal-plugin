// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "NarraObjective.generated.h"

UENUM(BlueprintType)
enum class ENObjectiveState : uint8
{
	Inactive,
	Active,
	Completed,
	Failed
};

UCLASS(BlueprintType)
class UNREALNARRA_API UNObjective : public UDataAsset
{
	GENERATED_BODY()

public:
	UNObjective() : State(ENObjectiveState::Inactive) {}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Narra")
	TSoftObjectPtr<UNObjective> Parent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Narra")
	TArray<TSoftObjectPtr<UNObjective>> SubObjectives;

	// TODO: Localization, string table?
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (MultiLine = "true"), Category = "Narra")
	FText Text;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Narra")
	int32 Priority;

	UPROPERTY(Transient, BlueprintReadWrite, Category = "Narra")
	ENObjectiveState State;
};
