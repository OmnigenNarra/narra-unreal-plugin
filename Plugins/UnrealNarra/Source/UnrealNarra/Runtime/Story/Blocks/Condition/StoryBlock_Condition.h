#pragma once
#include "../StoryBlock.h"
#include "StoryBlock_Condition.generated.h"

UENUM()
enum class ENBranchCompareOp
{
    Exists,
    Equals,
    Contains,
    IsLess,
    IsLessOrEqual,
    IsGreaterOrEqual,
    IsGreater
};

UENUM()
enum class ENBranchJunctionOp
{
    AND,
    NAND,
    OR,
    NOR,
    XOR,
    NXOR
};

UCLASS()
class UNREALNARRA_API UNBranchRule : public UObject
{
    GENERATED_BODY()

public:
    virtual void Serialize(FArchive& Ar) override;

    bool Evaluate() const;

    UPROPERTY(VisibleAnywhere, DisplayName = "Fact Index", Category = "Narra")
        int32 CheckedFactIdx;

    UPROPERTY(VisibleAnywhere, DisplayName = "Compare Op", Category = "Narra")
        ENBranchCompareOp CompareOp = ENBranchCompareOp::Equals;

    UPROPERTY(VisibleAnywhere, DisplayName = "Compare vs Fact", Category = "Narra")
        bool bHasFactRequirement = false;

    // One of the following must be present
    UPROPERTY(VisibleAnywhere, DisplayName = "Vs Fact", Category = "Narra")
        TSoftObjectPtr<class UNFact> RequirementFact;

    UPROPERTY(VisibleAnywhere, DisplayName = "Vs Value", Category = "Narra")
        FString RequirementValue;

    // Used in load
    Narra::EVersion Version;
};

UCLASS()
class UNREALNARRA_API UNBranchCase : public UObject
{
    GENERATED_BODY()

public:
    UNBranchCase();

    virtual void Serialize(FArchive& Ar) override;

    bool Evaluate() const;
    const TArray<UNBranchRule*>& GetRules() const { return Rules; }
    const TArray<ENBranchJunctionOp>& GetJunctionOps() const { return JunctionOps; }
    const FString& GetDisplayName() const { return DisplayName; }

#if WITH_EDITOR
    void AddRule();
    void SetJunctionOperator(int32 Idx, ENBranchJunctionOp NewBooleanOperator);
    void SetCheckedFactIdx(int32 Idx, int32 FactIdx);
    void SetCompareOperator(int32 Idx, ENBranchCompareOp NewCompareOperator);
    void SetRuleRequiredValue(int32 Idx, const FString& NewRequirementValue);
    void RemoveRule(int32 Idx);
    void SetDisplayName(const FString& NewName);

    // TODO: Move Junctions to Rules
    void Details_FixupRulesAndJunctions();
#endif

protected:
    UPROPERTY(VisibleAnywhere, DisplayName = "Name", Category = "Narra")
        FString DisplayName;

    UPROPERTY(VisibleAnywhere, Instanced, DisplayName = "Rules", Category = "Narra")
        TArray<UNBranchRule*> Rules;

    UPROPERTY(VisibleAnywhere, DisplayName = "Junction Ops", Category = "Narra")
        TArray<ENBranchJunctionOp> JunctionOps;

    // Used in load
    Narra::EVersion Version;
};

UCLASS()
class UNREALNARRA_API UNConditionBase : public UObject
{
	GENERATED_BODY()

public:
	virtual int32 Evaluate() const { return -1; }
    virtual void Serialize(FArchive& Ar) override;
    virtual void SaveLoadInnerState(FArchive& Ar) const {};

protected:
    // Used in load
    Narra::EVersion Version;
};

UCLASS()
class UNREALNARRA_API UNConditionBranch : public UNConditionBase
{
	GENERATED_BODY()

public:
	UNConditionBranch();
    virtual void Serialize(FArchive& Ar) override;

	virtual int32 Evaluate() const override;
	const auto& GetCases() const { return Cases; }

#if WITH_EDITOR
	void AddCase();
	void RemoveCase(int32 Idx);
#endif

protected:
	UPROPERTY(VisibleAnywhere, Instanced, DisplayName = "Cases", Category = "Narra")
	TArray<UNBranchCase*> Cases;
};

UCLASS()
class UNREALNARRA_API UNConditionSwitch : public UNConditionBase
{
	GENERATED_BODY()

public:
    virtual void Serialize(FArchive& Ar) override;

	virtual int32 Evaluate() const override;
	const auto& GetCases() const { return Cases; }

#if WITH_EDITOR
	void AddCase(const FString& Label = FString());
	void SetCase(int32 Idx, const FString& Case);
	void RemoveCase(int32 Idx);
#endif

protected:
	UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "Cases")
	TArray<FString> Cases;
};

UCLASS()
class UNREALNARRA_API UNConditionRandom : public UNConditionBase
{
	GENERATED_BODY()

public:
	virtual int32 Evaluate() const override;
};

UCLASS()
class UNREALNARRA_API UNConditionIterate : public UNConditionBase
{
    GENERATED_BODY()

public:
    virtual int32 Evaluate() const override;
    virtual void SaveLoadInnerState(FArchive& Ar) const { Ar << CurrentPass; };

    // Runtime var
    mutable int32 CurrentPass;
};

UCLASS()
class UNREALNARRA_API UNConditionDoN : public UNConditionIterate
{
	GENERATED_BODY()

public:
    virtual void Serialize(FArchive& Ar) override;

	virtual int32 Evaluate() const override;
	const auto& GetNumPasses() const { return NumPasses; }

#if WITH_EDITOR
	void SetNumPasses(int32 InNumPasses);
#endif

protected:
	UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "Passes")
	int32 NumPasses = 1;
};

UCLASS(BlueprintType)
class UNREALNARRA_API UNStoryBlock_Condition : public UNStoryBlock
{
	GENERATED_BODY()

public:
	UNStoryBlock_Condition();

	virtual void Initialize() const override;
	virtual void Activate() const override;
	virtual void Complete() const override;
	virtual bool ShouldActivateOutLink(const FNStoryBlockLink& Link) const override;
	//virtual void PostLoad() override;

	// Begin UObject Interface.
	FString GetDesc() override { return TEXT("Condition node desc"); };
    virtual void Serialize(FArchive& Ar) override;
    // End UObject Interface

	UNConditionBase* GetImplementation() const { return CurrentImplementation; }

    virtual void SaveLoadInnerState(FArchive& Ar) const override;

#if WITH_EDITOR
	void SetConditionClass(UClass* NewClass);
#endif

protected:
	int32 GetOutPinsNum() const;

	UPROPERTY(VisibleAnywhere, Instanced, Category = "Narra")
	UNConditionBase* CurrentImplementation = nullptr;

	mutable int32 PinToActivate;
};
