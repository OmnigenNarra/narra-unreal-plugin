#pragma once

#include "CoreTypes.h"
#include "UObject/SoftObjectPath.h"
#include "NarraVersion.h"
#include "StoryBlock.generated.h"

USTRUCT()
struct FAssetRefs
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, DisplayName = "List", Category = "Narra")
    TArray<FSoftObjectPath> Refs;
};

inline FArchive& operator<<(FArchive& Ar, FAssetRefs& Refs)
{
    Ar << Refs.Refs;
    return Ar;
}

USTRUCT()
struct UNREALNARRA_API FNStoryBlockLink
{
	GENERATED_BODY()

    FNStoryBlockLink();
	FNStoryBlockLink(class UNStoryBlock* b, int32 p, int32 lp);

	UPROPERTY()
	FSoftObjectPath LinkedBlockPath;

	// Local direction index eg. 2 means 2 in Inputs
	UPROPERTY()
	int32 PinIdx;

	UPROPERTY()
	int32 LinkedPinIdx;

	//UPROPERTY()
	int32 ValidationState;
};

inline FArchive& operator<<(FArchive& Ar, FNStoryBlockLink& Link)
{
	Ar << Link.LinkedBlockPath;
	Ar << Link.PinIdx;
	Ar << Link.LinkedPinIdx;

	return Ar;
}

// Abstract logic block.
UCLASS(BlueprintType, Abstract, EditInlineNew)
class UNREALNARRA_API UNStoryBlock : public UObject
{
	GENERATED_BODY()

public:
	UNStoryBlock();

	// Begin runtime section.

	////////////////////////////////////////////////////////////////
	// LOGIC ORDER:												  //
	// Activate -> Complete -> Activate Out Links -> PostComplete //
	////////////////////////////////////////////////////////////////

	// Called on Story start.
    virtual void Initialize() const;

	// Called on entering this block.
	virtual void Activate() const;

	// Should this block be completed instantly upon activation?
	virtual bool IsBlocking() const { return false; }

	// Used to discard group-scoped blocs, like side actions.
	virtual void Deactivate() const;

    // Used to immediately stop all activities performed by the block. Used in LoadGame.
    virtual void Terminate() const { Deactivate(); }

    // Used in save / load game
    virtual void SaveLoadInnerState(FArchive& Ar) const;

    // Controls for components.
    void ActivateComponents() const;

    // End runtime section.

    virtual void Serialize(FArchive& Ar) override;

#if WITH_EDITOR
	// Begin UObject Interface.
	virtual FString GetDesc() override { return TEXT("Override GetDesc in the block class!"); }
    virtual void PreSave(const class ITargetPlatform* TargetPlatform) override;
    virtual bool Modify(bool bAlwaysMarkDirty = true);
	// End UObject Interface.

	static void AddReferencedObjects(UObject* InThis, FReferenceCollector& Collector);

    virtual FString GetComponentTranscript() const;
	virtual void SetAsset(const FAssetData& Asset, int32 Idx = 0);
	void ResetAsset(UClass* AssetClass, int32 Idx = 0);
    void ClearAllAssets();
	void SetEditorLocation(const FIntPoint& Location);
    void SetEditorName(const FString& Name, bool bModify = true);
	void SetEditorDescription(const FString& Desc);
	void RemoveLinksTo(UNStoryBlock* LinkedBlock);
    void RemoveInLink(int32 Idx, int32 LinkedPinIdx = -1);
    void RemoveOutLink(int32 Idx, int32 LinkedPinIdx = -1);
	void ClearLinks();
	void AddComponent(UNStoryBlock* Block, int32 Idx = -1);
	void RemoveComponent(int32 Idx);
	void MoveComponent(int32 Idx, int32 NewIdx);
	
	// Breakpoints -------------------------------------------------- 
	enum class ENBreakpointState
	{
		None = 0,
		Enabled = 1,
		Disabled = 2,
		//Invalid = 3
	};

	bool IsCurrentDebugBlock() { return CurrentDebugBlock;}
	void SetCurrentDebugBlock(bool currentDebugBlock) const { CurrentDebugBlock = currentDebugBlock; }
		
	ENBreakpointState GetBreakpointStatus() const { return BreakpointStatus; }
	void SetBreakPointStatus(ENBreakpointState status) { BreakpointStatus = status; }

    // Data
protected:
#if WITH_EDITORONLY_DATA
    UPROPERTY()
        FIntPoint EditorLocation;

    UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "Description", Meta = (DisplayAfter = "Name"))
        FString EditorDescription;

    ENBreakpointState BreakpointStatus = ENBreakpointState::None;
#endif // WITH_EDITORONLY_DATA

public:
    const FIntPoint& GetEditorLocation() const { return EditorLocation; }
    const FString& GetEditorDescription() const { return EditorDescription; }

#endif // WITH_EDITOR
    
    void SetTags(const TArray<FString>& NewTags);
    void RemoveTag(int32 Idx);
    void RemoveTag(const FString& InTag);
    void AddTag(const FString& InTag);
    void RenameTag(const FString& OldName, const FString& NewName);
    void AddTriggerTag(const FString& InTag);
    void RemoveTriggerTag(const FString& InTag);
    void SetLinks(const TArray<FNStoryBlockLink>& NewInLinks, const TArray<FNStoryBlockLink>& NewOutLinks);
	const FString& GetEditorName() const { return EditorName; }
	const TArray<FNStoryBlockLink>& GetInLinks() const { return InLinks; }
	const TArray<FNStoryBlockLink>& GetOutLinks() const { return OutLinks; }
	const auto& GetAssetRefs() const { return AssetRefs; }
	const auto& GetTags() const { return Tags; }
	const auto& GetTriggerTags() const { return TriggerTags; }
	const auto& GetComponents() const { return Components; }
	bool HasLinkTo(UNStoryBlock* LinkedBlock) const;

	// Helpers
	class UNStory* GetStory() const;
    void RegisterAssetType(UClass* AssetClass);
    void ClearComponentStory() const;
    int32 GetLastOutputPinIdx() const;
    FString GetCleanClassName() const;
    bool IsActive() const;
    bool IsCompleted() const;
    UClass* CanInsertAsset(UClass* AssetClass) const;

	UFUNCTION()
	void OnReactionDialogueEnded(const FString& Label);

    mutable int32 CurrentActiveComponentIdx;

protected:
    // Called on fulfilling all inner requirements for this block.
    virtual void Complete() const;

	// Decides which out links will be activated.
	virtual bool ShouldActivateOutLink(const FNStoryBlockLink&) const { return true; };

	// Called after this node has been completed and all related cleanup performed.
	virtual void PostComplete() const {};

    // Called after block is completed
    void ActivateOutLinks() const;

	UFUNCTION()
		void CompleteComponents(const FString& Unused);

    //////////////////////////////////////////////////////////
    // Data
    //////////////////////////////////////////////////////////
    UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "Name")
        FString EditorName;

	UPROPERTY(VisibleAnywhere, Category = "Narra", DisplayName = "Components", Meta = (DisplayAfter = "Description"))
		TArray<UNStoryBlock*> Components;

	UPROPERTY()
		TArray<FNStoryBlockLink> InLinks;

	UPROPERTY()
		TArray<FNStoryBlockLink> OutLinks;

	UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "Assets", Meta = (DisplayAfter = "Description"))
		TMap<FString, FAssetRefs> AssetRefs;

	UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "Tags", Meta = (DisplayAfter = "Description"))
		TArray<FString> Tags;

	UPROPERTY(EditAnywhere, Category = "Narra", DisplayName = "Trigger Tags", Meta = (DisplayAfter = "Description"))
		TArray<FString> TriggerTags;

	// Components
	UPROPERTY(Transient)
		mutable UNStory* ComponentStory;

	UPROPERTY(Transient)
		mutable UNStoryBlock* ComponentStoryStart;

	UPROPERTY(Transient)
		mutable UNStoryBlock* ComponentStoryEnd;

	friend UNREALNARRA_API bool SetAssetInBlock(UNStoryBlock* Block, const struct FAssetData& Asset, int32 Idx);

	template<typename BlockType>
	friend const FSoftObjectPath& GetInBlockAssetPath(BlockType* Block, UClass* AssetClass, int32 Idx);

	mutable FString ReactionDialogueReachedEnd;
    mutable bool CurrentDebugBlock = false;

    // Used in load
    Narra::EVersion Version;

    friend class NGraphDebugger;
};
