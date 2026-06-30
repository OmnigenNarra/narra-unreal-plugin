#include "StoryBlock_Story.h"
#include "NarraPCH.h"
#include "Runtime/Story/NarraStory.h"
#include "AssetData.h"
#include "Runtime/Narra.h"
#include "../End/StoryBlock_End.h"

UNStoryBlock_Story::UNStoryBlock_Story()
{
    RegisterAssetType(UNStory::StaticClass());
}

void UNStoryBlock_Story::Initialize() const
{
    ReachedEndPinIdx = -1;
}

void UNStoryBlock_Story::Activate() const
{
	auto* SubStory = GetAssetFromBlock<UNStory>(this);
	if (!SubStory)
	{
		UE_LOG(LogNarra, Error, TEXT("ERROR: Story field in node %s is empty!"), *EditorName);
		return;
	}

	SubStory->OnStoryCompleted.AddUniqueDynamic(this, &UNStoryBlock_Story::OnStoryCompleted);

	FNarra::GetInstance()->StartStory(SubStory);
	Super::Activate();
}

void UNStoryBlock_Story::Deactivate() const
{
    Super::Deactivate();

    auto* SubStory = GetAssetFromBlock<UNStory>(this);
    if (!SubStory)
        return;

    SubStory->OnStoryCompleted = FOnStoryCompleted();
    FNarra::GetInstance()->EndStory(SubStory, "");
}

void UNStoryBlock_Story::Complete() const
{
	auto* SubStory = GetAssetFromBlock<UNStory>(this);
	Super::Complete();
}

void UNStoryBlock_Story::PostComplete() const
{
	auto* SubStory = GetAssetFromBlock<UNStory>(this);
    SubStory->OnStoryCompleted = FOnStoryCompleted();
}

bool UNStoryBlock_Story::ShouldActivateOutLink(const FNStoryBlockLink& Link) const
{
	return Link.PinIdx == ReachedEndPinIdx;
}

#if WITH_EDITOR
void UNStoryBlock_Story::PreSave(const ITargetPlatform* TargetPlatform)
{
    Super::PreSave(TargetPlatform);

    auto* SubStory = GetAssetFromBlock<UNStory>(this);
    if (SubStory && GetStory()->IsSubOf(SubStory))
    {
        FString Message = FString::Printf(TEXT("[%s] circular dependency with story [%s]. Performing fixup in [%s]"), *GetStory()->GetName(), *SubStory->GetName(), *GetStory()->GetName());
        UE_LOG(LogNarra, Error, TEXT("%s"), *Message);
        FPlatformMisc::MessageBoxExt(EAppMsgType::Ok, *Message, TEXT("Warning"));
        ResetAsset(UNStory::StaticClass());
    }
}
#endif // WITH_EDITOR

void UNStoryBlock_Story::OnStoryCompleted(const FString& EndLabel)
{
	auto* SubStory = GetAssetFromBlock<UNStory>(this);
	auto Ends = GetAllBlocksOfClass<UNStoryBlock_End>(SubStory);

	for (int32 i = 0; i < Ends.Num(); ++i)
		if (Ends[i]->GetEditorName() == EndLabel)
			ReachedEndPinIdx = i;

	Complete();
}
