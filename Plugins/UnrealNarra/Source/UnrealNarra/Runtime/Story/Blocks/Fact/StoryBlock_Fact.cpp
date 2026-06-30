#include "StoryBlock_Fact.h"
#include "NarraPCH.h"
#include "Runtime/Story/NarraStory.h"
#include "AssetData.h"
#include "Runtime/Narra.h"


UNStoryBlock_Fact::UNStoryBlock_Fact()
{
    RegisterAssetType(UNFact::StaticClass());
}

void UNStoryBlock_Fact::Activate() const
{
	Super::Activate();
}

void UNStoryBlock_Fact::Complete() const
{
	auto* Narra = FNarra::GetInstance();
	auto* Fact = GetAssetFromBlock<UNFact>(this);
    if (!Fact)
    {
        UE_LOG(LogNarra, Warning, TEXT("Missing fact in story %s block %s"), *GetStory()->GetName(), *GetEditorName());
        return Super::Complete();
    }

    FString NewValue;

	// Change the fact
	switch (ModificationMode)
	{
	case ENFactModificationMode::Set:
        NewValue = Value;
		break;

	case ENFactModificationMode::IncrementBy:
        NewValue = FString::FromInt(FCString::Atoi(*Narra->GetFactValue(Fact)) + FCString::Atoi(*Value));
		break;

	case ENFactModificationMode::DecrementBy:
        NewValue = FString::FromInt(FCString::Atoi(*Narra->GetFactValue(Fact)) - FCString::Atoi(*Value));
		break;

	case ENFactModificationMode::AddElement:
        NewValue = Narra->GetFactValue(Fact);
        if (!NewValue.IsEmpty())
            NewValue += ("|" + Value);
        else
            NewValue = Value;
		break;

	case ENFactModificationMode::RemoveElement:
        NewValue = Narra->GetFactValue(Fact).Replace(*Value, TEXT(""), ESearchCase::CaseSensitive);
        while (NewValue.EndsWith("|"))
            NewValue.RemoveFromEnd(TEXT("|"));
        while (NewValue.StartsWith("|"))
            NewValue.RemoveFromStart(TEXT("|"));
		break;
	}

    Narra->SetFactValue(Fact, NewValue);

	// Notify
	UE_LOG(LogNarra, Log, TEXT("[Fact:%s] [Complete] %s current value: %s"), *EditorName, *Fact->GetName(), *Narra->GetFactValue(Fact));

	Super::Complete();
}

void UNStoryBlock_Fact::Serialize(FArchive& Ar)
{
    Super::Serialize(Ar);

    Ar << ModificationMode;
    Ar << Value;
}

#if WITH_EDITOR
FString UNStoryBlock_Fact::GetComponentTranscript() const
{
    auto* Fact = GetAssetFromBlock<UNFact>(this);
    if (!Fact)
        return TEXT("(unset)");

    FString Op;
    switch (ModificationMode)
    {
        case ENFactModificationMode::Set: Op = "= " + (Value.IsEmpty() ? "(null)" : Value); break;
        case ENFactModificationMode::IncrementBy: Op = "+ " + Value; break;
        case ENFactModificationMode::DecrementBy: Op = "- " + Value; break;
        case ENFactModificationMode::AddElement: Op = "+ {" + Value + "}"; break;
        case ENFactModificationMode::RemoveElement: Op = "- {" + Value + "}"; break;
    }

    return Fact->GetName() + " " + Op;
}

void UNStoryBlock_Fact::SetModificationMode(ENFactModificationMode Mode)
{
	Modify();
	ModificationMode = Mode;
}

void UNStoryBlock_Fact::SetValue(const FString& NewValue)
{
	Modify();
	Value = NewValue;
}

#endif // WITH_EDITOR