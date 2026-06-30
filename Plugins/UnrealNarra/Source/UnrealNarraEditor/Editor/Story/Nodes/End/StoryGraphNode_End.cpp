#include "StoryGraphNode_End.h"
#include "NarraEditorPCH.h"
#include "SStoryGraphNode_End.h"
#include "Editor/Common/NarraStyle.h"
#include "Editor/Story/StoryEditor.h"
#include "Runtime/Story/Blocks/Story/StoryBlock_Story.h"
#include "Runtime/Story/Blocks/End/StoryBlock_End.h"

FLinearColor UNStoryGraphNode_End::GetNodeTitleColor() const
{
    static FColor C = FColor(171, 180, 221, 255);
    return C;
}

TSharedPtr<SGraphNode> UNStoryGraphNode_End::CreateVisualWidget()
{
	return SNew(SNStoryGraphNode_End, this);
}

void UNStoryGraphNode_End::AllocateDefaultPins()
{
	check(Pins.Num() == 0);
    CreateInputPin(UNStoryGraphSchema::PC_PhantomAdd, Pins::InPhantom);
	check(Pins.Num() == 1);
}

void UNStoryGraphNode_End::PostInitialize()
{
    Super::PostInitialize();

    if (!GetStoryGraph()->bIsLoadingStory)
        FNStoryEditor::OnUpdateStoryNodes.Broadcast(GetStory());
}

void UNStoryGraphNode_End::PreDestroy()
{
    Super::PreDestroy();

    ////////////////////////////////////////////////////////////////
    // Reset all out links of story blocks related to this story.
    ////////////////////////////////////////////////////////////////

    auto EndBlocks = GetAllBlocksOfClass<UNStoryBlock_End>(GetBlock()->GetStory());

    FAssetRegistryModule& AssetRegistryModule = FModuleManager::GetModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetData;
    AssetRegistryModule.Get().GetAssetsByClass(UNStory::StaticClass()->GetFName(), AssetData);

    // For each Story asset
    for (auto&& Data : AssetData)
    {
        auto* Story = Cast<UNStory>(Data.GetAsset());
        bool bModified = false;

        // For each block in that asset...
        for (auto* B : Story->GetBlocks())
        {
            // ...that is a Block_Story which includes this story
            auto* StoryBlock = Cast<UNStoryBlock_Story>(B);
            if (!StoryBlock || GetAssetFromBlock<UNStory>(StoryBlock) != GetBlock()->GetStory())
                continue;

            bModified = true;

            // Remove all out links.
            for (int32 i = 0; i < EndBlocks.Num(); ++i)
                StoryBlock->RemoveOutLink(i);
        }

        // Mark Story for save.
        if (bModified)
            Story->MarkPackageDirty();
    }

    FNStoryEditor::OnUpdateStoryNodes.Broadcast(GetStory());
}
