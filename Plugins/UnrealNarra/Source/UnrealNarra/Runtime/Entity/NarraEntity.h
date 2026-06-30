// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "NarraEntityType.h"
#include "Runtime/Common/RuntimeUtils.h"
#include "NarraEntity.generated.h"

UENUM()
enum class ENEntityState : int32
{
    None,
    Opened = 1 << 0,
    Closed = 1 << 1,
};

DECLARE_FLAG_OPERATORS(ENEntityState)

class UNEntity;

USTRUCT(BlueprintType)
struct FNEntityInfo
{
    GENERATED_BODY()

    FNEntityInfo() : State(ENEntityState::None) {}

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Narra")
    ENEntityState State;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Narra")
    TSoftObjectPtr<UNEntity> Owner;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Narra")
    TArray<TSoftObjectPtr<UNEntity>> OwnedEntities;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Narra")
    TSoftObjectPtr<UNEntity> CurrentLocation;
};

inline FArchive& operator<<(FArchive& Ar, FNEntityInfo& EI)
{
    Ar << EI.State;
    Ar << EI.Owner;
    Ar << EI.OwnedEntities;
    Ar << EI.CurrentLocation;

    return Ar;
}

// Entity assets's only purpose is to exist. Values are handled in the game system.
UCLASS(BlueprintType)
class UNREALNARRA_API UNEntity : public UDataAsset
{
	GENERATED_BODY()

public:
    bool IsActiveInStory(TSubclassOf<class UNActionBase> Action);

    // Version for EntityType Class !
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Narra")
    TArray<TSubclassOf<UNEntityType>> EntityTypes;

    //UPROPERTY(EditAnywhere, Category = "Narra")
    //TSoftObjectPtr<UNEntity> OuterLocation;

    //////////////////////////////////////////////////////////////////////
    UPROPERTY(Transient)
    TSet<class UNarraEntityComponent*> ReferringComponents;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Narra")
    FNEntityInfo Info;
};

inline UNEntity* GetProtagonistEntity()
{
    return UNEntity::StaticClass()->GetDefaultObject<UNEntity>();
}
