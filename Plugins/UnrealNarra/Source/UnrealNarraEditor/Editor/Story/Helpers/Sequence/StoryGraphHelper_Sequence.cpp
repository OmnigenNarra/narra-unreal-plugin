#include "StoryGraphHelper_Sequence.h"
#include "NarraEditorPCH.h"
#include "SStoryGraphHelper_Sequence.h"
#include "Layout/SlateRect.h"
#include "Editor/Story/StoryGraph.h"
#include "Editor/Story/Nodes/Action/StoryGraphNode_Action.h"
#include "Runtime/Story/Helpers/Sequence/StoryHelper_Sequence.h"
#include "LevelSequence/Public/LevelSequence.h"
#include "ContentBrowserModule.h"
#include "IContentBrowserSingleton.h"
#include "MovieSceneTracks/Public/Tracks/MovieSceneEventTrack.h"

#include "GraphEditorSettings.h"
#include "Kismet2/Kismet2NameValidators.h"

#define LOCTEXT_NAMESPACE "StoryGraphHelper_Sequence"

UNStoryGraphHelper_Sequence::UNStoryGraphHelper_Sequence(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
    , FontSize(18)
{
}

void UNStoryGraphHelper_Sequence::AddReferencedObjects(UObject* InThis, FReferenceCollector& Collector)
{
    UNStoryGraphHelper_Sequence* This = CastChecked<UNStoryGraphHelper_Sequence>(InThis);
    for (auto It = This->NodesInSequence.CreateIterator(); It; ++It)
    {
        Collector.AddReferencedObject(*It, This);
    }

    Super::AddReferencedObjects(InThis, Collector);
}

TSharedPtr<SGraphNode> UNStoryGraphHelper_Sequence::CreateVisualWidget()
{
    auto NewWidget = SNew(SNStoryGraphHelper_Sequence, this);
    return NewWidget;
}

void UNStoryGraphHelper_Sequence::AddNode(UObject* Object)
{
    if (!NodesInSequence.Contains(Object))
        NodesInSequence.Add(Object);

    auto* Sequence = Cast<UNStoryHelper_Sequence>(Helper);

    if (auto* StoryNode = Cast<UNStoryGraphNode>(Object))
        if (!Sequence->GetBlocks().Contains(StoryNode->GetBlock()))
            Sequence->AddBlock(StoryNode->GetBlock());
}

void UNStoryGraphHelper_Sequence::RemoveNode(UObject* Object)
{
    NodesInSequence.Remove(Object);

    auto* Sequence = Cast<UNStoryHelper_Sequence>(Helper);

    if (auto* StoryNode = Cast<UNStoryGraphNode>(Object))
        Sequence->RemoveBlock(StoryNode->GetBlock());
}

void UNStoryGraphHelper_Sequence::Export() const
{
    if (!GetHelper()->GetOutermost()->IsDirty())
        return;

    auto* Sequence = Cast<UNStoryHelper_Sequence>(GetHelper())->GetSequence().Get();
    if (!Sequence)
        return;
}

void UNStoryGraphHelper_Sequence::SaveToJSONMeta(UNStoryHelper* HelperToSave, class FJsonObject& MetaObj) const
{
    auto* HelperISave = Cast<UNStoryHelper_Sequence>(HelperToSave);

    MetaObj.SetStringField("Sequence", HelperISave->GetSequence().ToString());

    TArray<TSharedPtr<FJsonValue>> ContainedBlocksArray;
    for (auto&& BlockPath : HelperISave->GetBlocks())
    {
        FString ContainedBlockName, Path_UNUSED;
        BlockPath.ToString().Split(":", &Path_UNUSED, &ContainedBlockName);
        ContainedBlocksArray.Push(MakeShareable(new FJsonValueString(ContainedBlockName)));
    }
    MetaObj.SetArrayField(NSID::Group::CONTAINED_NODES, ContainedBlocksArray);
}

void UNStoryGraphHelper_Sequence::LoadHelperMetadataFromJSON(UNStoryHelper* HelperToLoad, TSharedPtr<FJsonObject> MetaObj) const
{
    auto* HelperILoad = Cast<UNStoryHelper_Sequence>(HelperToLoad);

    FSoftObjectPath SeqPath = MetaObj->GetStringField("Sequence");
    if (auto* Sequence = GetObjectFromPath<ULevelSequence>(SeqPath))
        HelperILoad->SetSequence(Sequence);
    else
        UE_LOG(LogNarra, Warning, TEXT("Failed to import sequence: [%s] into [%s] helper [%s]"), *SeqPath.GetAssetPathString(), *HelperILoad->GetStory()->GetName(), *HelperILoad->GetLabel());

    auto ContainedBlocksArray = MetaObj->GetArrayField(NSID::Group::CONTAINED_NODES);
    for (auto&& ContainedBlockValue : ContainedBlocksArray)
    {
        FString BlockName;
        ContainedBlockValue->TryGetString(BlockName);

        UNStoryBlock* ContainedBlock = *HelperILoad->GetStory()->GetBlocks().FindByPredicate([&BlockName](auto* Block) { return Block->GetName() == BlockName; });
        HelperILoad->Modify();
        HelperILoad->AddBlock(ContainedBlock);
    }
}

#undef LOCTEXT_NAMESPACE