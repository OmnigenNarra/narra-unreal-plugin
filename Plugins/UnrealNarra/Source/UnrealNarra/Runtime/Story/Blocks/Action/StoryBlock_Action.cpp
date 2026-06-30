#include "StoryBlock_Action.h"
#include "NarraPCH.h"
#include "Runtime/Story/NarraStory.h"
#include "Runtime/Objective/NarraObjective.h"
#include "Runtime/ProtagonistComponent.h"
#include "Runtime/Story/Blocks/End/StoryBlock_End.h"
#include "Runtime/Narra.h"

#if WITH_EDITOR
#include "Runtime/Slate/Public/Framework/Application/SlateApplication.h"
#endif

UNStoryBlock_Action::UNStoryBlock_Action()
{
#if WITH_EDITOR
    SetActionType(UNAction_Interact::StaticClass());
#endif
}

TArray<UObject*> GetAssetsAsArray(const UNStoryBlock* Block)
{
    TArray<UObject*> Result;

    for (auto&& AssetIt : Block->GetAssetRefs())
        for (auto&& AssetPath : AssetIt.Value.Refs)
            Result.Push(AssetPath.TryLoad());

    return Result;
}

void UNStoryBlock_Action::Activate() const
{
    auto* ActionObject = ActionClass->GetDefaultObject<UNActionBase>();
    ActionObject->OnActionPerformed.AddUniqueDynamic(this, &UNStoryBlock_Action::OnActionPerformed);
	Super::Activate();

    TArray<UObject*> AssetsArray = GetAssetsAsArray(this);
    if (ActionObject->IsAlreadyPerformed(AssetsArray))
        ActionObject->ForcePerform(AssetsArray);
}

void UNStoryBlock_Action::Deactivate() const
{
    Super::Deactivate();
    ActionClass->GetDefaultObject<UNActionBase>()->OnActionPerformed.RemoveDynamic(this, &UNStoryBlock_Action::OnActionPerformed);
}

void UNStoryBlock_Action::Complete() const
{
    ActionClass->GetDefaultObject<UNActionBase>()->OnActionPerformed.RemoveDynamic(this, &UNStoryBlock_Action::OnActionPerformed);
	Super::Complete();
}

void UNStoryBlock_Action::Serialize(FArchive& Ar)
{
    Super::Serialize(Ar);

    Ar << ActionClass;
}

bool UNStoryBlock_Action::IsMatching(TSubclassOf<UNActionBase> ActionType, const TArray<UObject*>& Assets) const
{
    if (ActionType != ActionClass)
        return false;

    for (auto&& Asset : Assets)
        if (AssetRefs.Contains(Asset->GetClass()->GetName()))
            if (!AssetRefs[Asset->GetClass()->GetName()].Refs.Contains(Asset))
                return false;

    return true;
}

#if WITH_EDITOR

FString UNStoryBlock_Action::GetComponentTranscript() const
{
    FString Result = ActionClass->GetName();
    Result.RemoveFromStart(TEXT("NAction_"));
    Result += TEXT(" {");

    bool BeyondFirstAsset = false;

    for (auto&& RefsIt : AssetRefs)
    {
        for (auto&& Path : RefsIt.Value.Refs)
        {
            if (BeyondFirstAsset)
                Result += ", ";

            Result += Path.GetAssetName();
            BeyondFirstAsset = true;
        }
    }

    Result += TEXT("}");
    return Result;
}

void UNStoryBlock_Action::SetActionType(TSubclassOf<UNActionBase> NewType)
{
    Modify();

    static int32 DetailIdx = 0;
    FName ImplName = *FString::Printf(TEXT("%sImplementationDetail%s_%d"), *GetName(), *NewType->GetName(), DetailIdx);
    ActionClass = NewType;

    AssetRefs.Reset();

    if (GetActionType() == UNAction_Experience::StaticClass())
        RegisterAssetType(UNStory::StaticClass());
    else
        RegisterAssetType(UNEntity::StaticClass());
}

#endif

void UNStoryBlock_Action::OnActionPerformed(const TArray<UObject*>& Assets)
{
    if (IsMatching(ActionClass, Assets))
        Complete();
}
