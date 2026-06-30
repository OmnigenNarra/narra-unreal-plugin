#include "StoryBlock_Trigger.h"
#include "NarraPCH.h"
#include "Runtime/Fact/NarraFact.h"
#include "AssetData.h"
#include "Runtime/Narra.h"
#include "Runtime/Story/Blocks/End/StoryBlock_End.h"


UNStoryBlock_Trigger::UNStoryBlock_Trigger()
{
    RegisterAssetType(UNFact::StaticClass());
}

void UNStoryBlock_Trigger::Activate() const
{
	FNarra::GetInstance()->OnFactChanged.AddDynamic(this, &UNStoryBlock_Trigger::OnFactChanged);

	Super::Activate();
}

void UNStoryBlock_Trigger::Deactivate() const
{
    Super::Deactivate();
	FNarra::GetInstance()->OnFactChanged.RemoveDynamic(this, &UNStoryBlock_Trigger::OnFactChanged);
}

void UNStoryBlock_Trigger::Complete() const
{
	Super::Complete();
}

void UNStoryBlock_Trigger::Serialize(FArchive& Ar)
{
    Super::Serialize(Ar);

    Ar << ActivationMode;
    Ar << AwaitedValue;
}

#if WITH_EDITOR

FString UNStoryBlock_Trigger::GetComponentTranscript() const
{
    auto* Fact = GetAssetFromBlock<UNFact>(this);
    if (!Fact)
        return TEXT("(unset)");

    FString Op;
    switch (ActivationMode)
    {
        case ENTriggerActivationMode::OnChange: Op = TEXT("(*)"); break;
        case ENTriggerActivationMode::OnIncrease: Op = TEXT("(+)"); break;
        case ENTriggerActivationMode::OnDecrease: Op = TEXT("(-)"); break;
        case ENTriggerActivationMode::OnValueReached: Op = FString::Printf(TEXT("(%s)"), *AwaitedValue); break;
    }

    return Fact->GetName() + " " + Op;
}

void UNStoryBlock_Trigger::SetActivationMode(ENTriggerActivationMode Mode)
{
    Modify();
    ActivationMode = Mode;

    if (ActivationMode != ENTriggerActivationMode::OnValueReached)
        AwaitedValue.Empty();
}

void UNStoryBlock_Trigger::SetAwaitedValue(const FString& NewValue)
{
    Modify();
    AwaitedValue = NewValue;
}
#endif

void UNStoryBlock_Trigger::OnFactChanged(UNFact* Fact, const FString& PreviousValue)
{
    if (Fact != GetAssetFromBlock<UNFact>(this))
        return;

    auto* Narra = FNarra::GetInstance();

    switch (ActivationMode)
    {
        case ENTriggerActivationMode::OnChange:
            break;

        case ENTriggerActivationMode::OnIncrease:
            if (FCString::Atof(*Narra->GetFactValue(Fact)) > FCString::Atof(*PreviousValue))
                break;

        case ENTriggerActivationMode::OnDecrease:
            if (FCString::Atof(*Narra->GetFactValue(Fact)) < FCString::Atof(*PreviousValue))
                break;

        case ENTriggerActivationMode::OnValueReached:
            if (Narra->GetFactValue(Fact) == AwaitedValue)
                break;

        default: return;
    }

    Narra->OnFactChanged.RemoveDynamic(this, &UNStoryBlock_Trigger::OnFactChanged);
    Complete();
}
