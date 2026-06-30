#pragma once
#include "../StoryGraphNode.h"

#include "StoryGraphNode_Condition.generated.h"

class UNFact;
class UNConditionBranch;

UCLASS()
class UNBranchNodeData : public UObject
{
    GENERATED_BODY()
};

USTRUCT()
struct FNFactArrayWrapper
{
    GENERATED_BODY()

public:
    UPROPERTY()
    TArray<UNFact*> Facts;
    TArray<UNFact*>& operator*() { return Facts; };
};

inline FArchive& operator<<(FArchive& Ar, FNFactArrayWrapper& FAW)
{
    Ar << FAW.Facts;
    return Ar;
}

UCLASS()
class UNBranchNodeFactData : public UNBranchNodeData
{
    GENERATED_BODY()

public:
    void OnAddCase();
    void OnRemoveCase(int32 CaseIdx);
    void OnAddRule(int32 CaseIdx);
    void OnRemoveRule(int32 CaseIdx, int32 RuleIdx);
    void SetFact(int32 CaseIdx, int32 RuleIdx, UNFact* Fact);
    void UpdateBlock();

    UPROPERTY()
    TArray<FNFactArrayWrapper> CheckedFacts;
};

namespace NSID
{
    namespace Node
    {
        namespace Condition
        {
            const FString MODE = "Mode";

            // Branch
            const FString CASE_NAME = "Name";
            const FString RULES = "Rules";
            const FString CHECKED_FACT = "Fact";
            const FString VALUE = "Value";
            const FString JUNCTION = "Junction";
            const FString COMPARE = "Compare";

            // Switch
            const FString CASES = "Cases";

            // DoN
            const FString PASSES = "Passes";
        }
    }
}

UCLASS()
class UNStoryGraphNode_Condition : public UNStoryGraphNode
{
	GENERATED_BODY()

public:
    virtual FString GetDesc() override { return TEXT("Produces many separate case-based threads"); }
    virtual FLinearColor GetNodeTitleColor() const override;
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;
    virtual UEdGraphPin* CreateCustomPin(EEdGraphPinDirection Dir, const FString& DisplayName = FString(), const FCreatePinParams& PinParams = FCreatePinParams()) override;
    virtual void OnRemoveCustomPin(UEdGraphPin* PinAboutToBeRemoved) override;
    virtual bool InvertHeaderTextColor() const { return true; }

    virtual bool CanConvertToComponent() const override { return false; }
    virtual bool CanHaveComponents() const override { return false; }
    virtual void PostInitialize() override;
	virtual void ReconstructNode() override;
	virtual void CreateDefaultOutputPins() override;
    virtual void SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const override;
    virtual void LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const override;
    void SaveToJSONMeta_Branch(UNConditionBranch* BranchToSave, class FJsonObject& JSONMeta) const;
    void LoadBlockMetadataFromJSON_Branch(UNConditionBranch* Branch, TSharedPtr<FJsonObject> MetaObj) const;
    virtual void HandleExternalPropertyChange(const FPropertyChangedEvent& PropertyChangedEvent, class FProperty* PropertyThatChanged) override;

    template<typename T> 
    T* CreateAdditionalData()
    {
        if (AdditionalData)
            AdditionalData->ConditionalBeginDestroy();

        static int32 DetailIdx = 0;
        FName NewName = *FString::Printf(TEXT("BranchNodeData%d"), ++DetailIdx);
        AdditionalData = NewObject<T>(this, NewName, RF_Transactional);
        return Cast<T>(AdditionalData);
    }

    UPROPERTY()
    UNBranchNodeData* AdditionalData;
};