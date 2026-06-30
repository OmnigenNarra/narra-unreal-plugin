#include "NarraStory.h"
#include "NarraPCH.h"
#include "Blocks/Start/StoryBlock_Start.h"
#include "EdGraph/EdGraphSchema.h"
#include "Blocks/StoryBlock.h"
#include "Blocks/Action/StoryBlock_Action.h"
#include "Helpers/Union/StoryHelper_Union.h"
#include "Engine/UserDefinedEnum.h"
#include "Blocks/Story/StoryBlock_Story.h"

bool UNStory::bHoldExec = false;

UNStory::UNStory()
{
}

const TArray<UNStoryBlock*>& UNStory::GetBlocks() const
{
	return Blocks;
}

bool UNStory::Modify(bool bAlwaysMarkDirty)
{
    bool Result = Super::Modify(true);

    LastModTime = FString::FromInt(FDateTime::UtcNow().ToUnixTimestamp());

    return Result;
}

void UNStory::Serialize(FArchive& Ar)
{
    Version = Narra::CurrentVersion;
    Ar << Version;

    Ar << Blocks;
    Ar << Helpers;
    Ar << LastModTime;
    Ar << Uri;
}

void UNStory::PrepareLaunch()
{
    // Initialize blocks.
    for (auto* Block : Blocks)
        Block->Initialize();

	// Convert unions to tags.
	for (auto* Helper : Helpers)
        if (auto* Union = Cast<UNStoryHelper_Union>(Helper))
		    for (auto&& BlockPath : Union->GetBlocks())
    			if (auto* Block = GetObjectFromPath<UNStoryBlock>(BlockPath))
				    if (Block->IsBlocking())
    					if (Block->GetInLinks().Num())
						    Block->AddTag(Union->GetLabel());
					    else
    						Block->AddTriggerTag(Union->GetLabel());

	// Create a tag-based activation lookup map.
	TagActivatedBlocks.Empty();
	for (auto* Block : Blocks)
		for (auto&& TriggerTag : Block->GetTriggerTags())
			TagActivatedBlocks.FindOrAdd(TriggerTag).Add(Block);
}

UNStoryBlock* UNStory::CreateBlock(TSubclassOf<UNStoryBlock> NodeBlock, FName Name /*=NAME_None*/)
{
	Modify();
	Blocks.Emplace(NewObject<UNStoryBlock>(this, NodeBlock, Name, RF_Transactional));
	return Blocks.Last();
}

void UNStory::AddBlock(UNStoryBlock* BlockToAdd)
{
	Modify();
	Blocks.Add(BlockToAdd);
}

void UNStory::RemoveBlock(UNStoryBlock* NodeBlock)
{
	Modify();
	Blocks.Remove(NodeBlock);
}

UNStoryHelper* UNStory::CreateHelper(TSubclassOf<UNStoryHelper> HelperClass, FName Name /*= NAME_None*/)
{
    Modify();
    Helpers.Emplace(NewObject<UNStoryHelper>(this, HelperClass, Name, RF_Transactional));
    return Helpers.Last();
}

void UNStory::AddHelper(UNStoryHelper* HelperToAdd)
{
    Modify();
    Helpers.Add(HelperToAdd);
}

void UNStory::RemoveHelper(UNStoryHelper* HelperToRemove)
{
    Modify();
    Helpers.Remove(HelperToRemove);
}

void UNStory::Clear()
{
    Modify();

    Blocks.Empty();
    Helpers.Empty();
}

bool UNStory::IsSubOf(UNStory* SuperStory, TSet<UNStory*> AlreadyChecked)
{
    if (AlreadyChecked.Contains(SuperStory))
        return false;

    if (SuperStory == this)
        return true;

    AlreadyChecked.Add(SuperStory);

    for (auto* Block : SuperStory->Blocks)
        if (auto* StoryBlock = Cast<UNStoryBlock_Story>(Block))
            if (auto* SubStory = GetAssetFromBlock<UNStory>(StoryBlock))
                if (IsSubOf(SubStory, AlreadyChecked))
                    return true;

    return false;
}
