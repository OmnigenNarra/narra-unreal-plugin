#include "StoryBlock_Choice.h"
#include "NarraPCH.h"
#include "AssetData.h"
#include "Runtime/Narra.h"
#include "Runtime/UI/NarraHUD.h"
#include "GameFramework/HUD.h"

UNStoryBlock_Choice::UNStoryBlock_Choice()
{
    RegisterAssetType(UNEntity::StaticClass());
}

void UNStoryBlock_Choice::PostComplete() const
{
    auto* Narra = FNarra::GetInstance();

    if (!FNarra::GetInstance()->GetActiveStoryData().Contains(GetStory()))
        return;

    // Deactivate all other options.
    auto& MyStoryBlocks = FNarra::GetInstance()->GetActiveStoryData()[GetStory()].ActiveBlocks;
    for (int32 i = 0; i < MyStoryBlocks.Num(); ++i)
        if (auto* OptionBlock = Cast<UNStoryBlock_Choice>(MyStoryBlocks[i]))
            if (Narra->TryMarkBlockAsInactive(MyStoryBlocks[i--]))
                OptionBlock->Deactivate();
}

void UNStoryBlock_Choice::Serialize(FArchive& Ar)
{
    Super::Serialize(Ar);

    Ar << Label;
    Ar << Order;
    Ar << InvisibleTimeout;
}

void UNStoryBlock_Choice::Complete() const
{
	UE_LOG(LogNarra, Log, TEXT("[Option] [Complete] Option chosen: %s"), *EditorName );
	Super::Complete();
}

void UNStoryBlock_Choice::Activate() const
{
	UE_LOG(LogNarra, Log, TEXT("[Option] [Activate] Option added: %s"), *EditorName);

    CALL_NARRA_HUD(AddChoiceOption, Label, this, -1);

	Super::Activate();

	// Do not complete now. See OnChoiceMade()
}

void UNStoryBlock_Choice::SetLabel(const FText& InLabel)
{
    Modify();
    Label = InLabel;
}

void UNStoryBlock_Choice::SetOrder(int32 InOrder)
{
    Modify();
    Order = InOrder;
}

void UNStoryBlock_Choice::NarraOnChoiceMade() const
{
	OnChoiceMade();
}

void UNStoryBlock_Choice::OnChoiceMade() const
{
    Complete();
}
