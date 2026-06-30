#include "RuntimeUtils.h"
#include "UnrealNarra/Runtime/Narra.h"
#include "Runtime/Entity/EntityComponent.h"

bool SetAssetInBlock(class UNStoryBlock* Block, const struct FAssetData& Asset, int32 Idx /*= 0*/)
{
    UClass* TargetClass = Block->CanInsertAsset(Asset.GetClass());
    if (!TargetClass)
        return false;

    Block->Modify();
    auto& Refs = Block->AssetRefs[TargetClass->GetName()].Refs;

    // Ensure proper capacity
    if (Refs.Num() <= Idx)
        Refs.SetNum(Idx + 1);

    Refs[Idx] = Asset.ToSoftObjectPath();
    return true;
}

TArray<AActor*> FindActorsByEntity(UNEntity* Entity)
{
    TArray<AActor*> Results;

    for (TObjectIterator<UNarraEntityComponent> EC; EC; ++EC)
        if (EC->GetNarraEntity() == Entity)
            if (auto* Owner = EC->GetOwner())
                if (Owner->HasActorBegunPlay())
                    Results.Push(Owner);

    return Results;
}
