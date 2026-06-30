#include "StoryBlock.h"
#include "NarraPCH.h"
#include "Runtime/Story/NarraStory.h"
#include "EngineUtils.h"
#include "Runtime/Narra.h"
#include "Start/StoryBlock_Start.h"
#include "End/StoryBlock_End.h"

void UNStoryBlock::Activate() const
{
    UE_LOG(LogNarra, Log, TEXT("[%s:%s] [Activate]"), *GetCleanClassName(), *EditorName);
    
    if (!IsBlocking())
    {
#if WITH_EDITOR
        if (GetBreakpointStatus() == ENBreakpointState::Enabled)
            return;
#endif
        Complete();
    }
}

void UNStoryBlock::Deactivate() const
{
    UE_LOG(LogNarra, Log, TEXT("[%s:%s] [Deactivate]"), *GetCleanClassName(), *EditorName);
    if (ComponentStory)
        ClearComponentStory();
}

void UNStoryBlock::SaveLoadInnerState(FArchive& Ar) const
{
    if (ComponentStory)
    {
        for (int32 i = 0; i < Components.Num(); ++i)
        {
            if (FNarra::GetInstance()->GetActiveStoryData().Contains(ComponentStory) 
                && FNarra::GetInstance()->GetActiveStoryData()[ComponentStory].ActiveBlocks.Contains(Components[i]))
            {
                CurrentActiveComponentIdx = i;
                break;
            }
        }
    }

    Ar << CurrentActiveComponentIdx;
}

void UNStoryBlock::Complete() const
{
    if (Components.Num() && !ComponentStory)
    {
        UE_LOG(LogNarra, Log, TEXT("[%s:%s] [Launch Components]"), *GetCleanClassName(), *EditorName);
        return ActivateComponents();
    }
    else
    {
        UE_LOG(LogNarra, Log, TEXT("[%s:%s] [Complete]"), *GetCleanClassName(), *EditorName);
        ClearComponentStory();
    }

	auto* Narra = FNarra::GetInstance();
    if (!Narra->TryMarkBlockAsCompleted(this))
        return;

	ActivateOutLinks();
    PostComplete();
}

void UNStoryBlock::ActivateOutLinks() const
{
	auto* Narra = FNarra::GetInstance();

	// Gather activated out links.
	TArray<const FNStoryBlockLink*> ReadyLinks;

	for (auto&& Link : OutLinks)
		if (ShouldActivateOutLink(Link))
			ReadyLinks.Push(&Link);

	for (auto* Link : ReadyLinks)
	{
		auto* LinkedBlock = GetObjectFromPath<UNStoryBlock>(Link->LinkedBlockPath);

		// Get all required blocks for this linked block's pin to activate
		TArray<UNStoryBlock*> RequiredBlocks;
		for (auto&& BackLink : LinkedBlock->GetInLinks())
			if (Link->LinkedPinIdx == BackLink.PinIdx)
				RequiredBlocks.Push(GetObjectFromPath<UNStoryBlock>(BackLink.LinkedBlockPath));

		// Check if all required blocks are ready
		bool AllReady = true;
		for (auto* RequiredBlock : RequiredBlocks)
		{
			if (!Narra->GetActiveStoryData().Contains(GetStory()) || !Narra->GetActiveStoryData()[GetStory()].CompletedBlocks.Contains(RequiredBlock))
			{
				AllReady = false;
				break;
			}
		}

		// Activate the block
		if (AllReady && Narra->TryMarkBlockAsActive(LinkedBlock))
			LinkedBlock->Activate();
	}
}

void UNStoryBlock::ActivateComponents() const
{
	if (!Components.Num())
		return;

	// Create temporary wrapper story.
	ComponentStory = NewObject<UNStory>(GetStory(), UNStory::StaticClass(), NAME_None, EObjectFlags::RF_Transient);

	// Add Start and End.
	ComponentStoryStart = NewObject<UNStoryBlock_Start>(ComponentStory, UNStoryBlock_Start::StaticClass(), NAME_None, EObjectFlags::RF_Transient);
	ComponentStoryEnd = NewObject<UNStoryBlock_End>(ComponentStory, UNStoryBlock_End::StaticClass(), NAME_None, EObjectFlags::RF_Transient);

#if WITH_EDITOR
    ComponentStoryStart->SetEditorName(FString::Printf(TEXT("%s components begin"), *GetEditorName()));
    ComponentStoryEnd->SetEditorName(FString::Printf(TEXT("%s components end"), *GetEditorName()));
#endif

	ComponentStory->AddBlock(ComponentStoryStart);
	ComponentStory->AddBlock(ComponentStoryEnd);

    int32 FirstComponentIdx = FMath::Clamp(CurrentActiveComponentIdx, 0, INT_MAX);
	ComponentStoryStart->SetLinks({}, { FNStoryBlockLink(Components[FirstComponentIdx], 0, 0) });
	Components.Last()->SetLinks({}, { FNStoryBlockLink(ComponentStoryEnd, 0, 0) });

	// Setup components.
	for (int32 i = FirstComponentIdx; i < Components.Num(); ++i)
	{
		ComponentStory->AddBlock(Components[i]);

		if (i < Components.Num() - 1)
			Components[i]->SetLinks({}, { FNStoryBlockLink(Components[i + 1], 0, 0) });
	}

	ComponentStory->OnStoryCompleted.AddUniqueDynamic(this, &UNStoryBlock::CompleteComponents);
	FNarra::GetInstance()->StartStory(ComponentStory);
}

FString UNStoryBlock::GetCleanClassName() const
{
    return GetClass()->GetName().Mid(strlen("NStoryBlock_"));
}

bool UNStoryBlock::IsActive() const
{
    return FNarra::GetInstance()->GetActiveStoryData().Contains(GetStory()) 
        && FNarra::GetInstance()->GetActiveStoryData()[GetStory()].ActiveBlocks.Contains(this);
}

bool UNStoryBlock::IsCompleted() const
{
    return FNarra::GetInstance()->GetActiveStoryData().Contains(GetStory())
        && FNarra::GetInstance()->GetActiveStoryData()[GetStory()].CompletedBlocks.Contains(this);
}

UClass* UNStoryBlock::CanInsertAsset(UClass* AssetClass) const
{
    if (!AssetClass)
        return nullptr;

    for (auto RefsIt = AssetRefs.CreateConstIterator(); RefsIt; ++RefsIt)
    {
        UClass* Class = FindObject<UClass>(ANY_PACKAGE, *RefsIt.Key());
        if (UClass::FindCommonBase(AssetClass, Class) == Class)
            return Class;
    }

    return nullptr;
}

void UNStoryBlock::CompleteComponents(const FString&)
{
	Complete();
}

void UNStoryBlock::ClearComponentStory() const
{
    CurrentActiveComponentIdx = -1;

    if (!ComponentStory)
        return;

    // Make sure it's all gone.
    if (FNarra::GetInstance()->GetActiveStoryData().Contains(ComponentStory))
    {
        for (auto* Block : FNarra::GetInstance()->GetActiveStoryData()[ComponentStory].ActiveBlocks)
            Block->Deactivate();

        FNarra::GetInstance()->ActiveStoryData.Remove(ComponentStory);
    }

    ComponentStory->ConditionalBeginDestroy();
    ComponentStoryStart->ConditionalBeginDestroy();
    ComponentStoryEnd->ConditionalBeginDestroy();

    ComponentStory = nullptr;
    ComponentStoryStart = nullptr;
    ComponentStoryEnd = nullptr;

    for (auto* Component : Components)
        Component->SetLinks({}, {});
}

int32 UNStoryBlock::GetLastOutputPinIdx() const
{
    int32 LastOption = -1;
    for (auto&& OutLink : OutLinks)
        if (OutLink.PinIdx > LastOption)
            LastOption = OutLink.PinIdx;

    return LastOption;
}

bool UNStoryBlock::HasLinkTo(UNStoryBlock* LinkedBlock) const
{
	for (int32 i = 0; i < InLinks.Num(); ++i)
		if (GetObjectFromPath<UNStoryBlock>(InLinks[i].LinkedBlockPath) == LinkedBlock)
			return true;

	for (int32 i = 0; i < OutLinks.Num(); ++i)
		if (GetObjectFromPath<UNStoryBlock>(OutLinks[i].LinkedBlockPath) == LinkedBlock)
			return true;

	return false;
}

UNStoryBlock::UNStoryBlock()
{
}

void UNStoryBlock::Initialize() const
{
    ClearComponentStory();
}

void UNStoryBlock::Serialize(FArchive& Ar)
{
    Version = Narra::CurrentVersion;
    Ar << Version;

    Ar << EditorName;
    Ar << Components;
    Ar << InLinks;
    Ar << OutLinks;
    Ar << AssetRefs;
    Ar << Tags;
    Ar << TriggerTags;

#if WITH_EDITORONLY_DATA
    Ar << EditorLocation;
    Ar << EditorDescription;
#endif
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Begin UObject interface
#if WITH_EDITOR

void UNStoryBlock::PreSave(const ITargetPlatform* TargetPlatform)
{
    Super::PreSave(TargetPlatform);

    // Make sure we don't save trash links from runtime component logic.
    if (GetOuter()->GetClass() != UNStory::StaticClass())
        ClearLinks();
}

bool UNStoryBlock::Modify(bool bAlwaysMarkDirty)
{
    if (auto* Story = GetStory())
        Story->Modify(bAlwaysMarkDirty);

    return Super::Modify();
}

void UNStoryBlock::AddReferencedObjects(UObject* InThis, FReferenceCollector& Collector)
{
	Super::AddReferencedObjects(InThis, Collector);
}

FString UNStoryBlock::GetComponentTranscript() const
{
    static FString Default = TEXT("Implement UNStoryBlock::GetComponentTranscipt");
    return Default;
}

void UNStoryBlock::SetAsset(const FAssetData& Asset, int32 Idx)
{
	SetAssetInBlock(this, Asset, Idx);
}

void UNStoryBlock::ResetAsset(UClass* AssetClass, int32 Idx /*= 0*/)
{
    if (!AssetRefs.Contains(AssetClass->GetName()))
        return;

    Modify();

	auto& Refs = AssetRefs[AssetClass->GetName()].Refs;
    if (Refs.Num() <= Idx)
        Refs.SetNum(Idx + 1);

    Refs[Idx] = nullptr;
}

void UNStoryBlock::ClearAllAssets()
{
    Modify();

    for (auto&& AssetArrayIt : AssetRefs)
        AssetArrayIt.Value.Refs.Empty();
}

void UNStoryBlock::SetEditorLocation(const FIntPoint& Location)
{
	Modify();
	EditorLocation = Location;
}

void UNStoryBlock::SetEditorName(const FString& Name, bool bModify)
{
	if (bModify)
		Modify();

    if (!Name.IsEmpty())
        EditorName = Name;
    else
        EditorName = TEXT("[...]");
}

void UNStoryBlock::SetEditorDescription(const FString& Desc)
{
	Modify();
	EditorDescription = Desc;
}

void UNStoryBlock::RemoveLinksTo(UNStoryBlock* LinkedBlock)
{
	if (!HasLinkTo(LinkedBlock))
		return;

	Modify();

	for (int32 i = 0; i < InLinks.Num(); ++i)
		if (GetObjectFromPath<UNStoryBlock>(InLinks[i].LinkedBlockPath) == LinkedBlock)
			InLinks.RemoveAt(i--);

	for (int32 i = 0; i < OutLinks.Num(); ++i)
		if (GetObjectFromPath<UNStoryBlock>(OutLinks[i].LinkedBlockPath) == LinkedBlock)
			OutLinks.RemoveAt(i--);

	LinkedBlock->RemoveLinksTo(this);
}

void UNStoryBlock::RemoveInLink(int32 Idx, int32 LinkedPinIdx /*= -1*/)
{
    Modify();

    for (int32 i = 0; i < InLinks.Num(); ++i)
    {
        if (InLinks[i].PinIdx == Idx && ((LinkedPinIdx == -1) || LinkedPinIdx == InLinks[i].LinkedPinIdx))
        {
            auto* LinkedBlock = GetObjectFromPath<UNStoryBlock>(InLinks[i].LinkedBlockPath);
            int32 LinkedIdx = InLinks[i].LinkedPinIdx;
            InLinks.RemoveAt(i--);
            LinkedBlock->RemoveOutLink(LinkedIdx, Idx);
        }
    }
}

void UNStoryBlock::RemoveOutLink(int32 Idx, int32 LinkedPinIdx /*= -1*/)
{
    Modify();

    for (int32 i = 0; i < OutLinks.Num(); ++i)
    {
        if (OutLinks[i].PinIdx == Idx && ((LinkedPinIdx == -1) || LinkedPinIdx == OutLinks[i].LinkedPinIdx))
        {
            auto* LinkedBlock = GetObjectFromPath<UNStoryBlock>(OutLinks[i].LinkedBlockPath);
            int32 LinkedIdx = OutLinks[i].LinkedPinIdx;
            OutLinks.RemoveAt(i--);
            LinkedBlock->RemoveInLink(LinkedIdx, Idx);
        }
    }
}

void UNStoryBlock::ClearLinks()
{
	Modify();

	// Get all linked blocks.
	TSet<UNStoryBlock*> LinkedBlocks;

	for (auto&& Link : InLinks)
		LinkedBlocks.Add(GetObjectFromPath<UNStoryBlock>(Link.LinkedBlockPath));

	for (auto&& Link : OutLinks)
		LinkedBlocks.Add(GetObjectFromPath<UNStoryBlock>(Link.LinkedBlockPath));

	// Remove all links.
	for (auto* LinkedBlock : LinkedBlocks)
	{
		check (LinkedBlock && "One of the links of the node you dragged references a nonexisting block! Report this case to Ryder.")
		RemoveLinksTo(LinkedBlock);
	}
}

void UNStoryBlock::AddComponent(UNStoryBlock* Block, int32 Idx DV(-1))
{
	Modify();

	if (Idx == -1)
		Idx = Components.Num();
	
	Components.Insert(Block, Idx);
}

void UNStoryBlock::RemoveComponent(int32 Idx)
{
	Modify();
	Components.RemoveAt(Idx);
}

void UNStoryBlock::MoveComponent(int32 Idx, int32 NewIdx)
{
	auto* Component = Components[Idx];
	RemoveComponent(Idx);
	AddComponent(Component, NewIdx);
}

#endif //WITH_EDITOR
// End UObject interface
////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void UNStoryBlock::AddTag(const FString& InTag)
{
    Modify();
    Tags.AddUnique(InTag);
}

void UNStoryBlock::SetTags(const TArray<FString>& NewTags)
{
    Modify();
    Tags = NewTags;
}

void UNStoryBlock::RemoveTag(int32 Idx)
{
    Modify();
    Tags.RemoveAt(Idx);
}

void UNStoryBlock::RemoveTag(const FString& InTag)
{
    Modify();
    Tags.Remove(InTag);
}

void UNStoryBlock::RenameTag(const FString& OldName, const FString& NewName)
{
    for (auto&& Tag : Tags)
        if (Tag == OldName)
            Tag = NewName;

    for (auto&& Tag : TriggerTags)
        if (Tag == OldName)
            Tag = NewName;
}

void UNStoryBlock::AddTriggerTag(const FString& InTag)
{
    Modify();
    TriggerTags.AddUnique(InTag);
}

void UNStoryBlock::RemoveTriggerTag(const FString& InTag)
{
    Modify();
    TriggerTags.Remove(InTag);
}

void UNStoryBlock::SetLinks(const TArray<FNStoryBlockLink>& NewInLinks, const TArray<FNStoryBlockLink>& NewOutLinks)
{
    Modify();
    InLinks = NewInLinks;
    OutLinks = NewOutLinks;
}

UNStory* UNStoryBlock::GetStory() const
{
    // Direct outer may be either a story (default) or a block (if this is a component)
    const UObject* Outer = this;
    while (Outer)
    {
        Outer = Outer->GetOuter();
        if (auto* Story = Cast<UNStory>(Outer))
            return const_cast<UNStory*>(Story);
    }

	return nullptr;
}

void UNStoryBlock::RegisterAssetType(UClass* AssetClass)
{
    AssetRefs.Add(AssetClass->GetName());
}

void UNStoryBlock::OnReactionDialogueEnded(const FString& Label)
{
	// Save the dialogue result.
	ReactionDialogueReachedEnd = Label;

	// Call the BASE CLASS's activate links method.
	UNStoryBlock::ActivateOutLinks();

	// Remove all delegates.
	GetAssetFromBlock<UNStory>(this)->OnStoryCompleted.RemoveAll(this);
}

FNStoryBlockLink::FNStoryBlockLink()
    : ValidationState(0)
{
}

FNStoryBlockLink::FNStoryBlockLink(UNStoryBlock* b, int32 p, int32 lp)
	: LinkedBlockPath(b)
	, PinIdx(p)
	, LinkedPinIdx(lp)
	, ValidationState(0)
{
}