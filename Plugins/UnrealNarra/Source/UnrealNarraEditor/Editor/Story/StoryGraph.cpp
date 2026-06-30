#include "StoryGraph.h"
#include "NarraEditorPCH.h"
#include "GraphEditAction.h"

#include "Runtime/Story/NarraStory.h"
#include "StoryGraphSchema.h"

#include "Nodes/StoryGraphNode.h"
#include "Helpers/StoryGraphHelper.h"
#include "Helpers/Comment/StoryGraphHelper_Comment.h"
#include "Helpers/Union/StoryGraphHelper_Union.h"

#include "Runtime/Story/Helpers/StoryHelper.h"
#include "Runtime/Story/Blocks/Start/StoryBlock_Start.h"
#include "Nodes/Start/StoryGraphNode_Start.h"
#include "Nodes/End/StoryGraphNode_End.h"
#include "Nodes/SStoryGraphNode.h"

#include "Runtime/Fact/NarraFact.h"
#include "Runtime/Objective/NarraObjective.h"
#include "Runtime/Entity/NarraEntity.h"
#include "Sound/SoundCue.h"
#include "StoryEditor.h"
#include "Runtime/Story/Blocks/Action/NarraActions.h"



void UNStoryGraph::SetStoryEditor(const FNStoryEditor* SEditor)
{
    StoryEditor = SEditor;
}

UNStoryGraph::UNStoryGraph(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
	, bIsLoadingStory(false)
    , bIsPastingNodes(false)
{
}

bool UNStoryGraph::Modify(bool bAlwaysMarkDirty)
{
	if (!CanModify() || bIsLoadingStory)
		return false;

	bool bWasSaved = Super::Modify(bAlwaysMarkDirty);
	return bWasSaved;
}

bool UNStoryGraph::RemoveGraphNode(UEdGraphNode* NodeToRemove)
{
	Modify();
	const int32 NumTimesNodeRemoved = Nodes.Remove(NodeToRemove);
	GetSchema()->BreakNodeLinks(*NodeToRemove);

	// Remove Block
    if (auto* CastedNode = Cast<UNStoryGraphNode>(NodeToRemove))
    {
        GetStory()->RemoveBlock(CastedNode->GetBlock());
        CastedNode->PreDestroy();
    }
    // Remove Helper
    else if (auto* CastedHelper = Cast<UNStoryGraphHelper>(NodeToRemove))
    {
        GetStory()->RemoveHelper(CastedHelper->GetHelper());
    }

	// Notify
	FEdGraphEditAction RemovalAction;
	RemovalAction.Graph = this;
	RemovalAction.Action = GRAPHACTION_RemoveNode;
	RemovalAction.Nodes.Add(NodeToRemove);
	NotifyGraphChanged(RemovalAction);

    StoryEditor->RefreshOutliner();
    StoryEditor->RefreshHierarchy();

	return NumTimesNodeRemoved > 0;
}

UNStory* UNStoryGraph::GetStory() const
{
	return CastChecked<UNStory>(GetOuter());
}

void UNStoryGraph::CreateGraphNodesFromStory()
{
	bIsLoadingStory = true;

	// Assume empty graph
	check(Nodes.Num() == 0);
	UNStory* Story = GetStory();

	// Step 1: Create the Graph Nodes for all the Blocks
	for (auto* Block : Story->GetBlocks())
		LoadStoryBlock(Block);

    TArray<UEdGraphNode*> DirtyLinkedNodes;

	// Step 2: Create the connections between nodes.
    for (auto* Node : Nodes)
        if (Cast<UNStoryGraphNode>(Node)->LoadLinksFromBlock())
            DirtyLinkedNodes.Add(Node);

	// Step 3: Create Helpers
    for (auto* Helper : Story->GetHelpers())
        LoadStoryHelper(Helper);

	bIsLoadingStory = false;

    for (auto* Node : DirtyLinkedNodes)
        Node->NodeConnectionListChanged();
}

void UNStoryGraph::RemoveAllNodes()
{
	//Modify();

	// Could have used RemoveNode on each node but that is unecessary as that is slow and notifies external objects
	Nodes.Empty();
	check(Nodes.Num() == 0);
}

template<>
void SaveAssetMeta<UNEntity>(UNEntity* Entity, TSharedPtr<FJsonObject> MetaObj)
{
    TArray<TSharedPtr<FJsonValue>> TypesArray;
    for (auto EntityType : Entity->EntityTypes)
        if (EntityType)
            TypesArray.Push(MakeShareable(new FJsonValueString(EntityType->GetName())));

    MetaObj->SetArrayField("Types", TypesArray);
}

TSharedPtr<FJsonObject> UNStoryGraph::ExportToJSON() const
{
    using namespace Narra;
    TSharedPtr<FJsonObject> JSONObjMain = MakeShareable(new FJsonObject);

    // Versions
    JSONObjMain->SetStringField(TEXT("UAssetVersion"), *FString::Printf(L"%d.%d.%d", VersionTraits<CurrentVersion>::AssetMajor, VersionTraits<CurrentVersion>::AssetMinor, VersionTraits<CurrentVersion>::AssetPatch));
    JSONObjMain->SetStringField(TEXT("StoryVersion"), *FString::Printf(L"%d.%d.%d", VersionTraits<CurrentVersion>::StoryMajor, VersionTraits<CurrentVersion>::StoryMinor, VersionTraits<CurrentVersion>::StoryPatch));
    JSONObjMain->SetStringField(TEXT("JSONVersion"), *FString::Printf(L"%d.%d.%d", VersionTraits<CurrentVersion>::JsonMajor, VersionTraits<CurrentVersion>::JsonMinor, VersionTraits<CurrentVersion>::JsonPatch));
    /*JSONObjMain->SetArrayField(TEXT("UAssetVersion"), 
    { 
        MakeShareable(new FJsonValueNumber(VersionTraits<CurrentVersion>::AssetMajor)),
        MakeShareable(new FJsonValueNumber(VersionTraits<CurrentVersion>::AssetMinor)),
        MakeShareable(new FJsonValueNumber(VersionTraits<CurrentVersion>::AssetPatch))
    });

    JSONObjMain->SetArrayField(TEXT("StoryVersion"), 
    { 
        MakeShareable(new FJsonValueNumber(VersionTraits<CurrentVersion>::StoryMajor)),
        MakeShareable(new FJsonValueNumber(VersionTraits<CurrentVersion>::StoryMinor)),
        MakeShareable(new FJsonValueNumber(VersionTraits<CurrentVersion>::StoryPatch))
    });

    JSONObjMain->SetArrayField(TEXT("JSONVVersion"), 
    { 
        MakeShareable(new FJsonValueNumber(VersionTraits<CurrentVersion>::JsonMajor)),
        MakeShareable(new FJsonValueNumber(VersionTraits<CurrentVersion>::JsonMinor)),
        MakeShareable(new FJsonValueNumber(VersionTraits<CurrentVersion>::JsonPatch))
    });*/

    // Date/Time
    JSONObjMain->SetStringField(TEXT("ModTime"), *GetStory()->GetLastModTime()); // UTC TIMESTAMP

    // Name
    JSONObjMain->SetStringField("StoryName", GetStory()->GetName());

    // Assets
    TArray<TSharedPtr<FJsonValue>> AssetsArray;
    SerializeDataAssets<UNFact>(AssetsArray);
    SerializeDataAssets<UNObjective>(AssetsArray);
    SerializeDataAssets<UNStory>(AssetsArray);
    SerializeDataAssets<UNEntity>(AssetsArray);
    SerializeDataAssets<USoundCue>(AssetsArray);
    JSONObjMain->SetArrayField("Assets", AssetsArray);

    // Actions
    TArray<TSharedPtr<FJsonValue>> ActionsArray;
    TArray<UClass*> ActionClasses;
    GetDerivedClasses(UNActionBase::StaticClass(), ActionClasses);
    for (auto* ActionClass : ActionClasses)
    {
        TSharedPtr<FJsonObject> JSONObject = MakeShareable(new FJsonObject);
        FString ActionName = ActionClass->GetName();
        ActionName.RemoveFromStart("NAction_");
        JSONObject->SetStringField("Name", ActionName);

        auto* Action = ActionClass->GetDefaultObject<UNActionBase>();
        TArray<TSharedPtr<FJsonValue>> ParamsArray;
        for (auto&& Param : Action->ParamsMap)
        {
            TSharedPtr<FJsonObject> ParamsObject = MakeShareable(new FJsonObject);

            // Label
            ParamsObject->SetStringField("Label", Param.Label);

            // Class
            ParamsObject->SetStringField("AssetClass", Param.AssetClass->GetName());

            // Entity Types
            TArray<TSharedPtr<FJsonValue>> EntityTypesArray;
            for (auto&& EntityType : Param.EntityTypes)
                EntityTypesArray.Push(MakeShareable(new FJsonValueString(EntityType->GetName())));

            ParamsObject->SetArrayField("EntityTypes", EntityTypesArray);

            // Manbatory
            ParamsObject->SetBoolField("Mandatory", Param.bMandatory);

            ParamsArray.Push(MakeShareable(new FJsonValueObject(ParamsObject)));
        }

        JSONObject->SetArrayField("Params", ParamsArray);
        ActionsArray.Push(MakeShareable(new FJsonValueObject(JSONObject)));
    }

    JSONObjMain->SetArrayField("Actions", ActionsArray);

    // Entity Types
    TArray<TSharedPtr<FJsonValue>> EntityTypesArray;
    TArray<UClass*> Children;
    GetDerivedClasses(UNEntityType::StaticClass(), Children, false);
    for (auto* Child : Children)
        EntityTypesArray.Push(MakeShareable(new FJsonValueObject(SerializeEntityType(Child))));

    JSONObjMain->SetArrayField("EntityTypes", EntityTypesArray);

    // Graph Content
    TArray<TSharedPtr<FJsonValue>> NodesArray;
    TArray<TSharedPtr<FJsonValue>> HelpersArray;
    for (auto* Node : Nodes)
    {
        if (auto* StoryNode = Cast<UNStoryGraphNode>(Node))
        {
            TSharedPtr<FJsonObject> JSONObject = MakeShareable(new FJsonObject);
            StoryNode->SaveToJSON(StoryNode->GetBlock(), *JSONObject);
            JSONObject->SetNumberField(NSID::Node::OUTPUT_PINS, StoryNode->GetOutputPins(false).Num());
            NodesArray.Push(MakeShareable(new FJsonValueObject(JSONObject)));
        }
        else if (auto* StoryHelper = Cast<UNStoryGraphHelper>(Node))
        {
            TSharedPtr<FJsonObject> JSONObject = MakeShareable(new FJsonObject);
            StoryHelper->SaveToJSON(StoryHelper->GetHelper(), *JSONObject);
            HelpersArray.Push(MakeShareable(new FJsonValueObject(JSONObject)));
        }
    }
    JSONObjMain->SetArrayField("Nodes", NodesArray);
    JSONObjMain->SetArrayField("Helpers", HelpersArray);

    return JSONObjMain.ToSharedRef();
}

void UNStoryGraph::ExportToJSONFile() const
{
    auto JSONObjMain = ExportToJSON();

    FString TextToSave = "";
    FString FileName = GetStory()->GetName();
    TSharedRef<TJsonWriter<TCHAR, TPrettyJsonPrintPolicy<TCHAR>>> JsonWriter = TJsonWriterFactory<TCHAR, TPrettyJsonPrintPolicy<TCHAR>>::Create(&TextToSave);

    FJsonSerializer::Serialize((JSONObjMain.ToSharedRef()), JsonWriter);

    FString SaveDirectory = FPaths::ProjectSavedDir() / TEXT("JSON") / FileName + TEXT(".json");
    FPlatformFileManager::Get().GetPlatformFile().SetReadOnly(*SaveDirectory, false);
    if (!FFileHelper::SaveStringToFile(TextToSave, *SaveDirectory))
    {
        FPlatformMisc::MessageBoxExt(EAppMsgType::Ok, *FString::Printf(TEXT("Failed to save Json for Story: %s. Please check write access."), *GetStory()->GetName()), TEXT("Error"));
    }
}


TSharedPtr<FJsonObject> UNStoryGraph::SerializeEntityType(UClass* Type)
{
    TSharedPtr<FJsonObject> JSONObject = MakeShareable(new FJsonObject);
    JSONObject->SetStringField("Name", Type->GetName());

    TArray<TSharedPtr<FJsonValue>> ChildrenArray;
    TArray<UClass*> Children;
    GetDerivedClasses(Type, Children, false);
    for (auto* Child : Children)
        if (!Child->GetName().StartsWith("SKEL_"))
            ChildrenArray.Push(MakeShareable(new FJsonValueObject(SerializeEntityType(Child))));

    JSONObject->SetArrayField("Children", ChildrenArray);
    return JSONObject;
}

const UNStoryGraphSchema* UNStoryGraph::GetStoryGraphSchema() const
{
	return GetDefault<UNStoryGraphSchema>(Schema);
}

void UNStoryGraph::SetConnectionValidationState(UEdGraphPin* InputPin, UEdGraphPin* OutputPin, ENValidationState State)
{
	auto* Block = Cast<UNStoryGraphNode>(InputPin->GetOwningNode())->GetBlock();
	auto* LinkedBlock = Cast<UNStoryGraphNode>(OutputPin->GetOwningNode())->GetBlock();

	for (auto&& Link : Block->GetInLinks())
	{
		if (GetObjectFromPath<UNStoryBlock>(Link.LinkedBlockPath) == LinkedBlock
			&& (GetPinFromDirIndex(InputPin->GetOwningNode(), Link.PinIdx, EGPD_Input) == InputPin)
			&& (GetPinFromDirIndex(OutputPin->GetOwningNode(), Link.LinkedPinIdx, EGPD_Output) == OutputPin))
		{
			const_cast<FNStoryBlockLink&>(Link).ValidationState = static_cast<int32>(State);
			break;
		}
	}
}

UEdGraphNode* UNStoryGraph::CreateNodeInEditor(const FVector2D& Location, TSubclassOf<UEdGraphNode> EditorClass, UClass* RuntimeClass, UObject* RuntimeObjectToSet /*=nullptr*/)
{
	auto* Node = CreateNode(EditorClass);

	// Finalize creation
	Node->NodePosX = Location.X;
	Node->NodePosY = Location.Y;

	Node->CreateNewGuid();
	Node->PostPlacedNewNode();

	// Create and bind to block.
    if (RuntimeClass)
    {
        if (RuntimeClass->IsChildOf(UNStoryBlock::StaticClass()))
        {
            RuntimeObjectToSet = GetStory()->CreateBlock(RuntimeClass);
            Cast<UNStoryBlock>(RuntimeObjectToSet)->SetEditorLocation({ Node->NodePosX, Node->NodePosY });
        }
        else
        {
            RuntimeObjectToSet = GetStory()->CreateHelper(RuntimeClass);
            Cast<UNStoryHelper>(RuntimeObjectToSet)->SetPosition({ Node->NodePosX, Node->NodePosY });
        }
    }

    // AllocateDefaultPins() might need the block.
    if (auto* CastedNode = Cast<UNStoryGraphNode>(Node))
        CastedNode->SetBlock(Cast<UNStoryBlock>(RuntimeObjectToSet));
    else if (auto* CastedHelper = Cast<UNStoryGraphHelper>(Node))
        CastedHelper->SetHelper(Cast<UNStoryHelper>(RuntimeObjectToSet));

    Node->AllocateDefaultPins();

    if (auto* CastedNode = Cast<UNStoryGraphNode>(Node))
    {
        CastedNode->PostInitialize();
        CastedNode->UpdateHelpers();
    }

	return Node;
}

UNStoryGraphNode* UNStoryGraph::LoadStoryBlock(UNStoryBlock* Block)
{
	auto* Node = Cast<UNStoryGraphNode>(CreateNodeInEditor(Block->GetEditorLocation(), FNStoryEditor::GetMatchingNodeClass(Block->GetClass()), nullptr, Block));
	return Node;
}

UEdGraphNode* UNStoryGraph::LoadStoryHelper(UNStoryHelper* Helper)
{
    auto* GraphHelper = Cast<UNStoryGraphHelper>(CreateNodeInEditor(Helper->GetPosition(), FNStoryEditor::GetMatchingGraphHelperClass(Helper->GetClass()), nullptr, Helper));
    return GraphHelper;
}

UNStoryGraphNode* UNStoryGraph::FindStoryNode(UNStoryBlock* Block)
{
    for (auto* Node : Nodes)
        if (auto StoryNode = Cast<UNStoryGraphNode>(Node))
            if (StoryNode->GetBlock() == Block)
                return StoryNode;
    
    return nullptr;
}

