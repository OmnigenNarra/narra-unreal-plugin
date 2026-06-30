#include "StoryGraphNode_Condition.h"
#include "NarraEditorPCH.h"
#include "Runtime/Story/Blocks/Condition/StoryBlock_Condition.h"
#include "SStoryGraphNode_Condition.h"
#include "Editor/Common/NarraStyle.h"
#include "Runtime/Fact/NarraFact.h"

void UNStoryGraphNode_Condition::PostInitialize()
{
	Super::PostInitialize();

    ResetOutputPins();

    if (auto* Branch = Cast<UNConditionBranch>(Cast<UNStoryBlock_Condition>(Block)->GetImplementation()))
    {
        auto* Data = CreateAdditionalData<UNBranchNodeFactData>();
        for (auto* Case : Branch->GetCases())
        {
            FNFactArrayWrapper Facts;
            for (auto* Rule : Case->GetRules())
                (*Facts).Push(GetAssetFromBlock<UNFact>(Block, Rule->CheckedFactIdx));

            Data->CheckedFacts.Push(Facts);
        }
    }
}

void UNStoryGraphNode_Condition::ReconstructNode()
{
	Super::ReconstructNode();

	if (!GetStoryGraph()->bIsPastingNodes)
		ResetOutputPins();
}

FLinearColor UNStoryGraphNode_Condition::GetNodeTitleColor() const
{
    static FColor C = FColor(159, 119, 159, 255);
    return C;
}

TSharedPtr<SGraphNode> UNStoryGraphNode_Condition::CreateVisualWidget()
{
	return SNew(SNStoryGraphNode_Condition, this);
}

UEdGraphPin* UNStoryGraphNode_Condition::CreateCustomPin(EEdGraphPinDirection Dir, const FString& DisplayName /*= FString()*/, const FCreatePinParams& PinParams /*= FCreatePinParams()*/)
{
    UEdGraphPin* NewPin = nullptr;
    auto* SwitchImpl = Cast<UNConditionSwitch>(Cast<UNStoryBlock_Condition>(Block)->GetImplementation());

    // Create Pin
    static int32 DetailIndex = 0;
    if (Dir == EGPD_Input)
    {
        NewPin = CreateInputPin(UNStoryGraphSchema::PC_CustomExec, FString::Printf(TEXT("custom_pin_%d"), ++DetailIndex), DisplayName, PinParams);
    }
    else
    {
        NewPin = CreateOutputPin(SwitchImpl ? UNStoryGraphSchema::PC_ContentExec : UNStoryGraphSchema::PC_CustomExec, FString::Printf(TEXT("custom_pin_%d"), ++DetailIndex), DisplayName, PinParams);

        if (SwitchImpl)
        {
            SwitchImpl->AddCase(TEXT("[Case]"));
            NewPin->bAdvancedView = true;
        }
    }

    return NewPin;
}

void UNStoryGraphNode_Condition::OnRemoveCustomPin(UEdGraphPin* PinAboutToBeRemoved)
{
    if (auto* SwitchImpl = Cast<UNConditionSwitch>(Cast<UNStoryBlock_Condition>(Block)->GetImplementation()))
        SwitchImpl->RemoveCase(GetPinIndexInDirection(PinAboutToBeRemoved, EGPD_Output) - 1);
}

void UNStoryGraphNode_Condition::CreateDefaultOutputPins()
{
	static int32 DetailIndex = 0;
	auto* ConditionBlock = Cast<UNStoryBlock_Condition>(Block);

    // Branch
    if (auto* BranchImpl = Cast<UNConditionBranch>(ConditionBlock->GetImplementation()))
    {
        CreateOutputPin(UNStoryGraphSchema::PC_Exec, Pins::OutDefault, TEXT("Default"));

        for (int32 i = 0; i < BranchImpl->GetCases().Num(); ++i)
            CreateOutputPin(UNStoryGraphSchema::PC_ContentExec, FString::Printf(TEXT("case_%d"), ++DetailIndex));
    }
	// Switch
	else if (auto* SwitchImpl = Cast<UNConditionSwitch>(ConditionBlock->GetImplementation()))
	{
		CreateOutputPin(UNStoryGraphSchema::PC_Exec, Pins::OutDefault, TEXT("Default"));

		// Create case pins
		for (int32 i=0; i<SwitchImpl->GetCases().Num(); ++i)
			CreateCasePin(UNStoryGraphSchema::PC_ContentExec, FString::Printf(TEXT("case_%d"), ++DetailIndex), FString());

        CreateOutputPin(UNStoryGraphSchema::PC_ContentPhantomAdd, Pins::OutPhantom);
	}
	// DoN
	else if (auto* DoNImpl = Cast<UNConditionDoN>(ConditionBlock->GetImplementation()))
	{
		CreateOutputPin(UNStoryGraphSchema::PC_Exec, Pins::OutDefault, TEXT("Continue"));
		CreateOutputPin(UNStoryGraphSchema::PC_Exec, Pins::BranchFalse, TEXT("Completed"));
	}
    // Iterate
    else if (auto* SeqImpl = Cast<UNConditionIterate>(ConditionBlock->GetImplementation()))
    {
        int32 LastOption = ConditionBlock->GetLastOutputPinIdx();

        for (int32 i = 0; i <= LastOption; ++i)
            CreateOutputPin(UNStoryGraphSchema::PC_CustomExec, FString::Printf(TEXT("case_%d"), ++DetailIndex));

        CreateOutputPin(UNStoryGraphSchema::PC_PhantomAdd, Pins::OutPhantom);
    }
	// Random
	else if (auto* RandImpl = Cast<UNConditionRandom>(ConditionBlock->GetImplementation()))
	{
        int32 LastOption = ConditionBlock->GetLastOutputPinIdx();

        for (int32 i = 0; i <= LastOption; ++i)
            CreateOutputPin(UNStoryGraphSchema::PC_CustomExec, FString::Printf(TEXT("case_%d"), ++DetailIndex));

        CreateOutputPin(UNStoryGraphSchema::PC_PhantomAdd, Pins::OutPhantom);
	}
}

void UNStoryGraphNode_Condition::SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const
{
    auto* BlockISave = Cast<UNStoryBlock_Condition>(BlockToSave);

    FString Type = BlockISave->GetImplementation()->GetClass()->GetName();
    Type.RemoveFromStart("NCondition");
    JSONMeta.SetStringField(NSID::Node::Condition::MODE, Type);

    if (auto* BranchImpl = Cast<UNConditionBranch>(BlockISave->GetImplementation()))
    {
        SaveToJSONMeta_Branch(BranchImpl, JSONMeta);
    }
    else if (auto* SwitchImpl = Cast<UNConditionSwitch>(BlockISave->GetImplementation()))
    {
        TArray<TSharedPtr<FJsonValue>> CasesJSONArray;
        for (auto&& Case : SwitchImpl->GetCases())
            CasesJSONArray.Add(MakeShareable(new FJsonValueString(Case)));

        JSONMeta.SetArrayField(NSID::Node::Condition::CASES, CasesJSONArray);
    }
    else if (auto* RandomImpl = Cast<UNConditionRandom>(BlockISave->GetImplementation()))
    {
    }
    else if (auto* DoNImpl = Cast<UNConditionDoN>(BlockISave->GetImplementation()))
    {
        JSONMeta.SetNumberField(NSID::Node::Condition::PASSES, DoNImpl->GetNumPasses());
    }
    else if (auto* SeqImpl = Cast<UNConditionIterate>(BlockISave->GetImplementation()))
    {
    }
}

void UNStoryGraphNode_Condition::LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const
{
    auto* BlockILoad = Cast<UNStoryBlock_Condition>(BlockToLoad);

    FString ConditionMode = MetaObj->GetStringField(NSID::Node::Condition::MODE);
    UClass* ConditionClass = FindObject<UClass>(ANY_PACKAGE, *("NCondition" + ConditionMode));
    BlockILoad->SetConditionClass(ConditionClass);
    if (ConditionClass == UNConditionBranch::StaticClass())
    {
        LoadBlockMetadataFromJSON_Branch(Cast<UNConditionBranch>(BlockILoad->GetImplementation()), MetaObj);
    }
    else if (ConditionClass == UNConditionSwitch::StaticClass())
    {
        auto CasesArray = MetaObj->GetArrayField(NSID::Node::Condition::CASES);
        for (auto&& Case : CasesArray)
            Cast<UNConditionSwitch>(BlockILoad->GetImplementation())->AddCase(Case->AsString());
    }
    else if (ConditionClass == UNConditionRandom::StaticClass())
    {
    }
    else if (ConditionClass == UNConditionDoN::StaticClass())
    {
        Cast<UNConditionDoN>(BlockILoad->GetImplementation())->SetNumPasses(MetaObj->GetNumberField(NSID::Node::Condition::PASSES));
    }
    else if (ConditionClass == UNConditionIterate::StaticClass())
    {
    }
}

void UNStoryGraphNode_Condition::SaveToJSONMeta_Branch(UNConditionBranch* BranchToSave, class FJsonObject& JSONMeta) const
{
    static UEnum* const JunctionEnum = FindObjectChecked<UEnum>(ANY_PACKAGE, TEXT("ENBranchJunctionOp"));
    static UEnum* const CompareEnum = FindObjectChecked<UEnum>(ANY_PACKAGE, TEXT("ENBranchCompareOp"));

    TArray<TSharedPtr<FJsonValue>> CasesJSONArray;
    for (auto* Case : BranchToSave->GetCases())
    {
        TSharedPtr<FJsonObject> CaseJSON = MakeShareable(new FJsonObject);
        CaseJSON->SetStringField(NSID::Node::Condition::CASE_NAME, Case->GetDisplayName());

        // Rules
        TArray<TSharedPtr<FJsonValue>> RulesJSONArray;
        for (auto* Rule : Case->GetRules())
        {
            TSharedPtr<FJsonObject> RuleJSON = MakeShareable(new FJsonObject);

            RuleJSON->SetNumberField(NSID::Node::Condition::CHECKED_FACT, Rule->CheckedFactIdx);
            RuleJSON->SetStringField(NSID::Node::Condition::COMPARE, CompareEnum->GetNameStringByValue(int64(Rule->CompareOp)));

            if (Rule->bHasFactRequirement)
                RuleJSON->SetStringField(NSID::Node::Condition::VALUE, Rule->RequirementFact.GetAssetName());
            else
                RuleJSON->SetStringField(NSID::Node::Condition::VALUE, Rule->RequirementValue);

            RulesJSONArray.Push(MakeShareable(new FJsonValueObject(RuleJSON)));
        }

        CaseJSON->SetArrayField(NSID::Node::Condition::RULES, RulesJSONArray);

        // Junction Ops
        TArray<TSharedPtr<FJsonValue>> JunctionOperatorsJSONArray;
        for (auto&& Op : Case->GetJunctionOps())
            JunctionOperatorsJSONArray.Push(MakeShareable(new FJsonValueString(JunctionEnum->GetNameStringByValue(int64(Op)))));

        CaseJSON->SetArrayField(NSID::Node::Condition::JUNCTION, JunctionOperatorsJSONArray);

        CasesJSONArray.Push(MakeShareable(new FJsonValueObject(CaseJSON)));
    }

    JSONMeta.SetArrayField(NSID::Node::Condition::CASES, CasesJSONArray);
}

void UNStoryGraphNode_Condition::LoadBlockMetadataFromJSON_Branch(UNConditionBranch* Branch, TSharedPtr<FJsonObject> MetaObj) const
{
    static UEnum* const JunctionEnum = FindObjectChecked<UEnum>(ANY_PACKAGE, TEXT("ENBranchJunctionOp"));
    static UEnum* const CompareEnum = FindObjectChecked<UEnum>(ANY_PACKAGE, TEXT("ENBranchCompareOp"));

    // Cases
    auto CasesArray = MetaObj->GetArrayField(NSID::Node::Condition::CASES);
    for (int32 CaseIdx = 0; CaseIdx < CasesArray.Num(); ++CaseIdx)
    {
        if (CaseIdx > 0)
            Branch->AddCase();

        auto* Case = Branch->GetCases().Last();
        Case->SetDisplayName(CasesArray[CaseIdx]->AsObject()->GetStringField(NSID::Node::Condition::CASE_NAME));

        // Rules
        auto RulesArray = CasesArray[CaseIdx]->AsObject()->GetArrayField(NSID::Node::Condition::RULES);
        for (int32 RuleIdx = 0; RuleIdx < RulesArray.Num(); ++RuleIdx)
        {
            if (RuleIdx > 0)
                Case->AddRule();

            auto* Rule = Case->GetRules().Last();

            Rule->CheckedFactIdx = RulesArray[RuleIdx]->AsObject()->GetNumberField(NSID::Node::Condition::CHECKED_FACT);
            Rule->CompareOp = static_cast<ENBranchCompareOp>(CompareEnum->GetValueByNameString(RulesArray[RuleIdx]->AsObject()->GetStringField(NSID::Node::Condition::COMPARE)));
            Rule->RequirementValue = RulesArray[RuleIdx]->AsObject()->GetStringField(NSID::Node::Condition::VALUE);
            if (auto* Fact = FindAssetByName<UNFact>(*Rule->RequirementValue))
            {
                Rule->RequirementFact = Fact;
                Rule->RequirementValue.Empty();
            }
        }

        // Junction Ops
        auto JunctionOpsArray = CasesArray[CaseIdx]->AsObject()->GetArrayField(NSID::Node::Condition::JUNCTION);
        for (int32 i = 0; i < JunctionOpsArray.Num(); ++i)
            Case->SetJunctionOperator(i, static_cast<ENBranchJunctionOp>(JunctionEnum->GetValueByNameString(JunctionOpsArray[i]->AsString())));
    }
}

void UNStoryGraphNode_Condition::HandleExternalPropertyChange(const FPropertyChangedEvent& PropertyChangedEvent, FProperty* PropertyThatChanged)
{
    auto* ConditionBlock = Cast<UNStoryBlock_Condition>(GetBlock());
    auto* BranchImpl = Cast<UNConditionBranch>(ConditionBlock->GetImplementation());
    if (!BranchImpl)
        return;

    for (auto* Case : BranchImpl->GetCases())
        Case->Details_FixupRulesAndJunctions();
}

void UNBranchNodeFactData::OnAddCase()
{
    Modify();
    CheckedFacts.Push({});
    OnAddRule(CheckedFacts.Num()-1);
    // UpdateBlock() called in OnAddRule
}

void UNBranchNodeFactData::OnRemoveCase(int32 CaseIdx)
{
    Modify();
    CheckedFacts.RemoveAt(CaseIdx);
    UpdateBlock();
}

void UNBranchNodeFactData::OnAddRule(int32 CaseIdx)
{
    Modify();
    (*CheckedFacts[CaseIdx]).Push(nullptr);
    UpdateBlock();
}

void UNBranchNodeFactData::OnRemoveRule(int32 CaseIdx, int32 RuleIdx)
{
    Modify();
    (*CheckedFacts[CaseIdx]).RemoveAt(RuleIdx);
    UpdateBlock();
}

void UNBranchNodeFactData::SetFact(int32 CaseIdx, int32 RuleIdx, UNFact* Fact)
{
    Modify();
    (*CheckedFacts[CaseIdx])[RuleIdx] = Fact;

    auto* Block = Cast<UNStoryBlock_Condition>(Cast<UNStoryGraphNode>(GetOuter())->GetBlock());
    auto* Branch = Cast<UNConditionBranch>(Block->GetImplementation());
    auto* Rule = Branch->GetCases()[CaseIdx]->GetRules()[RuleIdx];

    if (Fact)
        SetAssetInBlock(Block, Fact, Rule->CheckedFactIdx);
    else
        Block->ResetAsset(UNFact::StaticClass(), Rule->CheckedFactIdx);
}

void UNBranchNodeFactData::UpdateBlock()
{
    auto* Block = Cast<UNStoryBlock_Condition>(Cast<UNStoryGraphNode>(GetOuter())->GetBlock());
    auto* Branch = Cast<UNConditionBranch>(Block->GetImplementation());
    Block->ClearAllAssets();

    int32 FactIdx = 0;
    for (int32 CaseIdx = 0; CaseIdx < Branch->GetCases().Num(); ++CaseIdx)
    {
        auto* Case = Branch->GetCases()[CaseIdx];
        for (int32 RuleIdx = 0; RuleIdx < Case->GetRules().Num(); ++RuleIdx)
        {
            if ((*CheckedFacts[CaseIdx])[RuleIdx])
                SetAssetInBlock(Block, (*CheckedFacts[CaseIdx])[RuleIdx], FactIdx);
            else
                Block->ResetAsset(UNFact::StaticClass(), FactIdx);

            Case->SetCheckedFactIdx(RuleIdx, FactIdx++);
        }
    }
}