// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NarraEntityType.generated.h"

// EntityType assets's only purpose is to exist. Values are handled in the game system.
UCLASS(ClassGroup = (Narra), BlueprintType, Blueprintable)
class UNREALNARRA_API UNEntityType : public UObject
{
    GENERATED_BODY()
};

// 3 base predefined types.
UCLASS(ClassGroup = (Narra), BlueprintType, Blueprintable)
class UNREALNARRA_API UNEntityTypeCharacter : public UNEntityType
{
    GENERATED_BODY()
};

UCLASS(ClassGroup = (Narra), BlueprintType, Blueprintable)
class UNREALNARRA_API UNEntityTypeObject : public UNEntityType
{
    GENERATED_BODY()
};

UCLASS(ClassGroup = (Narra), BlueprintType, Blueprintable)
class UNREALNARRA_API UNEntityTypeLocation : public UNEntityType
{
    GENERATED_BODY()
};
