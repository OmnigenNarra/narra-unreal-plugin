// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "NarraFact.generated.h"

UENUM()
enum class ENFactModificationMode : int32
{
    Set,
    IncrementBy,
    DecrementBy,
    AddElement,
    RemoveElement
};

// Fact assets's only purpose is to exist. Values are handled in the game system.
UCLASS(BlueprintType)
class UNREALNARRA_API UNFact : public UDataAsset
{
	GENERATED_BODY()
};
