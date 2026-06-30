#include "StoryBlock_Condition.h"
#include "NarraPCH.h"
#include "Runtime/Fact/NarraFact.h"
#include "AssetData.h"
#include "Runtime/Narra.h"

void UNConditionBase::Serialize(FArchive& Ar)
{
    Version = Narra::CurrentVersion;
    Ar << Version;
}

void UNBranchRule::Serialize(FArchive& Ar)
{
    Version = Narra::CurrentVersion;
    Ar << Version;

    Ar << CheckedFactIdx;
    Ar << CompareOp;
    Ar << bHasFactRequirement;
    Ar << RequirementFact;
    Ar << RequirementValue;
}

bool UNBranchRule::Evaluate() const
{
    auto* Narra = FNarra::GetInstance();
    auto* Fact = GetAssetFromBlock<UNFact>(Cast<UNStoryBlock>(GetOuter()->GetOuter()->GetOuter()), CheckedFactIdx);
    auto* ReqFact = GetObjectFromPath<UNFact>(RequirementFact.ToSoftObjectPath());

    if (!Fact)
        return false;

    FString CheckedFactValue = Narra->GetFactValue(Fact);

    switch (CompareOp)
    {
    case ENBranchCompareOp::Exists:
        return !CheckedFactValue.IsEmpty();

    case ENBranchCompareOp::Equals:
        return bHasFactRequirement
            ? CheckedFactValue == Narra->GetFactValue(ReqFact)
            : CheckedFactValue == RequirementValue;

    case ENBranchCompareOp::Contains:
        return bHasFactRequirement
            ? CheckedFactValue.Contains(Narra->GetFactValue(ReqFact))
            : CheckedFactValue.Contains(RequirementValue);

    case ENBranchCompareOp::IsGreater:
        return bHasFactRequirement
            ? FCString::Atoi(*CheckedFactValue) > FCString::Atoi(*Narra->GetFactValue(ReqFact))
            : FCString::Atoi(*CheckedFactValue) > FCString::Atoi(*RequirementValue);

    case ENBranchCompareOp::IsGreaterOrEqual:
        return bHasFactRequirement
            ? FCString::Atoi(*CheckedFactValue) >= FCString::Atoi(*Narra->GetFactValue(ReqFact))
            : FCString::Atoi(*CheckedFactValue) >= FCString::Atoi(*RequirementValue);

    case ENBranchCompareOp::IsLess:
        return bHasFactRequirement
            ? FCString::Atoi(*CheckedFactValue) < FCString::Atoi(*Narra->GetFactValue(ReqFact))
            : FCString::Atoi(*CheckedFactValue) < FCString::Atoi(*RequirementValue);

    case ENBranchCompareOp::IsLessOrEqual:
        return bHasFactRequirement
            ? FCString::Atoi(*CheckedFactValue) <= FCString::Atoi(*Narra->GetFactValue(ReqFact))
            : FCString::Atoi(*CheckedFactValue) <= FCString::Atoi(*RequirementValue);
    }

    return false;
}

UNBranchCase::UNBranchCase()
{
#if WITH_EDITOR
    AddRule();
#endif
}

void UNBranchCase::Serialize(FArchive& Ar)
{
    Version = Narra::CurrentVersion;
    Ar << Version;

    Ar << DisplayName;
    Ar << Rules;
    Ar << JunctionOps;
}

bool UNBranchCase::Evaluate() const
{
    ensure(JunctionOps.Num() == Rules.Num() - 1);

    TArray<bool> IntermediateResults;
    IntermediateResults.Reserve(Rules.Num());

    for (auto* Condition : Rules)
        IntermediateResults.Push(Condition->Evaluate());

    auto WorkOps = JunctionOps;

    // ANDs
    for (int32 i = 0; i < WorkOps.Num(); ++i)
    {
        if (WorkOps[i] == ENBranchJunctionOp::AND)
        {
            IntermediateResults[i] = (IntermediateResults[i] && IntermediateResults[i + 1]);
            IntermediateResults.RemoveAt(i + 1);
            WorkOps.RemoveAt(i--);
        }
        else if (WorkOps[i] == ENBranchJunctionOp::NAND)
        {
            IntermediateResults[i] = !(IntermediateResults[i] && IntermediateResults[i + 1]);
            IntermediateResults.RemoveAt(i + 1);
            WorkOps.RemoveAt(i--);
        }
    }

    // XORs
    for (int32 i = 0; i < WorkOps.Num(); ++i)
    {
        if (WorkOps[i] == ENBranchJunctionOp::XOR)
        {
            IntermediateResults[i] = (IntermediateResults[i] != IntermediateResults[i + 1]);
            IntermediateResults.RemoveAt(i + 1);
            WorkOps.RemoveAt(i--);
        }
        else if (WorkOps[i] == ENBranchJunctionOp::NXOR)
        {
            IntermediateResults[i] = (IntermediateResults[i] == IntermediateResults[i + 1]);
            IntermediateResults.RemoveAt(i + 1);
            WorkOps.RemoveAt(i--);
        }
    }

    // ORs
    while (IntermediateResults.Num() > 1)
        IntermediateResults[0] |= IntermediateResults.Pop();

    return IntermediateResults[0];
}

#if WITH_EDITOR
void UNBranchCase::AddRule()
{
    static int32 DetailIdx = 0;

    Modify();
    FName RuleName = *FString::Printf(TEXT("BranchRule%d"), ++DetailIdx);
    Rules.Push(NewObject<UNBranchRule>(this, RuleName, RF_Transactional));
    JunctionOps.SetNum(Rules.Num() - 1);
}

void UNBranchCase::SetJunctionOperator(int32 Idx, ENBranchJunctionOp NewBooleanOperator)
{
    Modify();
    JunctionOps[Idx] = NewBooleanOperator;
}

void UNBranchCase::SetCheckedFactIdx(int32 Idx, int32 FactIdx)
{
    Rules[Idx]->Modify();
    Rules[Idx]->CheckedFactIdx = FactIdx;
}

void UNBranchCase::SetCompareOperator(int32 Idx, ENBranchCompareOp NewCompareOperator)
{
    Rules[Idx]->Modify();
    Rules[Idx]->CompareOp = NewCompareOperator;
}

void UNBranchCase::SetRuleRequiredValue(int32 Idx, const FString& NewRequirementValue)
{
    Rules[Idx]->Modify();

    if (auto* Fact = FindAssetByName<UNFact>(*NewRequirementValue))
    {
        Rules[Idx]->RequirementFact = Fact;
        Rules[Idx]->RequirementValue.Empty();
        Rules[Idx]->bHasFactRequirement = true;
    }
    else
    {
        Rules[Idx]->RequirementValue = NewRequirementValue;
        Rules[Idx]->RequirementFact = nullptr;
        Rules[Idx]->bHasFactRequirement = false;
    }
}

void UNBranchCase::RemoveRule(int32 Idx)
{
    Modify();
    Rules.RemoveAt(Idx);

    if (Rules.Num() > 0)
        JunctionOps.RemoveAt(Idx - 1);
}

void UNBranchCase::SetDisplayName(const FString& NewName)
{
    Modify();
    DisplayName = NewName;
}

void UNBranchCase::Details_FixupRulesAndJunctions()
{
    if (Rules.Num() != (JunctionOps.Num() + 1))
        JunctionOps.SetNum(Rules.Num() - 1);
}

#endif

UNStoryBlock_Condition::UNStoryBlock_Condition()
{
#if WITH_EDITOR
	SetConditionClass(UNConditionBranch::StaticClass());
#endif
}

void UNStoryBlock_Condition::Initialize() const
{
    Super::Initialize();

    // Iterate or DoN
	if (auto* IterateImpl = Cast<UNConditionIterate>(CurrentImplementation))
        IterateImpl->CurrentPass = 0;

    PinToActivate = -1;
}

void UNStoryBlock_Condition::Activate() const
{
	Super::Activate();
}

void UNStoryBlock_Condition::Complete() const
{
    if (Components.Num() && !ComponentStory)
        return ActivateComponents();
    else
        ClearComponentStory();

    auto* Narra = FNarra::GetInstance();
    if (!Narra->TryMarkBlockAsCompleted(this))
        return;

    // Deactivate blocks triggering off this block's tags.
    for (auto&& Tag : Tags)
        if (GetStory()->GetTagActivatedBlocks().Contains(Tag))
            for (auto* BlockToDeactivate : GetStory()->GetTagActivatedBlocks()[Tag])
                if (Narra->TryMarkBlockAsInactive(BlockToDeactivate))
                    BlockToDeactivate->Deactivate();

    PinToActivate = CurrentImplementation->Evaluate();
    UE_LOG(LogNarra, Log, TEXT("[Condition:%s] [Complete] Chosen output: %d"), *EditorName, PinToActivate);

    ActivateOutLinks();
    PostComplete();
}

bool UNStoryBlock_Condition::ShouldActivateOutLink(const FNStoryBlockLink& Link) const
{
	return Link.PinIdx == PinToActivate;
}

void UNStoryBlock_Condition::Serialize(FArchive& Ar)
{
    Super::Serialize(Ar);

    Ar << CurrentImplementation;
}

void UNStoryBlock_Condition::SaveLoadInnerState(FArchive& Ar) const
{
    Super::SaveLoadInnerState(Ar);
    CurrentImplementation->SaveLoadInnerState(Ar);
}

#if WITH_EDITOR
void UNStoryBlock_Condition::SetConditionClass(UClass* NewClass)
{
	Modify();

	static int32 DetailIdx = 0;
	FName ImplName = *FString::Printf(TEXT("%sImplementationDetail%s_%d"), *GetName(), *NewClass->GetName(), DetailIdx);
	CurrentImplementation = NewObject<UNConditionBase>(this, NewClass, ImplName, RF_Transactional);

	OutLinks.Empty();

    AssetRefs.Reset();
    RegisterAssetType(UNFact::StaticClass());
}

void UNConditionSwitch::AddCase(const FString& Label /*=empty*/)
{
	Modify();
	Cases.Push(Label);
}

void UNConditionSwitch::SetCase(int32 Idx, const FString& Case)
{
	Modify();
	Cases[Idx] = Case;
}

void UNConditionSwitch::RemoveCase(int32 Idx)
{
	Modify();
	Cases.RemoveAt(Idx);
}

void UNConditionDoN::SetNumPasses(int32 InNumPasses)
{
	Modify();
	NumPasses = InNumPasses;
}
#endif // WITH_EDITOR

int32 UNStoryBlock_Condition::GetOutPinsNum() const
{
	TSet<int32> OutPins;

	for (auto&& Link : OutLinks)
		OutPins.Add(Link.PinIdx);

	return OutPins.Num();
}

UNConditionBranch::UNConditionBranch()
{
#if WITH_EDITOR
    AddCase();
#endif
}

void UNConditionBranch::Serialize(FArchive& Ar)
{
    Super::Serialize(Ar);

    Ar << Cases;
}

int32 UNConditionBranch::Evaluate() const
{
	for (int32 i=0; i < Cases.Num(); ++i)
		if (Cases[i]->Evaluate())
			return i + 1;

	// Default case
	return 0;
}

#if WITH_EDITOR
void UNConditionBranch::AddCase()
{
	static int32 DetailIdx = 0;

	Modify();
	FName CaseName = *FString::Printf(TEXT("BranchCase%d"), ++DetailIdx);
    auto* NewCase = NewObject<UNBranchCase>(this, CaseName, RF_Transactional);
    NewCase->SetDisplayName(FString::Printf(TEXT("Case%d"), Cases.Num()));

	Cases.Add(NewCase);
}

void UNConditionBranch::RemoveCase(int32 Idx)
{
	Modify();
	Cases[Idx]->ConditionalBeginDestroy();
	Cases.RemoveAt(Idx);
}
#endif

void UNConditionSwitch::Serialize(FArchive& Ar)
{
    Super::Serialize(Ar);

    Ar << Cases;
}

int32 UNConditionSwitch::Evaluate() const
{
    auto* Fact = GetAssetFromBlock<UNFact>(Cast<UNStoryBlock_Condition>(GetOuter()));
    if (!Fact)
        return 0;

	FString CheckedFactValue = FNarra::GetInstance()->GetFactValue(Fact);
	int32 i = 0;

	for (i; i < Cases.Num(); ++i)
		if (CheckedFactValue == Cases[i])
			return i + 1;

	return 0;
}

int32 UNConditionRandom::Evaluate() const
{
    int32 LastOption = Cast<UNStoryBlock>(GetOuter())->GetLastOutputPinIdx();

    return (LastOption >= 0)
        ? FMath::Rand() % (LastOption + 1)
        : -1;
}

void UNConditionDoN::Serialize(FArchive& Ar)
{
    Super::Serialize(Ar);

    Ar << NumPasses;
}

int32 UNConditionDoN::Evaluate() const
{
    if (++CurrentPass <= NumPasses)
        return 0;
    else
        return 1;
}

int32 UNConditionIterate::Evaluate() const
{
    return FMath::Clamp(CurrentPass++, 0, Cast<UNStoryBlock>(GetOuter())->GetLastOutputPinIdx());
}
