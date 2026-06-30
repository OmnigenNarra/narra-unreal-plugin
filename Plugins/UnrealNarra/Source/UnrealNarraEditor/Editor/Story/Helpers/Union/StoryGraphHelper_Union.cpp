#include "StoryGraphHelper_Union.h"
#include "NarraEditorPCH.h"
#include "SStoryGraphHelper_Union.h"
#include "Layout/SlateRect.h"
#include "Editor/Story/StoryGraph.h"
#include "Editor/Story/Nodes/Action/StoryGraphNode_Action.h"
#include "Runtime/Story/Helpers/Union/StoryHelper_Union.h"

#include "GraphEditorSettings.h"
#include "Kismet2/Kismet2NameValidators.h"

UNStoryGraphHelper_Union::UNStoryGraphHelper_Union(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
    , FontSize(18)
{
}

void UNStoryGraphHelper_Union::AddReferencedObjects(UObject* InThis, FReferenceCollector& Collector)
{
    UNStoryGraphHelper_Union* This = CastChecked<UNStoryGraphHelper_Union>(InThis);
    for (auto It = This->NodesUnited.CreateIterator(); It; ++It)
    {
        Collector.AddReferencedObject(*It, This);
    }

    Super::AddReferencedObjects(InThis, Collector);
}


//~ Begin UEdGraphNode Interface

FString UNStoryGraphHelper_Union::GetDesc() 
{ 
    return FString::Printf(TEXT("Adds tag [%s] to linked nodes and trigger tag [%s] to unlinked nodes"), 
        GetHelper() ? *GetHelper()->GetLabel() : L"name", 
        GetHelper() ? *GetHelper()->GetLabel() : L"name"); 
}

TSharedPtr<SGraphNode> UNStoryGraphHelper_Union::CreateVisualWidget()
{
    auto NewWidget = SNew(SNStoryGraphHelper_Union, this);
    return NewWidget;
}

void UNStoryGraphHelper_Union::AddNode(UObject* Object)
{
    if (!NodesUnited.Contains(Object))
        NodesUnited.Add(Object);

    auto* Union = Cast<UNStoryHelper_Union>(Helper);

    if (auto* StoryNode = Cast<UNStoryGraphNode>(Object))
        if (!Union->GetBlocks().Contains(StoryNode->GetBlock()))
            Union->AddBlock(StoryNode->GetBlock());
}

void UNStoryGraphHelper_Union::RemoveNode(UObject* Object)
{
    NodesUnited.Remove(Object);

    auto* Union = Cast<UNStoryHelper_Union>(Helper);

    if (auto* StoryNode = Cast<UNStoryGraphNode>(Object))
        Union->RemoveBlock(StoryNode->GetBlock());
}

void UNStoryGraphHelper_Union::SaveToJSONMeta(UNStoryHelper* HelperToSave, class FJsonObject& MetaObj) const
{
    auto* HelperISave = Cast<UNStoryHelper_Union>(HelperToSave);

    MetaObj.SetStringField(NSID::Group::COLOR, HelperISave->GetColor().ToString());

    TArray<TSharedPtr<FJsonValue>> ContainedBlocksArray;
    for (auto&& BlockPath : HelperISave->GetBlocks())
    {
        FString ContainedBlockName, Path_UNUSED;
        BlockPath.ToString().Split(":", &Path_UNUSED, &ContainedBlockName);
        ContainedBlocksArray.Push(MakeShareable(new FJsonValueString(ContainedBlockName)));
    }
    MetaObj.SetArrayField(NSID::Group::CONTAINED_NODES, ContainedBlocksArray);
}

void UNStoryGraphHelper_Union::LoadHelperMetadataFromJSON(UNStoryHelper* HelperToLoad, TSharedPtr<FJsonObject> MetaObj) const
{
    auto* HelperILoad = Cast<UNStoryHelper_Union>(HelperToLoad);

    FLinearColor Color;
    Color.InitFromString(MetaObj->GetStringField(NSID::Group::COLOR));
    HelperILoad->SetColor(Color);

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
