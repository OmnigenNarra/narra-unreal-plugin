#pragma once
#include "UObject/Object.h"
#include "Runtime/Entity/NarraEntity.h"
#include "Serialization/Archive.h"
#include "NarraSaveGame.generated.h"

class UNStoryBlock;
class UNObjective;
class UNFact;
class UNStory;

USTRUCT()
struct FNBlockSaveData
{
    GENERATED_BODY()

    FNBlockSaveData() = default;
    FNBlockSaveData(const TSoftObjectPtr<UNStoryBlock>& InBlock, const TArray<uint8>& InInnerState)
        : Block(InBlock)
        , InnerState(InInnerState)
    {}

    UPROPERTY(SaveGame)
    TSoftObjectPtr<UNStoryBlock> Block;

    UPROPERTY(SaveGame)
    TArray<uint8> InnerState;
};

inline FArchive& operator<<(FArchive& Ar, FNBlockSaveData& SD)
{
    Ar << SD.Block;
    Ar << SD.InnerState;

    return Ar;
}

USTRUCT()
struct FNStoryStateSaveData
{
    GENERATED_BODY()

    UPROPERTY(SaveGame)
        TArray<FNBlockSaveData> ActiveBlocks;

    UPROPERTY(SaveGame)
        TArray<FNBlockSaveData> CompletedBlocks;
};

inline FArchive& operator<<(FArchive& Ar, FNStoryStateSaveData& SS)
{
    Ar << SS.ActiveBlocks;
    Ar << SS.CompletedBlocks;

    return Ar;
}

// Subobject for the game's SaveGame class
USTRUCT(BlueprintType)
struct FNarraSaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(SaveGame)
    TMap<TSoftObjectPtr<UNStory>, FNStoryStateSaveData> ActiveStoryData;

    UPROPERTY(SaveGame)
    TMap<TSoftObjectPtr<UNFact>, FString> FactValues;

    UPROPERTY(SaveGame)
    TArray<TSoftObjectPtr<UNObjective>> ActiveObjectives;

    UPROPERTY(SaveGame)
    TMap<TSoftObjectPtr<UNEntity>, FNEntityInfo> EntityInfos;

    UPROPERTY(SaveGame)
    TSoftObjectPtr<UNEntity> CurrentLocation;
};

inline FArchive& operator<<(FArchive& Ar, FNarraSaveGame& SG)
{
    Ar << SG.ActiveStoryData;
    Ar << SG.FactValues;
    Ar << SG.ActiveObjectives;
    Ar << SG.EntityInfos;
    Ar << SG.CurrentLocation;

    return Ar;
}
