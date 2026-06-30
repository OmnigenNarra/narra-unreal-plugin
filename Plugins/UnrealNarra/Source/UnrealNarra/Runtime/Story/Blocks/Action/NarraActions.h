#pragma once
#include "Runtime/Entity/NarraEntityType.h"
#include "NarraActions.generated.h"

class UNEntity;
class UNStoryBlock_Action;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnNarraActionPerformed, const TArray<UObject*>&, Assets);

UCLASS(BlueprintType, Abstract)
class UNREALNARRA_API UNActionBase : public UObject
{
    GENERATED_BODY()

public:
    // Check requirements. None by default.
    virtual bool CanPerform(const TArray<UObject*>& Assets) const { return true; };

    // Entry point. Perform logic tied to this action and complete all related active action blocks.
    void TryPerform(const TArray<UObject*>& Assets) const;

    // Use with caution.
    void ForcePerform(const TArray<UObject*>& Assets) const;

    // Perform logic tied to this action. None by default.
    virtual void Implementation(const TArray<UObject*>& Assets) const {}

    // Perform post user implementation.
    virtual void TryExecuteActionInterface(const TArray<UObject*>& Assets) const;

    // Check for pre-complete
    virtual bool IsAlreadyPerformed(const TArray<UObject*>& Assets) const { return false; }

    /////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Data
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Info about this action
    struct Params
    {
        Params(const FString& InLabel, UClass* InAssetClass, TSet<TSubclassOf<UNEntityType>> InEntityTypes = TSet<TSubclassOf<UNEntityType>>(), bool InMandatory = true)
            : Label(InLabel)
            , AssetClass(InAssetClass)
            , EntityTypes(InEntityTypes)
            , bMandatory(InMandatory)
        {}

        FString Label;
        UClass* AssetClass;
        TSet<TSubclassOf<UNEntityType>> EntityTypes;
        bool bMandatory;
    };

    // Each array element is a field.
    TArray<Params> ParamsMap;

    // Blocks awaiting this action.fgj
    FOnNarraActionPerformed OnActionPerformed;

protected:
    // Add action requirement
    void RegisterParam(const FString& InLabel, UClass* AssetClass, TSet<TSubclassOf<UNEntityType>> EntityTypes = TSet<TSubclassOf<UNEntityType>>(), bool InMandatory = true);

    static FString ActionInterfaceFunctionPrefixName;
};

UCLASS(BlueprintType)
class UNREALNARRA_API UNAction_Interact : public UNActionBase
{
    GENERATED_BODY()

public:
    UNAction_Interact();
};

UCLASS(BlueprintType)
class UNREALNARRA_API UNAction_Collect : public UNActionBase
{
    GENERATED_BODY()

public:
    UNAction_Collect();
    virtual bool CanPerform(const TArray<UObject*>& Assets) const override;
};

UCLASS(BlueprintType)
class UNREALNARRA_API UNAction_Destroy : public UNActionBase
{
    GENERATED_BODY()

public:
    UNAction_Destroy();
    virtual void Implementation(const TArray<UObject*>& Assets) const override;
};

UCLASS(BlueprintType)
class UNREALNARRA_API UNAction_Open : public UNActionBase
{
    GENERATED_BODY()

public:
    UNAction_Open();
    virtual bool CanPerform(const TArray<UObject*>& Assets) const override;
    virtual void Implementation(const TArray<UObject*>& Assets) const override;
};

UCLASS(BlueprintType)
class UNREALNARRA_API UNAction_Close : public UNActionBase
{
    GENERATED_BODY()

public:
    UNAction_Close();
    virtual bool CanPerform(const TArray<UObject*>& Assets) const override;
    virtual void Implementation(const TArray<UObject*>& Assets) const override;
};

UCLASS(BlueprintType)
class UNREALNARRA_API UNAction_Experience : public UNActionBase
{
    GENERATED_BODY()

public:
    UNAction_Experience();
};

UCLASS(BlueprintType)
class UNREALNARRA_API UNAction_Move : public UNActionBase
{
    GENERATED_BODY()

public:
    UNAction_Move();
};

UCLASS(BlueprintType)
class UNREALNARRA_API UNAction_Approach : public UNActionBase
{
    GENERATED_BODY()

public:
    UNAction_Approach();
};

UCLASS(BlueprintType)
class UNREALNARRA_API UNAction_Reach : public UNActionBase
{
    GENERATED_BODY()

public:
    UNAction_Reach();
    virtual void Implementation(const TArray<UObject*>& Assets) const override;
    virtual bool IsAlreadyPerformed(const TArray<UObject*>& Assets) const override;
};

UCLASS(BlueprintType)
class UNREALNARRA_API UNAction_Receive : public UNActionBase
{
    GENERATED_BODY()

public:
    UNAction_Receive();
    virtual void Implementation(const TArray<UObject*>& Assets) const override;
};

UCLASS(BlueprintType)
class UNREALNARRA_API UNAction_Transform : public UNActionBase
{
    GENERATED_BODY()

public:
    UNAction_Transform();
    virtual void Implementation(const TArray<UObject*>& Assets) const override;
};

TArray<UNEntity*> GetCurrentInteractiveEntities(TSubclassOf<UNActionBase> ActionType);