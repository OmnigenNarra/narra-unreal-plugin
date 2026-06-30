#pragma once
#include "CoreMinimal.h"
#include "Core/Public/Misc/Optional.h"
#include "AssetRegistryModule.h"

UNREALNARRA_API bool SetAssetInBlock(class UNStoryBlock* Block, const struct FAssetData& Asset, int32 Idx = 0);
UNREALNARRA_API TArray<AActor*> FindActorsByEntity(class UNEntity* Entity);

template<typename T>
inline TArray<T> operator&(const TArray<T>& A, const TArray<T>& B)
{
    TArray<T> Result;

    for (auto&& Obj : A)
        if (B.Contains(Obj))
            Result.Add(Obj);

    return Result;
}

template<typename T=UObject>
T* GetObjectFromPath(const FSoftObjectPath& Path)
{
	if (Path.IsNull() || (IsInGameThread() && IsGarbageCollecting()))
		return nullptr;

	if (auto* Object = Path.ResolveObject())
		return Cast<T>(Object);

	if (auto* Object = Path.TryLoad())
		return Cast<T>(Object);

	return nullptr;
}

template<typename BlockType>
const FSoftObjectPath& GetInBlockAssetPath(BlockType* Block, UClass* AssetClass, int32 Idx = 0)
{
    static FSoftObjectPath Dummy;

    if (IsInGameThread() && IsGarbageCollecting())
        return Dummy;

	for (auto RefsIt = ((std::remove_const_t<BlockType>*)(Block))->AssetRefs.CreateIterator(); RefsIt; ++RefsIt)
	{
		UClass* Class = FindObject<UClass>(ANY_PACKAGE, *RefsIt.Key());
		if (UClass::FindCommonBase(AssetClass, Class) != Class)
			continue;

		if (RefsIt.Value().Refs.Num() <= Idx)
			continue;

		return RefsIt.Value().Refs[Idx];
	}

	return Dummy;
}

template<typename T, typename BlockType>
T* GetAssetFromBlock(BlockType* Block, int32 Idx = 0)
{
	return GetObjectFromPath<T>(GetInBlockAssetPath(Block, T::StaticClass(), Idx));
}

template<typename T, typename AssetType>
TArray<T*> GetAllBlocksOfClass(AssetType* Asset)
{
	TArray<T*> Result;

	for (auto* Block : Asset->GetBlocks())
		if (auto* WantedBlock = Cast<T>(Block))
			Result.Push(WantedBlock);

	return Result;
}

template<typename T>
T* FindAssetByName(const FString& Name)
{
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::GetModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetData;
    AssetRegistryModule.Get().GetAssetsByClass(T::StaticClass()->GetFName(), AssetData);
    for (auto&& Data : AssetData)
        if (Data.AssetName == *Name)
            return Cast<T>(Data.GetAsset());

    return nullptr;
}

#define DECLARE_FLAG_OPERATORS(Flag)														\
inline Flag operator|(const Flag& A, const Flag& B) { return Flag(int32(A) | int32(B));	}	\
inline Flag operator&(const Flag& A, const Flag& B)	{ return Flag(int32(A) & int32(B)); }	\
inline Flag operator~(const Flag& A) { return Flag(~int32(A)); }							\
inline bool operator!(const Flag& A) { return A == Flag::None; }							\
inline Flag& operator|=(Flag& A, const Flag& B) { return A = A | B; }						\
inline Flag& operator&=(Flag& A, const Flag& B) { return A = A & B; }
