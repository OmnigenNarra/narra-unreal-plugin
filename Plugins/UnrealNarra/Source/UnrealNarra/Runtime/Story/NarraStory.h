// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "INarraModule.h"
#include "Blocks/StoryBlock.h"
#include "Helpers/StoryHelper.h"
#include "NarraVersion.h"
#include "NarraStory.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStoryCompleted, const FString&, EndLabel);
DECLARE_DYNAMIC_DELEGATE_OneParam(FOnStoryCompletedAssignableEvent, const FString&, EndLabel);

UCLASS(BlueprintType)
class UNREALNARRA_API UNStory : public UDataAsset
{
	GENERATED_BODY()
	
public:
    // Prevents blocks from ticking. 
    // PIE pause / resume uses this.
    static bool bHoldExec;

	UNStory();
    virtual bool Modify(bool bAlwaysMarkDirty = true) override;
    virtual void Serialize(FArchive& Ar) override;

    void PrepareLaunch();

    const TArray<UNStoryBlock*>& GetBlocks() const;
    const auto& GetHelpers() const { return Helpers; }
    const auto& GetTagActivatedBlocks() const { return TagActivatedBlocks; }

	UNStoryBlock* CreateBlock(TSubclassOf<UNStoryBlock> NodeBlock, FName Name = NAME_None);
	void AddBlock(UNStoryBlock* BlockToAdd);
	void RemoveBlock(UNStoryBlock* NodeBlock);

    UNStoryHelper* CreateHelper(TSubclassOf<UNStoryHelper> HelperClass, FName Name = NAME_None);
    void AddHelper(UNStoryHelper* HelperToAdd);
    void RemoveHelper(UNStoryHelper* HelperToRemove);

    void Clear();

    // Gameplay-only, public for ease of interfacing.
    FOnStoryCompleted OnStoryCompleted;

    FString GetUri() { return Uri; };
    void SetUri(FString NewUri) { Uri = NewUri; };

    FString GetLastModTime() { return LastModTime; };
    void SetLastModTime(FString ModTime) { LastModTime = ModTime; };

    bool IsSubOf(UNStory* SuperStory, TSet<UNStory*> AlreadyChecked = {});

protected:
    UPROPERTY(VisibleAnywhere, AdvancedDisplay, EditFixedSize, Instanced, Category = "Narra")
        TArray<UNStoryBlock*> Blocks;

    UPROPERTY()
        TArray<UNStoryHelper*> Helpers;

    // Gameplay-only
    TMap<FString, TArray<UNStoryBlock*>> TagActivatedBlocks;

    UPROPERTY()
        FString Uri;

    UPROPERTY()
        FString LastModTime;

    // Used in load
    Narra::EVersion Version;
};
