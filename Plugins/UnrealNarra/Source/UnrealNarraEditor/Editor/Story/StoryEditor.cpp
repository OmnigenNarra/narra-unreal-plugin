#include "StoryEditor.h"
#include "UnrealNarraEditor/NarraEditorPCH.h"
#include "StoryGraph.h"
#include "Runtime/Story/NarraStory.h"
#include "Runtime/Objective/NarraObjective.h"
#include "Nodes/StoryGraphNode.h"

#include "Editor.h"
#include "Widgets/Docking/SDockTab.h"
#include "ScopedTransaction.h"
#include "Framework/Application/SlateApplication.h"
#include "Widgets/Input/SEditableTextBox.h"
#include "PropertyEditorModule.h"
#include "Toolkits/IToolkitHost.h"
#include "IDetailsView.h"
#include "Framework/Commands/GenericCommands.h"
#include "GraphEditorActions.h"
#include "Modules/ModuleManager.h"
#include "Framework/MultiBox/MultiBoxBuilder.h"
#include "EdGraphUtilities.h"
#include "HAL/PlatformApplicationMisc.h"
#include "Subsystems/AssetEditorSubsystem.h"

#include "Nodes/Story/StoryGraphNode_Story.h"
#include "Runtime/Story/Blocks/Start/StoryBlock_Start.h"
#include "Runtime/Story/Blocks/Story/StoryBlock_Story.h"
#include "Runtime/Story/Blocks/Objective/StoryBlock_Objective.h"
#include "Runtime/Story/Blocks/Event/StoryBlock_Event.h"
#include "Runtime/Story/Blocks/CustomStoryBlock.h"
#include "Editor/Story/Nodes/Event/StoryGraphNode_Event.h"
#include "Editor/Story/Nodes/CustomStoryGraphNode.h"
#include "Editor/Story/Helpers/StoryGraphHelper.h"
#include "Editor/Story/Helpers/Comment/StoryGraphHelper_Comment.h"
#include "Editor/Story/Helpers/Union/StoryGraphHelper_Union.h"
#include "Runtime/Narra.h"
#include "Editor/Story/StoryFactory.h"

#include "GraphEditAction.h"
#include "Editor/Common/SNGraphHierarchy.h"
#include "UnrealEd/Public/Kismet2/EnumEditorUtils.h"
#include "AssetRegistryModule.h"
#include "AssetToolsModule.h"

/// Validating
#include "Logging/MessageLog.h"
#include "StoryEditorCommands.h"
#include "Kismet2/CompilerResultsLog.h"
#include "Developer/MessageLog/Public/IMessageLogListing.h"
#include "Developer/MessageLog/Public/MessageLogModule.h"
#include "FileHelpers.h"
#include "Interfaces/IPluginManager.h"
#include "Runtime/UMG/Public/Components/EditableTextBox.h"
#include "Editor/Story/Debugger/SDebuggerView.h"
#include "Editor/Story/Details/SDetails.h"

#include "Runtime/Story/Blocks/Fact/StoryBlock_Fact.h"
//#include "Editor/Common/Outliner.cpp"
#include "Runtime/AssetRegistry/Public/IAssetRegistry.h"
#include "AssetRegistryModule.h"
#include "Runtime/Fact/NarraFact.h"
#include "Runtime/Objective/NarraObjective.h"
#include "Runtime/Entity/NarraEntity.h"
#include "Editor/Story/Nodes/Action/StoryGraphNode_Action.h"
#include "Runtime/Story/Blocks/Action/StoryBlock_Action.h"
#include "Nodes/End/StoryGraphNode_End.h"

#include "Engine/DataAsset.h"
#include "Editor/Story/Outliner/SOutliner.h"
#include "Editor/Story/Outliner/SOutlinerCore.h"
#include "Editor/Story/Outliner/SOutlinerHierarchy.h"
#include "Editor/Common/SNGraphHierarchy.h"
#include "UnrealNarraEditor.h"
#include "Core/Public/HAL/PlatformFilemanager.h"
#include "Editor/Common/SStoryGraphTitleBar.h"
#include "WebBrowser/Public/SWebBrowserView.h"
#include "WebBrowser/Public/IWebBrowserSingleton.h"
#include "UnrealEd/Public/PackageTools.h"
#include "EditorStyle/Public/Classes/EditorStyleSettings.h"
#include "Editor/Common/NarraStyle.h"

/// Online
#include "Runtime/Online/NarraOnline.h"

#define LOCTEXT_NAMESPACE "StoryEditor"

const FName FNStoryEditor::GraphCanvasTabID(TEXT("StoryEditor_GraphCanvas"));
const FName FNStoryEditor::ValidateTabId(TEXT("StoryEditor_Validate"));
const FName FNStoryEditor::OutlinerTabId(TEXT("StoryEditor_Outliner"));
const FName FNStoryEditor::DebugTabId(TEXT("StoryEditor_Debugger"));
const FName FNStoryEditor::ObjectivesTabId(TEXT("StoryEditor_Objectives"));
const FName FNStoryEditor::AssetsTabId(TEXT("StoryEditor_Assets"));
const FName FNStoryEditor::DetailsTabId(TEXT("StoryEditor_Details"));
const FName FNStoryEditor::StoryHierarchyTabId(TEXT("StoryEditor_StoryHierarchy"));
const FName FNStoryEditor::IntercomTabId(TEXT("StoryEditor_Intercom"));

TArray<UClass*> FNStoryEditor::NodeClasses;
TArray<UClass*> FNStoryEditor::BlockClasses;

TArray<UClass*> FNStoryEditor::HelperClasses;
TArray<UClass*> FNStoryEditor::GraphHelperClasses;

FOnUpdateStoryNodes FNStoryEditor::OnUpdateStoryNodes;

//FString             FNStoryEditor::LastFetch_Uri;
TQueue<FNStoryEditor::OnlineJob>   FNStoryEditor::OnlineJobsLogin;
TQueue<FNStoryEditor::OnlineJob>   FNStoryEditor::OnlineJobsFetch;
TQueue<FNStoryEditor::OnlineJob>   FNStoryEditor::OnlineJobsSendNew;
TQueue<FNStoryEditor::OnlineJob>   FNStoryEditor::OnlineJobsSendUpdate;


UClass* FNStoryEditor::GetMatchingBlockClass(UClass* NodeClass)
{
    InitClasses();

    for ( int32 i = 0; i < NodeClasses.Num(); ++i )
        if ( NodeClasses[i] == NodeClass )
            return BlockClasses[i];

    return nullptr;
}

UClass* FNStoryEditor::GetMatchingNodeClass(UClass* BlockClass)
{
    InitClasses();

    for ( int32 i = 0; i < BlockClasses.Num(); ++i )
        if ( BlockClasses[i] == BlockClass )
            return NodeClasses[i];

    return nullptr;
}

UClass* FNStoryEditor::GetMatchingHelperClass(UClass* GraphHelperClass)
{
    InitClasses();

    for (int32 i = 0; i < GraphHelperClasses.Num(); ++i)
        if (GraphHelperClasses[i] == GraphHelperClass)
            return HelperClasses[i];

    return nullptr;
}

UClass* FNStoryEditor::GetMatchingGraphHelperClass(UClass* HelperClass)
{
    InitClasses();

    for (int32 i = 0; i < HelperClasses.Num(); ++i)
        if (HelperClasses[i] == HelperClass)
            return GraphHelperClasses[i];

    return nullptr;
}

void FNStoryEditor::InitClasses()
{
    static bool sInitialized = false;
    if ( sInitialized )
        return;

    // Construct list of available Story node classes.
    GetDerivedClasses(UNStoryGraphNode::StaticClass(), NodeClasses);
    GetDerivedClasses(UNStoryBlock::StaticClass(), BlockClasses);
    GetDerivedClasses(UNStoryGraphHelper::StaticClass(), GraphHelperClasses);
    GetDerivedClasses(UNStoryHelper::StaticClass(), HelperClasses);

    // Ensure matching
    NodeClasses.Sort();
    BlockClasses.Sort();
    HelperClasses.Sort();
    GraphHelperClasses.Sort();
    check(NodeClasses.Num() == BlockClasses.Num() && "Block and node classes mismatch! Did you provide appropriate Block / Node class pair?");
    check(HelperClasses.Num() == GraphHelperClasses.Num() && "Helper classes mismatch! Did you provide appropriate Helper class pair?");

    // More checks
    for ( int32 i = 0; i < NodeClasses.Num(); ++i )
    {
        FString NodeClassName = NodeClasses[i]->GetName();
        FString BlockClassName = BlockClasses[i]->GetName();

        if (BlockClasses[i]->IsChildOf(UNCustomStoryBlock::StaticClass()))
        {
            static const FString BlockPrefix = UNCustomStoryBlock::StaticClass()->GetName();
            static const FString NodePrefix = UNCustomStoryGraphNode::StaticClass()->GetName();

            UE_LOG(LogNarra, Verbose, TEXT("Checking block: %s"), *BlockClassName);
            check(BlockClassName.StartsWith(*BlockPrefix) && "Improper block class name, it must start with 'NStoryBlock_' !");
            check(NodeClassName.StartsWith(*NodePrefix) && "Improper node class name!, it must start with 'NStoryGraphNode_' !");
            check(NodeClassName.Mid(NodePrefix.Len()) == BlockClassName.Mid(BlockPrefix.Len()) && "Block and node classes mismatch! Did you follow the custom class naming guidelines?");
        }
    }

    sInitialized = true;
}

TSharedRef<FNStoryEditor> FNStoryEditor::CreateEditor(EToolkitMode::Type mode, TSharedPtr<IToolkitHost> edit_within_level_editor, UNStory* story)
{
	TSharedRef<FNStoryEditor> new_editor(new FNStoryEditor());
	new_editor->Initialize(mode, edit_within_level_editor, story);
	return new_editor;
}

FNStoryEditor::FNStoryEditor()
{
	GEditor->RegisterForUndo(this);
    ActiveStoryIdx = 0;

    FAssetRegistryModule& AssetRegistryModule = FModuleManager::GetModuleChecked<FAssetRegistryModule>("AssetRegistry");
    AssetRegistryModule.Get().OnAssetAdded().AddRaw(this, &FNStoryEditor::OnAssetAdded);
    AssetRegistryModule.Get().OnAssetRemoved().AddRaw(this, &FNStoryEditor::OnAssetRemoved);
    AssetRegistryModule.Get().OnAssetRenamed().AddRaw(this, &FNStoryEditor::OnAssetRenamed);
    AssetRegistryModule.Get().OnAssetUpdated().AddRaw(this, &FNStoryEditor::OnAssetUpdated);
}

FNStoryEditor::~FNStoryEditor()
{
	GEditor->UnregisterForUndo(this);
    OnUpdateStoryNodes.RemoveAll(this);

    FAssetRegistryModule& AssetRegistryModule = FModuleManager::GetModuleChecked<FAssetRegistryModule>("AssetRegistry");
    AssetRegistryModule.Get().OnAssetAdded().RemoveAll(this);
    AssetRegistryModule.Get().OnAssetRemoved().RemoveAll(this);
    AssetRegistryModule.Get().OnAssetRenamed().RemoveAll(this);
    AssetRegistryModule.Get().OnAssetUpdated().RemoveAll(this);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Begin IToolkit interface
void FNStoryEditor::RegisterTabSpawners(const TSharedRef<class FTabManager>& InTabManager)
{
	//DocumentManager->SetTabManager(InTabManager);

	WorkspaceMenuCategory = TabManager->AddLocalWorkspaceMenuCategory(LOCTEXT("WorkspaceMenu_StoryEditor", "Story Editor"));
	const TSharedRef<FWorkspaceItem> WorkspaceMenuCategoryRef = WorkspaceMenuCategory.ToSharedRef();

	FAssetEditorToolkit::RegisterTabSpawners(InTabManager);

	// spawn tabs
	InTabManager->RegisterTabSpawner(GraphCanvasTabID, FOnSpawnTab::CreateSP(this, &FNStoryEditor::SpawnTab_GraphCanvas))
		.SetDisplayName(LOCTEXT("GraphCanvasTab", "Viewport"))
		.SetGroup(WorkspaceMenuCategoryRef)
		.SetIcon(FSlateIcon(FEditorStyle::GetStyleSetName(), "GraphEditor.EventGraph_16x"));
	
	/// Validate log
	/*InTabManager->RegisterTabSpawner (ValidateTabId, FOnSpawnTab::CreateSP (this, &FNStoryEditor::SpawnTab_Validate))
		.SetDisplayName (LOCTEXT ("ValidateTab", "Validate Results"))
		.SetGroup (WorkspaceMenuCategoryRef)
		.SetIcon (FSlateIcon (FEditorStyle::GetStyleSetName (), "Kismet.Tabs.CompilerResults"));*/

	// Outliner
	InTabManager->RegisterTabSpawner(OutlinerTabId, FOnSpawnTab::CreateSP(this, &FNStoryEditor::SpawnTab_Outliner))
		.SetDisplayName(LOCTEXT("OutlinerTab", "Nodes Outliner"))
		.SetGroup(WorkspaceMenuCategoryRef)
		.SetIcon(FSlateIcon(FNarraStyle::Get()->GetStyleSetName(), "NarraEditor.NodeOutliner"));

    // Outliner Objectives
//     InTabManager->RegisterTabSpawner(ObjectivesTabId, FOnSpawnTab::CreateSP(this, &FNStoryEditor::SpawnTab_Objectives))
//         .SetDisplayName(LOCTEXT("ObjectivesTab", "Objectives"))
//         .SetGroup(WorkspaceMenuCategoryRef)
//         .SetIcon(FSlateIcon(FNarraStyle::Get()->GetStyleSetName(), "NodeIcon.Objective"));

    // Outliner Assets
//     InTabManager->RegisterTabSpawner(AssetsTabId, FOnSpawnTab::CreateSP(this, &FNStoryEditor::SpawnTab_Assets))
//         .SetDisplayName(LOCTEXT("OutlinerAssetsTab", "Assets Outliner"))
//         .SetGroup(WorkspaceMenuCategoryRef)
//         .SetIcon(FSlateIcon(FNarraStyle::Get()->GetStyleSetName(), "NarraEditor.Component"));

    // Story Hierarchy
    InTabManager->RegisterTabSpawner(StoryHierarchyTabId, FOnSpawnTab::CreateSP(this, &FNStoryEditor::SpawnTab_StoryHierarchy))
        .SetDisplayName(LOCTEXT("StoryHierarchyTab", "Story Hierarchy"))
        .SetGroup(WorkspaceMenuCategoryRef)
        .SetIcon(FSlateIcon(FNarraStyle::Get()->GetStyleSetName(), "NodeIcon.Story"));

    // Debugger
	InTabManager->RegisterTabSpawner(DebugTabId, FOnSpawnTab::CreateSP(this, &FNStoryEditor::SpawnTab_Debugger))
		.SetDisplayName(LOCTEXT("DebuggerTab", "Debugger"))
		.SetGroup(WorkspaceMenuCategoryRef)
		.SetIcon(FSlateIcon(FEditorStyle::GetStyleSetName(), "BlueprintDebugger.TabIcon"));

    // Details
//     InTabManager->RegisterTabSpawner(DetailsTabId, FOnSpawnTab::CreateSP(this, &FNStoryEditor::SpawnTab_Details))
//         .SetDisplayName(LOCTEXT("DetailsTab", "Details"))
//         .SetGroup(WorkspaceMenuCategoryRef)
//         .SetIcon(FSlateIcon(FEditorStyle::GetStyleSetName(), "PropertyEditor.Properties.TabIcon"));

    // Intercom
//     InTabManager->RegisterTabSpawner(IntercomTabId, FOnSpawnTab::CreateSP(this, &FNStoryEditor::SpawnTab_Intercom))
//         .SetDisplayName(LOCTEXT("IntercomTab", "Intercom"))
//         .SetGroup(WorkspaceMenuCategoryRef)
//         .SetIcon(FSlateIcon(FEditorStyle::GetStyleSetName(), "Kismet.Tabs.CompilerResults"));

}

void FNStoryEditor::UnregisterTabSpawners(const TSharedRef<class FTabManager>& InTabManager)
{
	FAssetEditorToolkit::UnregisterTabSpawners(InTabManager);

	InTabManager->UnregisterTabSpawner(GraphCanvasTabID);
	InTabManager->UnregisterTabSpawner(ValidateTabId);
	InTabManager->UnregisterTabSpawner(OutlinerTabId);
	InTabManager->UnregisterTabSpawner(DebugTabId);
    InTabManager->UnregisterTabSpawner(ObjectivesTabId);
    InTabManager->UnregisterTabSpawner(AssetsTabId);
    InTabManager->UnregisterTabSpawner(DetailsTabId);
    InTabManager->UnregisterTabSpawner(StoryHierarchyTabId);
    InTabManager->UnregisterTabSpawner(IntercomTabId);
}

FText FNStoryEditor::GetBaseToolkitName() const
{
	return LOCTEXT("StoryEditorAppLabel", "Story Editor");
}

FText FNStoryEditor::GetToolkitName() const
{
    return FText::FromString(GetActiveStory()->GetName());
}

bool FNStoryEditor::OnRequestClose()
{
    return FAssetEditorToolkit::OnRequestClose();
}

// End of IToolkit Interface
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool FNStoryEditor::CanSaveAsset() const
{
    return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Begin FAssetEditorToolkit
void FNStoryEditor::SaveAsset_Execute()
{
    //SynchroStory();
    SaveAssetImpl();
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void FNStoryEditor::SaveAssetImpl()
{
    if (StoriesBeingEdited.Num() == 0)
        return;

    TArray<UPackage*> PackagesToSave;

    for (auto* Story : StoriesBeingEdited)
    {
        check(Story != nullptr);
        PackagesToSave.Add(Story->GetOutermost());
    }

    FEditorFileUtils::PromptForCheckoutAndSave(PackagesToSave, true, /*bPromptToSave=*/ false);
}

void FNStoryEditor::SaveAssetAs_Execute()
{
	FAssetEditorToolkit::SaveAssetAs_Execute();
}
// End of FAssetEditorToolkit
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Begin IAssetEditorInstance
void FNStoryEditor::FocusWindow(UObject* ObjectToFocusOn)
{
	BringToolkitToFront();
	JumpToObject(ObjectToFocusOn);
}
// End of IAssetEditorInstance
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Begin FEditorUndoClient Interface
void FNStoryEditor::PostUndo(bool bSuccess)
{
	if (bSuccess)
	{
		Refresh();
	}
}

void FNStoryEditor::PostRedo(bool bSuccess)
{
	if (bSuccess)
	{
		Refresh();
	}
}
void FNStoryEditor::AddReferencedObjects(FReferenceCollector& Collector)
{
    for (auto* Story : StoriesBeingEdited)
        Collector.AddReferencedObject(Story);
}

const TSet<UObject*> FNStoryEditor::GetSelectedNodes() const
{
    check(GetActiveView().IsValid());
    return GetActiveView()->GetSelectedNodes();
}

bool FNStoryEditor::IsActiveStoryEditorEditable() const
{
	return GetActiveView()->IsGraphEditable();
}

bool FNStoryEditor::IsActiveStoryEditorForbidden() const
{
	return GetActiveView()->IsForbidden.Get();
}

void FNStoryEditor::SetActiveStoryEditorEditable(bool isEditable)
{
	GetActiveView()->IsEditable.Set(isEditable);
}

void FNStoryEditor::SetActiveStoryEditorForbidden(bool isForbidden)
{
    GetActiveView()->IsForbidden.Set(isForbidden);
}

void FNStoryEditor::ClearViewportSelection() const
{
    if (!GetActiveView().IsValid())
        return;

    GetActiveView()->ClearSelectionSet();
}


void FNStoryEditor::RefreshOutliner() const
{
    if (OutlinerAssets)
        OutlinerAssets->SoftRefresh();

    if (OutlinerBlocks)
        OutlinerBlocks->SoftRefresh();
}

void FNStoryEditor::RefreshHierarchy() const
{
    if (!GraphHierarchy)
        return;

    // Get all stories
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::GetModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> StoryData;
    AssetRegistryModule.Get().GetAssetsByClass(UNStory::StaticClass()->GetFName(), StoryData);

    TArray<UNStory*> Stories;
    for (auto&& Data : StoryData)
        Stories.Add(Cast<UNStory>(Data.GetAsset()));

    // Result
    TArray<TSharedPtr<FGraphHierarchyNode>> RootNodes;
    TArray<UNStory*> RootSkiplist;

    // Put in all root nodes
    while (true)
    {
        auto RootStory = Hierarchy_GetFirstRootStory(Stories, RootSkiplist);
        if (!RootStory)
            break;

        RootNodes.Add(MakeShareable<FGraphHierarchyNode>(new FGraphHierarchyNode(RootStory)));
        RootNodes.Last()->Parent = GraphHierarchy->TreeRoot;
        RootSkiplist.Add(RootStory);
    }

    // Put in all child nodes.
    for (auto&& RootNode : RootNodes)
        Hierarchy_InsertChildStories(RootNode);


    if (GraphHierarchy)
        GraphHierarchy->SetContent(RootNodes);

}

void FNStoryEditor::RefreshObjectivesHierarchy()
{
    if (OutlinerObjectives)
        OutlinerObjectives->ForceRefreshHierarchyOutliner();
}

UNStory* FNStoryEditor::Hierarchy_GetFirstRootStory(const TArray<UNStory*>& Stories, const TArray<UNStory*>& Skiplist) const
{
    for (auto* ChildStory : Stories)
    {
        if (Skiplist.Contains(ChildStory))
            continue;

        bool HasParents = false;

        for (auto* ParentStory : Stories)
            if (ChildStory != ParentStory)
                for (auto* Block : ParentStory->GetBlocks())
                    if (auto* StoryBlock = Cast<UNStoryBlock_Story>(Block))
                        if (GetAssetFromBlock<UNStory>(StoryBlock) == ChildStory)
                            HasParents = true;

        if (!HasParents)
            return ChildStory;
    }

    return nullptr;
}

void FNStoryEditor::Hierarchy_InsertChildStories(TSharedPtr<FGraphHierarchyNode> Parent) const
{
    if (auto * ParentStory = Parent->GetObject<UNStory>())
        for (auto* Block : ParentStory->GetBlocks())
            if (auto* StoryBlock = Cast<UNStoryBlock_Story>(Block))
                if (auto* Story = GetAssetFromBlock<UNStory>(StoryBlock))
                    if (!ParentStory->IsSubOf(Story))
                    {
                        TSharedPtr<FGraphHierarchyNode> NewNode = MakeShareable<FGraphHierarchyNode>(new FGraphHierarchyNode(Story));
                        Parent->Children.Add(NewNode);
                        NewNode->Parent = Parent;
    
                        Hierarchy_InsertChildStories(NewNode);
                    }
}

void FNStoryEditor::OnAssetAdded(const FAssetData&)
{
    RefreshOutliner();
    RefreshHierarchy();
    RefreshObjectivesHierarchy();
}

void FNStoryEditor::OnAssetRemoved(const FAssetData&)
{
    FTimerHandle Unused;
    GEditor->GetTimerManager()->SetTimer(Unused, FTimerDelegate::CreateLambda([this]()
    {
        RefreshOutliner();
        RefreshHierarchy();
        RefreshObjectivesHierarchy();
    }), 
    0.01f, false); 
}

void FNStoryEditor::OnAssetRenamed(const FAssetData&, const FString&)
{
    RefreshOutliner();
    RefreshHierarchy();
    RefreshObjectivesHierarchy();
}

void FNStoryEditor::OnAssetUpdated(const FAssetData&)
{
    RefreshOutliner();
    RefreshHierarchy();
    RefreshObjectivesHierarchy();
}

// End of FEditorUndoClient Interface
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void FNStoryEditor::OnStoryNodeContentChanged(UNStory* ChangedStory) const
{

    RefreshOutliner();
   
    if (GetActiveStory() == ChangedStory)
        return;


    auto* Graph = GetGraphOfStory(GetActiveStory());
    for (auto* Node : Graph->Nodes)
        if (auto* StoryNode = Cast<UNStoryGraphNode_Story>(Node))
            if (GetAssetFromBlock<UNStory>(StoryNode->GetBlock()) == ChangedStory)
            {
                StoryNode->ResetOutputPins();
                StoryNode->LoadLinksFromBlock();
            }



}

FReply FNStoryEditor::OnLockButtonClicked()
{
	return FReply::Handled();
}



void FNStoryEditor::RefreshViewport() const
{
    if (!GetActiveView().IsValid())
        return;

    GetActiveView()->NotifyGraphChanged();
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Begin IStoryEditor
void FNStoryEditor::Refresh()
{
	ClearViewportSelection();
    LoadStoryGraph(GetActiveStory());
	RefreshViewport();
	
    RefreshOutliner();
    RefreshHierarchy();

    FSlateApplication::Get().DismissAllMenus();
}

void FNStoryEditor::JumpToObject(const UObject* Object)
{
	// Ignore invalid objects
	if (!IsValid(Object) || !GetActiveView().IsValid())
		return;

	const UEdGraphNode* GraphNode = Cast<UEdGraphNode>(Object);
	if (!IsValid(GraphNode))
		return;

	// Are we in the same graph?
    UNStory* ActiveStory = GetActiveStory();
    
    if ( StoryGraphMap.Contains(ActiveStory) )
    {
        UNStoryGraph* ActiveGraph = StoryGraphMap[ActiveStory];

        if ( ActiveGraph != GraphNode->GetGraph() )
            return;

        if ( !ActiveGraph->Nodes.Contains(GraphNode) )
            return;
    };
       

	// Jump to the node
	static constexpr bool bRequestRename = false;
	static constexpr bool bSelectNode = true;
	
	GetActiveView()->JumpToNode(GraphNode, bRequestRename, bSelectNode);
	GetActiveView()->SetNodeSelection(const_cast<UEdGraphNode*>(GraphNode), bSelectNode);
}
// End of IStoryEditor
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void FNStoryEditor::Initialize(const EToolkitMode::Type Mode, const TSharedPtr<IToolkitHost>& InitToolkitHost, UNStory* InitStory)
{
	FNStoryEditorCommands::Register();
	FNDebuggerCommands::Register();

	// Bind commands
	BindEditorCommands();
	BindDebuggerToolbarCommands();


	// close all other editors editing this asset
    GEditor->GetEditorSubsystem<UAssetEditorSubsystem>()->CloseOtherEditors(InitStory, this);
	
	EditStory(InitStory, false);


	// Bind Undo/Redo methods
	GetActiveStory()->SetFlags(RF_Transactional);

	//CreateInternalWidgets();

	// Default layout
	const TSharedRef<FTabManager::FLayout> StandaloneDefaultLayout =
		FTabManager::NewLayout("Standalone_StoryEditor_Layout_v1")
		->AddArea
		(
			FTabManager::NewPrimaryArea()
			->SetOrientation(Orient_Vertical)
			->Split
			(
				// Main Application area
				FTabManager::NewSplitter()
				->SetOrientation(Orient_Horizontal)
				->SetSizeCoefficient(0.9f)
				->Split
				(
					FTabManager::NewSplitter()
					->SetOrientation(Orient_Vertical)
					->SetSizeCoefficient(0.2f)
					->Split
					(
						// Left
						// Nodes Outliner & Objectives
						FTabManager::NewStack()
						->SetSizeCoefficient(0.6f)
						->AddTab(OutlinerTabId, ETabState::OpenedTab)
						->AddTab(ObjectivesTabId, ETabState::OpenedTab)
						->SetForegroundTab(OutlinerTabId)
					)
					->Split
					(
						// Left
						// Asset Outliner
						FTabManager::NewStack()
						->SetSizeCoefficient(0.4f)
						->AddTab(AssetsTabId, ETabState::OpenedTab)
					)
				)
				->Split
				(
					// Middle
					FTabManager::NewSplitter()
					->SetOrientation(Orient_Vertical)
					->SetSizeCoefficient(0.8f)
					->Split
					(
						// Toolbar
						FTabManager::NewStack()
						->SetSizeCoefficient(0.1f)
						->AddTab(GetToolbarTabId(), ETabState::OpenedTab)
						->SetHideTabWell(true)
					)
					->Split
					(
						// Top
						// Graph canvas
						FTabManager::NewStack()
						->SetSizeCoefficient(0.7f)
						->SetHideTabWell(true)
						->AddTab(GraphCanvasTabID, ETabState::OpenedTab)
					)
					->Split
					(
						// Bottom of the bottom
						// Validate & Debug
						FTabManager::NewStack ()
						->SetSizeCoefficient (0.2f)
						// ->AddTab(ValidateTabId, ETabState::OpenedTab)
						->AddTab(DebugTabId, ETabState::OpenedTab)
						// ->SetForegroundTab(ValidateTabId)
					)

				)
				->Split
				(
					FTabManager::NewSplitter()
					->SetOrientation(Orient_Vertical)
					->SetSizeCoefficient(0.2f)
					->Split
					(
						// Right
						// Hierarchy tab
						FTabManager::NewStack()
						->SetSizeCoefficient(0.25f)
						->AddTab(StoryHierarchyTabId, ETabState::OpenedTab)
					)
					->Split
					(
						// Right
						// Details tab
						FTabManager::NewStack()
						->SetSizeCoefficient(0.4f)
						->AddTab(OutlinerTabId, ETabState::OpenedTab)
					)
				)
			)
		);

	///##### Validation
	ValidateCreateWidget ();

	// Initialize the asset editor and spawn nothing (dummy layout)
	constexpr bool bCreateDefaultStandaloneMenu = true;
	constexpr bool bCreateDefaultToolbar = true;
	constexpr bool bInIsToolbarFocusable = false;
	FAssetEditorToolkit::InitAssetEditor(Mode, InitToolkitHost, TEXT("CHANGE MY NAME"), StandaloneDefaultLayout,
		bCreateDefaultStandaloneMenu, bCreateDefaultToolbar, /*ObjectToEdit =*/ InitStory, bInIsToolbarFocusable);

	// extend menus and toolbar
	ExtendMenu();
	ExtendToolbar();
	RegenerateMenusAndToolbars();

	Debugger = MakeShareable<NGraphDebugger>(new NGraphDebugger());
	Debugger->Setup(SharedThis(this));
    // Registration of substories (inside of story)
    for (auto* Block : InitStory->GetBlocks())
        if (auto* StoryBlock = Cast<UNStoryBlock_Story>(Block))
            if (auto* SubStory = GetAssetFromBlock<UNStory>(StoryBlock))
                AddUniqueEditingObject(SubStory);

    OnUpdateStoryNodes.AddRaw(this, &FNStoryEditor::OnStoryNodeContentChanged);

    RefreshOutliner();
}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void FNStoryEditor::ValidateCreateWidget ()
{
	//CompilerResultsListing = FCompilerResultsLog::GetBlueprintMessageLog(InBlueprint);
/// CompilerResultsListing:
	{
		FMessageLogModule& MessageLogModule = FModuleManager::LoadModuleChecked<FMessageLogModule> ("MessageLog");
		//const FName LogName = GetBlueprintMessageLogName(InBlueprint);
		const FName LogName = FName ("StoryValidator");
		FMessageLogInitializationOptions LogInitOptions;
		LogInitOptions.bShowInLogWindow = false;
		CompilerResultsListing = MessageLogModule.CreateLogListing (LogName, LogInitOptions);
	}
	/// :CompilerResultsListing

	//TabManager->InvokeTab (ValidateTabId);

	CompilerResultsListing->OnMessageTokenClicked ().AddSP (this, &FNStoryEditor::OnLogTokenClicked);

	FMessageLogModule& MessageLogModule = FModuleManager::LoadModuleChecked<FMessageLogModule> ("MessageLog");
	CompilerResults = MessageLogModule.CreateLogListingWidget (CompilerResultsListing.ToSharedRef ());
}


void FNStoryEditor::RemoveAllStoryGraphNodes(UNStory* Story) const
{
    if ( StoryGraphMap.Contains(Story) )
    {
        UNStoryGraph* Graph = StoryGraphMap[Story];
        Graph->RemoveAllNodes();
    };
}


UEdGraph* FNStoryEditor::CreateNewGraph(UObject* ParentScope, const FName& GraphName, TSubclassOf<UEdGraph> GraphClass, TSubclassOf<UEdGraphSchema> SchemaClass) const
{
    // Mostly copied from FBlueprintEditorUtils::CreateNewGraph
    UEdGraph* NewGraph;
    bool bRename = false;

    // Ensure this name isn't already being used for a graph
    if ( GraphName != NAME_None )
    {
        UEdGraph* ExistingGraph = FindObject<UEdGraph>(ParentScope, *(GraphName.ToString()));
        ensureMsgf(!ExistingGraph, TEXT("Graph %s already exists: %s"), *GraphName.ToString(), *ExistingGraph->GetFullName());

        // Rename the old graph out of the way; but we have already failed at this point
        if ( ExistingGraph )
        {
            ExistingGraph->Rename(nullptr, ExistingGraph->GetOuter(), REN_DoNotDirty | REN_ForceNoResetLoaders);
        }

        // Construct new graph with the supplied name
        NewGraph = NewObject<UEdGraph>(ParentScope, GraphClass, NAME_None, RF_Transactional);
        bRename = true;
    }
    else
    {
        // Construct a new graph with a default name
        NewGraph = NewObject<UEdGraph>(ParentScope, GraphClass, NAME_None, RF_Transactional);
    }

    NewGraph->Schema = SchemaClass;

    // Now move to where we want it to. Workaround to ensure transaction buffer is correctly utilized
    if ( bRename )
    {
        NewGraph->Rename(*GraphName.ToString(), ParentScope, REN_DoNotDirty | REN_ForceNoResetLoaders);
    }

    return NewGraph;
}


UNStoryGraph* FNStoryEditor::CreateNewStoryGraph(UNStory* story) const
{
    UEdGraph* Gr = CreateNewGraph(story, NAME_None, UNStoryGraph::StaticClass(), UNStoryGraphSchema::StaticClass());
    UNStoryGraph* StoryGraph = CastChecked<UNStoryGraph>(Gr);
    StoryGraph->bAllowDeletion = false;
    StoryGraph->SetStoryEditor(this);

    return StoryGraph;
}


void FNStoryEditor::LoadStoryGraph(UNStory* Story)
{
    UNStoryGraph* Graph = GetGraphOfStory(Story);

    if (!Graph)
    {
        UE_LOG(LogNarra, Verbose, TEXT("Creating graph for Story = `%s`"), *Story->GetPathName());
        Graph = CreateNewStoryGraph(Story);
    }
    else
    {
        RemoveAllStoryGraphNodes(Story);
    }

    StoryGraphMap.FindOrAdd(Story);
    StoryGraphMap[Story] = Graph;

	// Create Start Block if needed.
	if (!Story->GetBlocks().Num())
		Story->CreateBlock(UNStoryBlock_Start::StaticClass());

	// Load graph from Story
	Graph->GetSchema()->CreateDefaultNodesForGraph(*Graph);
}

TSharedPtr<FJsonObject> ParseJSON(const FString& FileContents)
{
    // Load the file up (JSON format)
    if (FileContents.IsEmpty())
        return nullptr;

    const TSharedRef< TJsonReader<> >& Reader = TJsonReaderFactory<>::Create(FileContents);

    TSharedPtr<FJsonObject> Object;
    if (FJsonSerializer::Deserialize(Reader, Object) && Object.IsValid())
        return Object;
    else
        return nullptr;
}

void FNStoryEditor::LoadStoryGraph(const FString& StoryName, TSharedPtr<FJsonObject> MainObj)
{
    // Try find existing Story
    UNStory* Story = nullptr;

    FAssetRegistryModule& AssetRegistryModule = FModuleManager::GetModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetData;
    AssetRegistryModule.Get().GetAssetsByClass(FName("NStory"), AssetData);
    for (auto&& Data : AssetData)
    {
        if (Data.AssetName.ToString() == StoryName)
        {
            Story = Cast<UNStory>(Data.GetAsset());
            break;
        }
    }

    // Create a new Story
    if (!Story)
        Story = Cast<UNStory>(CreateNewAsset(UNStory::StaticClass()));

    // Remove everything from this story.
    Story->Clear();

    // Modification Time
    FString ModTime = MainObj->GetStringField("ModTime");
	Story->SetLastModTime(ModTime);

    TMap<UNStoryBlock*, TSharedPtr<FJsonObject>> BlockToContent;

    // Create blocks.
    auto NodesJSONArray = MainObj->GetArrayField("Nodes");
    for (auto&& NodeJSONValue : NodesJSONArray)
    {
        const TSharedPtr<FJsonObject>* NodeJSONObj;
        check(NodeJSONValue->TryGetObject(NodeJSONObj));

        auto* NodeClass = UNStoryGraphNode::StaticClass()->GetDefaultObject<UNStoryGraphNode>()->LoadNodeClassFromJSON(*NodeJSONObj);
        auto* Block = Story->CreateBlock(GetMatchingBlockClass(NodeClass), *(*NodeJSONObj)->GetStringField(NSID::Node::ID));
        NodeClass->GetDefaultObject<UNStoryGraphNode>()->LoadBlockContentFromJSON(Block, *NodeJSONObj);
        BlockToContent.FindOrAdd(Block) = *NodeJSONObj;
    }

    // Load links
    for (auto&& BlockData : BlockToContent)
    {
        auto* NodeClass = UNStoryGraphNode::StaticClass()->GetDefaultObject<UNStoryGraphNode>()->LoadNodeClassFromJSON(BlockData.Value);
        NodeClass->GetDefaultObject<UNStoryGraphNode>()->LoadBlockLinksFromJSON(BlockData.Key, BlockData.Value);
    }

    // Load Helpers
    auto HelpersJSONArray = MainObj->GetArrayField("Helpers");
    for (auto&& HelperJSONValue : HelpersJSONArray)
    {
        const TSharedPtr<FJsonObject>* HelperJSONObj;
        check(HelperJSONValue->TryGetObject(HelperJSONObj));

        auto* GraphHelperClass = UNStoryGraphHelper::StaticClass()->GetDefaultObject<UNStoryGraphHelper>()->LoadGraphHelperClassFromJSON(*HelperJSONObj);
        auto* Helper = Story->CreateHelper(GetMatchingHelperClass(GraphHelperClass));
        GraphHelperClass->GetDefaultObject<UNStoryGraphHelper>()->LoadHelperContentFromJSON(Helper, *HelperJSONObj);
    }

    // Load finally
    LoadStoryGraph(Story);
}

UNStoryGraph* FNStoryEditor::GetActiveStoryGraph() const
{
    UNStory* ActiveStory = GetActiveStory();
    if ( StoryGraphMap.Contains(ActiveStory) )
    {
        UNStoryGraph* Graph = StoryGraphMap[ActiveStory];
        return CastChecked<UNStoryGraph>(Graph);
    };
    return nullptr;
    
}

UNStoryGraph* FNStoryEditor::GetGraphOfStory(UNStory* ParStory) const
{
    UNStoryGraph* RetGraph = nullptr;
    if ( StoryGraphMap.Contains(ParStory) )
        RetGraph = StoryGraphMap[ParStory];
    return RetGraph;
}

UNStory* FNStoryEditor::GetActiveStory() const
{
        return StoriesBeingEdited[ActiveStoryIdx];
}

TArray<UNStory*> FNStoryEditor::GetStoriesBeingEdited()
{
    check(StoriesBeingEdited.Num());
    return StoriesBeingEdited;
}

void FNStoryEditor::EditStory(UNStory* NewStory, bool bAddEditingObject /*=true*/)
{
	if (!IsValid(NewStory))
		return;

    if (StoriesBeingEdited.Num() && (GetActiveStory() == NewStory))
        return;

    if (Details)
        Details->SetBlock(nullptr);

	LoadStoryGraph(NewStory);

    bool IsPush = false;
	if (!StoriesBeingEdited.Contains(NewStory))
	{
		StoriesBeingEdited.Push(NewStory);
        IsPush = true;
	}

	for (int32 i = 0; i < StoriesBeingEdited.Num(); ++i)
	{
		if (StoriesBeingEdited[i] == NewStory)
		{
			ActiveStoryIdx = i;
			break;
		}
	}

    if ( IsPush )
    {
        GraphEditorViews.Push(CreateGraphEditorWidget(NewStory));
    }


	// Let the editor know that are editing something different
	if (bAddEditingObject)
		AddEditingObject(NewStory);

	if (TabManager.IsValid())
	{
		TabManager->FindExistingLiveTab(GraphCanvasTabID)->RemoveTabFromParent();
		TabManager->InvokeTab(GraphCanvasTabID);
	}

    //SynchroStory();

	RefreshViewport();

    if (GraphHierarchy)
        GraphHierarchy->SetSelectedAsset(GetActiveStory());

    ///Refresh blocks outliner and set its actual story to new edited story
    if (OutlinerBlocks)
    {
        OutlinerBlocks->UpdateActiveStory(GetActiveStory());
        OutlinerBlocks->RefreshOutliner();
    }

    ///Refresh assets outliner and set its actual story to new edited story 
    if (OutlinerAssets)
    {
        OutlinerAssets->UpdateActiveStory(GetActiveStory());
        OutlinerAssets->RefreshOutliner();
    }

	OnEditAsset.Broadcast(NewStory);
}

TSharedPtr<FNStoryEditor> FNStoryEditor::OpenStory(UNStory* Story, UObject* ObjectToFocus)
{
    auto StoryEditor = FUnrealNarraEditorModule::GetEditor<FNStoryEditor>(Story);
    if (!StoryEditor)
    {
        // Opening parent of story already being edited?
        TArray<UObject*> AllEditedAssets = GEditor->GetEditorSubsystem<UAssetEditorSubsystem>()->GetAllEditedAssets();
        for (auto* Object : AllEditedAssets)
            if (auto* EditedStory = Cast<UNStory>(Object))
                if (EditedStory->IsSubOf(Story))
                    { StoryEditor = FUnrealNarraEditorModule::GetEditor<FNStoryEditor>(EditedStory); break; }

        // Open new editor
        if (!StoryEditor)
        {
            // Force opening style: LastDockedWindowOrNewWindow
            auto* StyleSettings = UEditorStyleSettings::StaticClass()->GetDefaultObject<UEditorStyleSettings>();
            auto PrevOpenStyle = StyleSettings->AssetEditorOpenLocation;
            StyleSettings->AssetEditorOpenLocation = EAssetEditorOpenLocation::LastDockedWindowOrNewWindow;

            GEditor->GetEditorSubsystem<UAssetEditorSubsystem>()->OpenEditorForAsset(Story);

            // Restore opening style
            StyleSettings->AssetEditorOpenLocation = PrevOpenStyle;

            StoryEditor = FUnrealNarraEditorModule::GetEditor<FNStoryEditor>(Story);
        }
    }

    StoryEditor->EditStory(Story);

    StoryEditor->FocusWindow(ObjectToFocus);
    
    return StoryEditor;
}

TSharedPtr<SNStoryEditor> FNStoryEditor::GetActiveView() const
{
    return GraphEditorViews[ActiveStoryIdx];
}

TSharedPtr<SNDetails> FNStoryEditor::GetDetailsView() const
{
    return Details;
}

void FNStoryEditor::AddEditingObject(UObject* Object)
{
	auto* Story = Cast<UNStory>(Object);
	check(Story);

	AddUniqueEditingObject(Story);

	for (auto* Block : Story->GetBlocks())
		if (auto* StoryBlock = Cast<UNStoryBlock_Story>(Block))
			if (auto* SubStory = GetAssetFromBlock<UNStory>(StoryBlock))
				AddUniqueEditingObject(SubStory);
}

void FNStoryEditor::AddUniqueEditingObject(UObject* Object)
{
	FAssetEditorToolkit::RemoveEditingObject(Object);
	FAssetEditorToolkit::AddEditingObject(Object);
}

void FNStoryEditor::NotifyPostChange(const FPropertyChangedEvent& PropertyChangedEvent, FProperty* PropertyThatChanged)
{
    if (Details)
        Details->GetNode()->HandleExternalPropertyChange(PropertyChangedEvent, PropertyThatChanged);

	if (GetActiveView().IsValid() && PropertyChangedEvent.ChangeType != EPropertyChangeType::Interactive)
	{
		GetActiveView()->NotifyGraphChanged();
	}
}

TSharedRef<SNStoryEditor> FNStoryEditor::CreateGraphEditorWidget(UNStory* StoryBeingEdited)
{
	check(StoryBeingEdited);
	// Customize the appereance of the graph.
	FGraphAppearanceInfo AppearanceInfo;
	// The text that appears on the bottom right corner in the graph view.
    AppearanceInfo.CornerText = FText::FromString(TEXT("STORY"));
	AppearanceInfo.InstructionText = FText::FromString(TEXT("Right Click to add new nodes."));
	AppearanceInfo.CornerImage = FCoreStyle::Get().GetBrush("GenericLock");
	AppearanceInfo.ReadOnlyText = FText::FromString(TEXT("LOCKED"));

	// Bind graph events actions from the editor
	FStoryGraphEvents InEvents;
	InEvents.OnTextCommitted = FOnNodeTextCommitted::CreateSP(this, &FNStoryEditor::OnNodeTitleCommitted);
	InEvents.OnSelectionChanged = SGraphEditor::FOnSelectionChanged::CreateSP(this, &FNStoryEditor::OnSelectedNodesChanged);
	InEvents.OnNodeDoubleClicked = FSingleNodeEvent::CreateSP(this, &FNStoryEditor::OnNodeDoubleClicked);

	// Create the title bar widget
	TSharedPtr<SWidget> TitleBarWidget = SNew(SNStoryGraphTitleBar)
		.EdGraphObj(GetActiveStoryGraph())
		.StoryEditor(SharedThis(this));

    UNStory* ActiveStory = GetActiveStory();
    UNStoryGraph* Graph = GetGraphOfStory(ActiveStory);

	return SNew(SNStoryEditor)
		.AdditionalCommands(GraphEditorCommands)
		.IsEditable(true)
		.IsForbidden(false)
		.DisplayAsReadOnly(false)
		.TitleBar(TitleBarWidget)
		.Appearance(AppearanceInfo)
        .GraphToEdit(Graph)
        .GraphToDiff(nullptr)
		.GraphEvents(InEvents)
		.ShowGraphStateOverlay(true)
		.AutoExpandActionMenu(true);
}

void FNStoryEditor::CreateGraphHierarchyWidget()
{
	GraphHierarchy = SNew(SNGraphHierarchy, this)
		.AssetClass(UNStory::StaticClass());

	OnEditAsset.AddLambda([this](UObject* Asset)
	{
		GraphHierarchy->SetSelectedAsset(Asset);
	});

    RefreshHierarchy();
    GraphHierarchy->SetSelectedAsset(GetActiveStory());
}

void FNStoryEditor::BindEditorCommands()
{
	// Prevent duplicate assigns. This should never happen
	if (GraphEditorCommands.IsValid())
		return;

	GraphEditorCommands = MakeShareable(new FUICommandList);

	// Graph Editor Commands
	// Create comment node on graph. Default when you press the "C" key on the keyboard to create a comment.
	/*GraphEditorCommands->MapAction(FGraphEditorCommands::Get().CreateComment,
		FExecuteAction::CreateLambda([this]
	{
		FNewComment_StoryGraphSchemaAction CommentAction;
		CommentAction.PerformAction(StoryBeingEdited->GetGraph(), nullptr, GraphEditorView->GetPasteLocation());
	})
	);

	GraphEditorCommands->MapAction(FGenericCommands::Get().SelectAll,
		FExecuteAction::CreateLambda([this] { GraphEditorView->SelectAllNodes(); }),
		FCanExecuteAction::CreateLambda([] { return true; })
	);

	// Edit Node commands
	const auto StoryCommands = FNStoryEditorCommands::Get();
	GraphEditorCommands->MapAction(StoryCommands.ConvertSpeechSequenceNodeToSpeechNodes,
		FExecuteAction::CreateSP(this, &FNStoryEditor::OnCommandConvertSpeechSequenceNodeToSpeechNodes),
		FCanExecuteAction::CreateLambda([this]
	{
		return FNStoryEditorUtilities::CanConvertSpeechSequenceNodeToSpeechNodes(GetSelectedNodes());
	})
	);*/

	GraphEditorCommands->MapAction(FGenericCommands::Get().Delete,
		FExecuteAction::CreateSP(this, &FNStoryEditor::OnCommandDeleteSelectedNodes),
		FCanExecuteAction::CreateSP(this, &FNStoryEditor::CanDeleteNodes));

	GraphEditorCommands->MapAction(FGenericCommands::Get().Copy,
		FExecuteAction::CreateRaw(this, &FNStoryEditor::OnCommandCopySelectedNodes),
		FCanExecuteAction::CreateRaw(this, &FNStoryEditor::CanCopyNodes));

	GraphEditorCommands->MapAction(FGenericCommands::Get().Paste,
		FExecuteAction::CreateRaw(this, &FNStoryEditor::OnCommandPasteNodes),
		FCanExecuteAction::CreateRaw(this, &FNStoryEditor::CanPasteNodes));

	// Debug actions 
	GraphEditorCommands->MapAction(FGraphEditorCommands::Get().AddBreakpoint,
		FExecuteAction::CreateSP(this, &FNStoryEditor::OnAddBreakpoint),
		FCanExecuteAction::CreateSP(this, &FNStoryEditor::CanAddBreakpoint),
		FIsActionChecked(),
		FIsActionButtonVisible::CreateSP(this, &FNStoryEditor::CanAddBreakpoint)
	);

	GraphEditorCommands->MapAction(FGraphEditorCommands::Get().RemoveBreakpoint,
		FExecuteAction::CreateSP(this, &FNStoryEditor::OnRemoveBreakpoint),
		FCanExecuteAction::CreateSP(this, &FNStoryEditor::CanRemoveBreakpoint),
		FIsActionChecked(),
		FIsActionButtonVisible::CreateSP(this, &FNStoryEditor::CanRemoveBreakpoint)
	);

	GraphEditorCommands->MapAction(FGraphEditorCommands::Get().EnableBreakpoint,
		FExecuteAction::CreateSP(this, &FNStoryEditor::OnEnableBreakpoint),
		FCanExecuteAction::CreateSP(this, &FNStoryEditor::CanEnableBreakpoint),
		FIsActionChecked(),
		FIsActionButtonVisible::CreateSP(this, &FNStoryEditor::CanEnableBreakpoint)
	);

	GraphEditorCommands->MapAction(FGraphEditorCommands::Get().DisableBreakpoint,
		FExecuteAction::CreateSP(this, &FNStoryEditor::OnDisableBreakpoint),
		FCanExecuteAction::CreateSP(this, &FNStoryEditor::CanDisableBreakpoint),
		FIsActionChecked(),
		FIsActionButtonVisible::CreateSP(this, &FNStoryEditor::CanDisableBreakpoint)
	);

	GraphEditorCommands->MapAction(FGraphEditorCommands::Get().ToggleBreakpoint,
		FExecuteAction::CreateSP(this, &FNStoryEditor::OnToggleBreakpoint),
		FCanExecuteAction::CreateSP(this, &FNStoryEditor::CanToggleBreakpoint),
		FIsActionChecked(),
		FIsActionButtonVisible::CreateSP(this, &FNStoryEditor::CanToggleBreakpoint)
	);

	// Hide/Unhide nodes
	/*GraphEditorCommands->MapAction(StoryCommands.HideNodes,
		FExecuteAction::CreateRaw(this, &FNStoryEditor::OnCommandHideSelectedNodes));

	GraphEditorCommands->MapAction(StoryCommands.UnHideAllNodes,
		FExecuteAction::CreateRaw(this, &FNStoryEditor::OnCommandUnHideAllNodes));

	// Toolikit/Toolbar commands/Menu Commands
	// Undo Redo menu options
	ToolkitCommands->MapAction(FGenericCommands::Get().Undo,
		FExecuteAction::CreateSP(this, &FNStoryEditor::OnCommandUndoGraphAction));

	ToolkitCommands->MapAction(FGenericCommands::Get().Redo,
		FExecuteAction::CreateSP(this, &FNStoryEditor::OnCommandRedoGraphAction));

	// The Show primary/secondary edge buttons
	ToolkitCommands->MapAction(StoryCommands.ToggleShowPrimarySecondaryEdges,
		FExecuteAction::CreateLambda([this]
	{
		Settings->SetShowPrimarySecondaryEdges(!GetSettings().bShowPrimarySecondaryEdges);
		if (GetSettings().bShowPrimarySecondaryEdges)
		{
			StoryBeingEdited->InitialCompileStoryNodesFromGraphNodes();
		}
	}),
		FCanExecuteAction::CreateLambda([] { return true; }),
		FIsActionChecked::CreateLambda([this] { return GetSettings().bShowPrimarySecondaryEdges; })
		);

	ToolkitCommands->MapAction(StoryCommands.ToggleDrawPrimaryEdges,
		FExecuteAction::CreateLambda([this] { Settings->SetDrawPrimaryEdges(!GetSettings().bDrawPrimaryEdges); }),
		FCanExecuteAction::CreateLambda([this] { return GetSettings().bShowPrimarySecondaryEdges; }),
		FIsActionChecked::CreateLambda([this] { return GetSettings().bDrawPrimaryEdges; })
	);

	ToolkitCommands->MapAction(StoryCommands.ToggleDrawSecondaryEdges,
		FExecuteAction::CreateLambda([this] { Settings->SetDrawSecondaryEdges(!GetSettings().bDrawSecondaryEdges); }),
		FCanExecuteAction::CreateLambda([this] { return GetSettings().bShowPrimarySecondaryEdges; }),
		FIsActionChecked::CreateLambda([this] { return GetSettings().bDrawSecondaryEdges; })
	);

	// Find in All Storys
	ToolkitCommands->MapAction(FNStoryEditorCommands::Get().FindInAllStorys,
		FExecuteAction::CreateLambda([this] { SummonSearchUI(false); })
	);

	// Find in current Story
	ToolkitCommands->MapAction(FNStoryEditorCommands::Get().FindInStory,
		FExecuteAction::CreateLambda([this] { SummonSearchUI(true); })
	);*/


	const auto StoryEditorCommands = FNStoryEditorCommands::Get();
	// Toolbar Validate 
	ToolkitCommands->MapAction( StoryEditorCommands.StoryValidate,
		FExecuteAction::CreateSP( this, &FNStoryEditor::OnCommandStoryValidate ),
		FCanExecuteAction::CreateLambda([this]
		{
            return false;
		})
	);

    ToolkitCommands->MapAction(StoryEditorCommands.StoryExport,
        FExecuteAction::CreateSP(this, &FNStoryEditor::OnCommandStoryExport),
        FCanExecuteAction::CreateLambda([this]
            {
                return true;
            })
    );

    // JM Temporary?
    ToolkitCommands->MapAction(StoryEditorCommands.StoryImport,
        FExecuteAction::CreateSP(this, &FNStoryEditor::OnCommandStoryImport),
        FCanExecuteAction::CreateLambda([this]
            {
                return true;
            })
    );

}

void FNStoryEditor::ExtendMenu()
{
	TSharedPtr<FExtender> MenuExtender = MakeShareable(new FExtender);

	// Extend the Edit menu
	MenuExtender->AddMenuExtension(
		"EditHistory",
		EExtensionHook::After,
		ToolkitCommands,
		FMenuExtensionDelegate::CreateLambda([this](FMenuBuilder& MenuBuilder)
	{
		MenuBuilder.BeginSection("EditSearch", LOCTEXT("EditMenu_SearchHeading", "Search"));
		{
			//MenuBuilder.AddMenuEntry(FNStoryEditorCommands::Get().FindInStory);
			//MenuBuilder.AddMenuEntry(FNStoryEditorCommands::Get().FindInAllStorys);
		}
		MenuBuilder.EndSection();
	})
	);

	AddMenuExtender(MenuExtender);;
}

void FNStoryEditor::ExtendToolbar()
{
	TSharedPtr<FExtender> ToolbarExtender = MakeShareable(new FExtender);
	ToolbarExtender->AddToolBarExtension(
        "Asset",
		EExtensionHook::After,
		ToolkitCommands,
		FToolBarExtensionDelegate::CreateLambda([this](FToolBarBuilder& ToolbarBuilder)
	{
		ToolbarBuilder.BeginSection("StoryToolbar");
		{
			ToolbarBuilder.AddToolBarButton(FNStoryEditorCommands::Get().StoryValidate); /// Verify, Validate, Check
            ToolbarBuilder.AddToolBarButton(FNStoryEditorCommands::Get().StoryExport);
            ToolbarBuilder.AddToolBarButton(FNStoryEditorCommands::Get().StoryImport);
		}
		ToolbarBuilder.EndSection();
		ToolbarBuilder.BeginSection("Debugger");
		{
		/*	ToolbarBuilder.AddToolBarButton(FNDebuggerCommands::Get().BackOver);
			ToolbarBuilder.AddToolBarButton(FNDebuggerCommands::Get().BackInto);
			ToolbarBuilder.AddToolBarButton(FNDebuggerCommands::Get().ForwardInto);
			ToolbarBuilder.AddToolBarButton(FNDebuggerCommands::Get().ForwardOver);
			ToolbarBuilder.AddToolBarButton(FNDebuggerCommands::Get().StepOut);*/
		}
		ToolbarBuilder.EndSection();
		ToolbarBuilder.BeginSection("World");
		{
			ToolbarBuilder.AddToolBarButton(FNDebuggerCommands::Get().PausePlaySession);
			ToolbarBuilder.AddToolBarButton(FNDebuggerCommands::Get().ResumePlaySession);
			ToolbarBuilder.AddToolBarButton(FNDebuggerCommands::Get().StopPlaySession);
		}
		ToolbarBuilder.EndSection();
	})
	);

	AddToolbarExtender(ToolbarExtender);
}

TSharedRef<SDockTab> FNStoryEditor::SpawnTab_GraphCanvas(const FSpawnTabArgs& Args)
{
	check(Args.GetTabId() == GraphCanvasTabID);

	return SNew(SDockTab)
		.Label(LOCTEXT("StoryGraphCanvasTiele", "Viewport"))
		[
			GetActiveView().ToSharedRef()
		];
}

TSharedRef<SDockTab> FNStoryEditor::SpawnTab_Validate (const FSpawnTabArgs& Args)
{
	check(Args.GetTabId() == ValidateTabId);

	return SNew(SDockTab)
		.Label(LOCTEXT("ValidateTitle", "Validate"))
		[
			//CompilerResults.ToSharedRef()
			SNew(STextBlock).Text(FText::FromString("Coming soon"))
		];
}

TSharedRef<SDockTab> FNStoryEditor::SpawnTab_Outliner(const FSpawnTabArgs & Args)
{
    OutlinerBlocks = SNew(SNOutliner);
    OutlinerBlocks->SetShowBlocks(true);
    OutlinerBlocks->SetActiveStory(GetActiveStory());
    OutlinerBlocks->RefreshOutliner();
    OutlinerBlocks->SetContextEditor(this);

    return SNew(SDockTab)
        .Label(FText::AsCultureInvariant(TEXT("Nodes Outliner")))
        [
            OutlinerBlocks.ToSharedRef()
        ];
}

TSharedRef<SDockTab> FNStoryEditor::SpawnTab_Objectives(const FSpawnTabArgs & Args)
{
     OutlinerObjectives = SNew(SOutlinerHierarchy);


    return SNew(SDockTab)
        .Label(FText::AsCultureInvariant(TEXT("Objectives")))
        [
             OutlinerObjectives.ToSharedRef()
        ];
}

TSharedRef<SDockTab> FNStoryEditor::SpawnTab_Assets(const FSpawnTabArgs& Args)
{

    OutlinerAssets = SNew(SNOutliner);
    OutlinerAssets->SetShowBlocks(false);
    OutlinerAssets->SetActiveStory(GetActiveStory());
    OutlinerAssets->RefreshOutliner();

    return SNew(SDockTab)
        .Label(FText::AsCultureInvariant(TEXT("Assets Outliner")))
        [
            OutlinerAssets.ToSharedRef()
        ];
}

TSharedRef<SDockTab> FNStoryEditor::SpawnTab_Debugger(const FSpawnTabArgs & Args)
{
	check(Args.GetTabId() == DebugTabId);

	TSharedRef<SDockTab> SpawnedTab = SNew(SDockTab)
		.TabRole(ETabRole::NomadTab);

	SpawnedTab->SetContent(SNew(SNDebuggerView));

	return SpawnedTab;
}

TSharedRef<SDockTab> FNStoryEditor::SpawnTab_Details(const FSpawnTabArgs& Args)
{
    check(Args.GetTabId() == DetailsTabId);

    TSharedRef<SDockTab> SpawnedTab = SNew(SDockTab)
        .TabRole(ETabRole::NomadTab);

    SpawnedTab->SetContent(SAssignNew(Details, SNDetails, this));

    return SpawnedTab;
}

TSharedRef<SDockTab> FNStoryEditor::SpawnTab_StoryHierarchy(const FSpawnTabArgs& Args)
{
    check(Args.GetTabId() == StoryHierarchyTabId);

    TSharedRef<SDockTab> SpawnedTab = SNew(SDockTab)
        .TabRole(ETabRole::NomadTab);

    CreateGraphHierarchyWidget();

    SpawnedTab->SetContent(GraphHierarchy.ToSharedRef());

    return SpawnedTab;
}

TSharedRef<SDockTab> FNStoryEditor::SpawnTab_Intercom(const FSpawnTabArgs& Args)
{
    check(Args.GetTabId() == IntercomTabId);
    bIntercomInitialized = false;

    SAssignNew(Intercom, SWebBrowserView)
        .InitialURL("http://www.e-try.com/black.htm")
        .OnLoadCompleted_Lambda([this]()
        {
            if (!bIntercomInitialized)
            {
                bIntercomInitialized = true;
                Intercom->ExecuteJavascript(
                    "window.intercomSettings = {"
                        "app_id: 'awdngbdk'"
                    "};"
                    
                    "var icom = function() {"
                        "icom.c(arguments);"
                    "};"

                    "icom.q = [];"
                    "icom.c = function(args) {"
                        "icom.q.push(args);"
                    "};"

                    "window.Intercom = icom;"

                    "var scr = document.createElement('script');"
                    "scr.type = 'text/javascript';"
                    "scr.async = true;"
                    "scr.src = 'https://widget.intercom.io/widget/' + window.intercomSettings.app_id;"
                    "document.body.append(scr);"
                    "icom('show');"
                );
            }
        });

    return SNew(SDockTab)
        .TabRole(ETabRole::NomadTab)
        [
            Intercom.ToSharedRef()
        ];
}

void FNStoryEditor::OnCommandUndoGraphAction() const
{
	constexpr bool bCanRedo = true;
	if (!GEditor->UndoTransaction(bCanRedo))
	{
		const FText TransactionName = GEditor->Trans->GetUndoContext(true).Title;
		UE_LOG(LogNarra, Warning, TEXT("Undo Transaction with Name = `%s` failed"), *TransactionName.ToString());
	}
}

void FNStoryEditor::OnCommandRedoGraphAction() const
{
	// Clear selection, to avoid holding refs to nodes that go away
	ClearViewportSelection();
	if (!GEditor->RedoTransaction())
	{
		const FText TransactionName = GEditor->Trans->GetUndoContext(true).Title;
		UE_LOG(LogNarra, Warning, TEXT("Redo Transaction with Name = `%s` failed"), *TransactionName.ToString());
	}
}

void FNStoryEditor::OnCommandDeleteSelectedNodes() const
{
	const FScopedTransaction Transaction(LOCTEXT("StoryEditRemoveSelectedNode", "Story Editor: Remove Node"));
	verify(GetActiveStory()->Modify());

	const TSet<UObject*> SelectedNodes = GetSelectedNodes();
	UNStoryGraph* StoryGraph = GetActiveStoryGraph();
	verify(StoryGraph->Modify());

	// Unselect nodes we are about to delete
	ClearViewportSelection();

	bool bNodeDeleted = false;
    bool bSelectionIncludesEnd = false;
    for (auto* Node : SelectedNodes)
        if (Cast<UNStoryGraphNode_End>(Node))
            bSelectionIncludesEnd = true;

    if (bSelectionIncludesEnd)
    {
        bool bAccepted = GWarn->YesNof(FText::FromString(FString::Printf(
            TEXT("One or more nodes you selected are End nodes. Removing them will modify all matching Story nodes in other Stories. Continue?"))));

        bSelectionIncludesEnd &= bAccepted;
    }

	for (UObject* NodeObject : SelectedNodes)
	{
		UEdGraphNode* SelectedNode = CastChecked<UEdGraphNode>(NodeObject);
		if (!SelectedNode->CanUserDeleteNode())
			continue;

        if (Cast<UNStoryGraphNode_End>(SelectedNode) && !bSelectionIncludesEnd)
            continue;

		bNodeDeleted = StoryGraph->RemoveGraphNode(SelectedNode);
	}

	//StoryBeingEdited->EnableCompileStory();
	if (bNodeDeleted)
	{
		//StoryBeingEdited->CompileStoryNodesFromGraphNodes();
		GetActiveStory()->PostEditChange();
		GetActiveStory()->MarkPackageDirty();
		RefreshViewport();
	}
}

bool FNStoryEditor::CanDeleteNodes() const
{
	const TSet<UObject*>& SelectedNodes = GetSelectedNodes();

	bool bCanUserDeleteNode = false;

	if (IsActiveStoryEditorEditable() && SelectedNodes.Num() > 0)
	{
		bCanUserDeleteNode = true;
	}

	// Return false if only root node is selected, as it can't be deleted
	if (SelectedNodes.Num() == 1)
	{
		//const UObject* SelectedNode = *GetFirstSetElement(SelectedNodes);
		//return !SelectedNode->IsA(UNStoryGraphNode_Root::StaticClass());
	}

	return bCanUserDeleteNode;
}

void FNStoryEditor::OnCommandCopySelectedNodes() const
{
	// Export the selected nodes and place the text on the clipboard
	TSet<UObject*> SelectedNodes = GetSelectedNodes();

    // Exclude start node.
    for (auto* Object : SelectedNodes)
        if (Object->IsA(UNStoryGraphNode_Start::StaticClass()))
            if (SelectedNodes.Remove(Object))
                break;

    // Early return.
    if (!SelectedNodes.Num())
        return FPlatformApplicationMisc::ClipboardCopy(TEXT(""));

    TSharedPtr<FJsonObject> JSONObjMain = MakeShareable(new FJsonObject);

    TArray<TSharedPtr<FJsonValue>> NodesArray;
    TArray<TSharedPtr<FJsonValue>> HelpersArray;
    for (auto* Node : SelectedNodes)
    {
        if (auto* StoryNode = Cast<UNStoryGraphNode>(Node))
        {
            TSharedPtr<FJsonObject> JSONObject = MakeShareable(new FJsonObject);
            StoryNode->SaveToJSON(StoryNode->GetBlock(), *JSONObject);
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

    FString TextToSave = "";
    TSharedRef<TJsonWriter<TCHAR, TPrettyJsonPrintPolicy<TCHAR>>> JsonWriter = TJsonWriterFactory<TCHAR, TPrettyJsonPrintPolicy<TCHAR>>::Create(&TextToSave);
    FJsonSerializer::Serialize((JSONObjMain.ToSharedRef()), JsonWriter);

	// Copy to clipboard
	FPlatformApplicationMisc::ClipboardCopy(*TextToSave);
}

bool FNStoryEditor::CanCopyNodes() const
{
	if (!IsActiveStoryEditorEditable())
		return false;

	// If any of the nodes can be duplicated then we should allow copying
	for (UObject* Object : GetSelectedNodes())
	{
		UEdGraphNode* Node = Cast<UEdGraphNode>(Object);
		if (Node && Node->CanDuplicateNode())
		{
			return true;
		}
	}

	return false;
}

void FNStoryEditor::OnCommandPasteNodes()
{
	PasteNodesHere(GetActiveView()->GetPasteLocation());
}

void FNStoryEditor::PasteNodesHere(const FVector2D& Location)
{
    // Grab the text to paste from the clipboard.
    FString TextToImport;
    FPlatformApplicationMisc::ClipboardPaste(TextToImport);
    auto MainObj = ParseJSON(TextToImport);
    if (!MainObj.IsValid())
        return;

    auto* Story = GetActiveStory();

	// Undo/Redo support
	const FScopedTransaction Transaction(FGenericCommands::Get().Paste->GetDescription());
	UNStoryGraph* StoryGraph = GetActiveStoryGraph();
	verify(Story->Modify());
	verify(StoryGraph->Modify());

	StoryGraph->bIsPastingNodes = true;

	// Clear the selection set (newly pasted stuff will be selected)
	ClearViewportSelection();

    // Step 0. Import from JSON
    TArray<UNStoryBlock*> AddedBlocks;
    TArray<UNStoryHelper*> AddedHelpers;
    TMap<UNStoryBlock*, TSharedPtr<FJsonObject>> BlockToContent;

    // Create blocks.
    auto NodesJSONArray = MainObj->GetArrayField("Nodes");
    for (auto&& NodeJSONValue : NodesJSONArray)
    {
        const TSharedPtr<FJsonObject>* NodeJSONObj;
        check(NodeJSONValue->TryGetObject(NodeJSONObj));

        auto* NodeClass = UNStoryGraphNode::StaticClass()->GetDefaultObject<UNStoryGraphNode>()->LoadNodeClassFromJSON(*NodeJSONObj);
        if (NodeClass == UNStoryGraphNode_Start::StaticClass())
            continue;

        auto* Block = Story->CreateBlock(GetMatchingBlockClass(NodeClass));
        NodeClass->GetDefaultObject<UNStoryGraphNode>()->LoadBlockContentFromJSON(Block, *NodeJSONObj);
        BlockToContent.FindOrAdd(Block) = *NodeJSONObj;
        AddedBlocks.Push(Block);
    }

    // Load links
    for (auto&& BlockData : BlockToContent)
    {
        auto& NodeJSON = BlockData.Value;

        // In links
        auto InLinksArray = NodeJSON->GetArrayField(NSID::Node::IN_LINKS);
        TArray<FNStoryBlockLink> InLinks;

        for (auto&& InLinkData : InLinksArray)
        {
            const TSharedPtr<FJsonObject>* InLinkObj;
            InLinkData->TryGetObject(InLinkObj);

            FString LinkedBlockName = (*InLinkObj)->GetStringField(NSID::Node::Link::LINKED_NODE_ID);
            UNStoryBlock* LinkedBlock = nullptr;
            for (auto&& BlockData2 : BlockToContent)
                if (BlockData2.Value->GetStringField(NSID::Node::ID) == LinkedBlockName)
                    LinkedBlock = BlockData2.Key;

            if (!LinkedBlock)
                continue;

            int32 PinIdx = (*InLinkObj)->GetNumberField(NSID::Node::Link::PIN_IDX);
            int32 LinkedPinIdx = (*InLinkObj)->GetNumberField(NSID::Node::Link::LINKED_PIN_IDX);

            InLinks.Add({ LinkedBlock, PinIdx, LinkedPinIdx });
        }

        // Out links
        auto OutLinksArray = NodeJSON->GetArrayField(NSID::Node::OUT_LINKS);
        TArray<FNStoryBlockLink> OutLinks;

        for (auto&& OutLinkData : OutLinksArray)
        {
            const TSharedPtr<FJsonObject>* OutLinkObj;
            OutLinkData->TryGetObject(OutLinkObj);

            FString LinkedBlockName = (*OutLinkObj)->GetStringField(NSID::Node::Link::LINKED_NODE_ID);
            UNStoryBlock* LinkedBlock = nullptr;
            for (auto&& BlockData2 : BlockToContent)
                if (BlockData2.Value->GetStringField(NSID::Node::ID) == LinkedBlockName)
                    LinkedBlock = BlockData2.Key;

            if (!LinkedBlock)
                continue;

            int32 PinIdx = (*OutLinkObj)->GetNumberField(NSID::Node::Link::PIN_IDX);
            int32 LinkedPinIdx = (*OutLinkObj)->GetNumberField(NSID::Node::Link::LINKED_PIN_IDX);

            OutLinks.Add({ LinkedBlock, PinIdx, LinkedPinIdx });
        }

        // Set to block
        BlockData.Key->SetLinks(InLinks, OutLinks);
    }

    // Load Helpers
    auto HelpersJSONArray = MainObj->GetArrayField("Helpers");
    for (auto&& HelperJSONValue : HelpersJSONArray)
    {
        const TSharedPtr<FJsonObject>* HelperJSONObj;
        check(HelperJSONValue->TryGetObject(HelperJSONObj));

        auto* GraphHelperClass = UNStoryGraphHelper::StaticClass()->GetDefaultObject<UNStoryGraphHelper>()->LoadGraphHelperClassFromJSON(*HelperJSONObj);
        auto* Helper = Story->CreateHelper(GetMatchingHelperClass(GraphHelperClass));
        GraphHelperClass->GetDefaultObject<UNStoryGraphHelper>()->LoadHelperContentFromJSON(Helper, *HelperJSONObj);
        AddedHelpers.Push(Helper);
    }

    FVector2D AvgNodePosition(0.0f, 0.0f);

	// Step 1. Calculate average position
	for (auto* Block : AddedBlocks)
        AvgNodePosition += Block->GetEditorLocation();

    for (auto* Helper : AddedHelpers)
        AvgNodePosition += Helper->GetPosition();

    AvgNodePosition /= (AddedBlocks.Num() + AddedHelpers.Num());

    TArray<UNStoryGraphNode*> CreatedNodes;
    TArray<UEdGraphNode*> DirtyLinkedNodes;

    // Step 2. Fixup position, select and load
    // Blocks
    for (auto* Block : AddedBlocks)
    {
        FVector2D NewPos = (FVector2D(Block->GetEditorLocation().X, Block->GetEditorLocation().Y) - AvgNodePosition) + Location;
        Block->SetEditorLocation({(int32)NewPos.X, (int32)NewPos.Y});
        auto* NewNode = GetActiveStoryGraph()->LoadStoryBlock(Block);
        CreatedNodes.Add(NewNode);
        GetActiveView()->SetNodeSelection(NewNode, true);
    }
    // Helpers
    for (auto* Helper : AddedHelpers)
    {
        FVector2D NewPos = (FVector2D(Helper->GetPosition().X, Helper->GetPosition().Y) - AvgNodePosition) + Location;
        Helper->SetPosition({ (int32)NewPos.X, (int32)NewPos.Y });
        auto* NewNode = GetActiveStoryGraph()->LoadStoryHelper(Helper);
        GetActiveView()->SetNodeSelection(NewNode, true);
    }

    // Step 3. Load node links
    for (auto* NewNode : CreatedNodes)
        if (NewNode->LoadLinksFromBlock())
            DirtyLinkedNodes.Push(NewNode);

	// Notify objects of change
	RefreshViewport();
	GetActiveStory()->PostEditChange();
	GetActiveStory()->MarkPackageDirty();

	StoryGraph->bIsPastingNodes = false;

    for (auto* Node : DirtyLinkedNodes)
        Node->NodeConnectionListChanged();
}

bool FNStoryEditor::CanPasteNodes() const
{
	if (!IsActiveStoryEditorEditable())
		return false;

	FString ClipboardContent;
	FPlatformApplicationMisc::ClipboardPaste(ClipboardContent);

    return !ClipboardContent.IsEmpty();
}

// debugger commands
void FNStoryEditor::OnEnableBreakpoint()
{
	const FGraphPanelSelectionSet SelectedNodes = GetSelectedNodes();
	for (FGraphPanelSelectionSet::TConstIterator NodeIt(SelectedNodes); NodeIt; ++NodeIt)
	{
		UNStoryGraphNode* SelectedNode = Cast<UNStoryGraphNode>(*NodeIt);
		if (SelectedNode && SelectedNode->GetBlock()->GetBreakpointStatus() == UNStoryBlock::ENBreakpointState::Disabled)
		{
			SelectedNode->GetBlock()->SetBreakPointStatus(UNStoryBlock::ENBreakpointState::Enabled);
			//Debugger->OnBreakpointAdded(SelectedNode);
		}
	}
}

bool FNStoryEditor::CanEnableBreakpoint() const
{
	const FGraphPanelSelectionSet SelectedNodes = GetSelectedNodes();
	for (FGraphPanelSelectionSet::TConstIterator NodeIt(SelectedNodes); NodeIt; ++NodeIt)
	{
		UNStoryGraphNode* SelectedNode = Cast<UNStoryGraphNode>(*NodeIt);
		if (SelectedNode &&  SelectedNode->GetBlock()->GetBreakpointStatus() == UNStoryBlock::ENBreakpointState::Disabled)
		{
			return true;
		}
	}

	return false;
}

void FNStoryEditor::OnDisableBreakpoint()
{
	const FGraphPanelSelectionSet SelectedNodes = GetSelectedNodes();
	for (FGraphPanelSelectionSet::TConstIterator NodeIt(SelectedNodes); NodeIt; ++NodeIt)
	{
		UNStoryGraphNode* SelectedNode = Cast<UNStoryGraphNode>(*NodeIt);
		if (SelectedNode && SelectedNode->GetBlock()->GetBreakpointStatus() == UNStoryBlock::ENBreakpointState::Enabled)
		{
			SelectedNode->GetBlock()->SetBreakPointStatus(UNStoryBlock::ENBreakpointState::Disabled);
			//Debugger->OnBreakpointRemoved(SelectedNode);
		}
	}
}

bool FNStoryEditor::CanDisableBreakpoint() const
{
	const FGraphPanelSelectionSet SelectedNodes = GetSelectedNodes();
	for (FGraphPanelSelectionSet::TConstIterator NodeIt(SelectedNodes); NodeIt; ++NodeIt)
	{
		UNStoryGraphNode* SelectedNode = Cast<UNStoryGraphNode>(*NodeIt);
		if (SelectedNode && SelectedNode->GetBlock()->GetBreakpointStatus() == UNStoryBlock::ENBreakpointState::Enabled)
		{
			return true;
		}
	}

	return false;
}

void FNStoryEditor::OnAddBreakpoint()
{
	const FGraphPanelSelectionSet SelectedNodes = GetSelectedNodes();
	for (FGraphPanelSelectionSet::TConstIterator NodeIt(SelectedNodes); NodeIt; ++NodeIt)
	{
		UNStoryGraphNode* SelectedNode = Cast<UNStoryGraphNode>(*NodeIt);
		if (SelectedNode && SelectedNode->GetBlock()->GetBreakpointStatus() == UNStoryBlock::ENBreakpointState::None)
		{
			SelectedNode->GetBlock()->SetBreakPointStatus(UNStoryBlock::ENBreakpointState::Enabled);
			//Debugger->OnBreakpointAdded(SelectedNode);
		}
	}
}

bool FNStoryEditor::CanAddBreakpoint() const
{
	const FGraphPanelSelectionSet SelectedNodes = GetSelectedNodes();
	for (FGraphPanelSelectionSet::TConstIterator NodeIt(SelectedNodes); NodeIt; ++NodeIt)
	{
		UNStoryGraphNode* SelectedNode = Cast<UNStoryGraphNode>(*NodeIt);
		if (SelectedNode && SelectedNode->GetBlock()->GetBreakpointStatus() == UNStoryBlock::ENBreakpointState::None)
		{
			return true;
		}
	}

	return false;
}

void FNStoryEditor::OnRemoveBreakpoint()
{
	const FGraphPanelSelectionSet SelectedNodes = GetSelectedNodes();
	for (FGraphPanelSelectionSet::TConstIterator NodeIt(SelectedNodes); NodeIt; ++NodeIt)
	{
		UNStoryGraphNode* SelectedNode = Cast<UNStoryGraphNode>(*NodeIt);
		if (SelectedNode && SelectedNode->GetBlock()->GetBreakpointStatus() != UNStoryBlock::ENBreakpointState::None)
		{
			SelectedNode->GetBlock()->SetBreakPointStatus(UNStoryBlock::ENBreakpointState::None);
			//Debugger->OnBreakpointRemoved(SelectedNode);
		}
	}
}

bool FNStoryEditor::CanRemoveBreakpoint() const
{
	const FGraphPanelSelectionSet SelectedNodes = GetSelectedNodes();
	for (FGraphPanelSelectionSet::TConstIterator NodeIt(SelectedNodes); NodeIt; ++NodeIt)
	{
		UNStoryGraphNode* SelectedNode = Cast<UNStoryGraphNode>(*NodeIt);
		if (SelectedNode && SelectedNode->GetBlock()->GetBreakpointStatus() != UNStoryBlock::ENBreakpointState::None)
		{
			return true;
		}
	}

	return false;
}

void FNStoryEditor::BindDebuggerToolbarCommands()
{
	const FNDebuggerCommands& Commands = FNDebuggerCommands::Get();
	//TSharedRef<NGraphDebugger> DebuggerOb = Debugger.ToSharedRef();

	/*ToolkitCommands->MapAction(
		Commands.BackOver,
		FExecuteAction::CreateSP(DebuggerOb, &NGraphDebugger::StepBackOver),
		FCanExecuteAction::CreateSP(DebuggerOb, &NGraphDebugger::CanStepBackOver));

	ToolkitCommands->MapAction(
		Commands.BackInto,
		FExecuteAction::CreateSP(DebuggerOb, &NGraphDebugger::StepBackInto),
		FCanExecuteAction::CreateSP(DebuggerOb, &NGraphDebugger::CanStepBackInto));

	ToolkitCommands->MapAction(
		Commands.ForwardInto,
		FExecuteAction::CreateSP(DebuggerOb, &NGraphDebugger::StepForwardInto),
		FCanExecuteAction::CreateSP(DebuggerOb, &NGraphDebugger::CanStepForwardInto));

	ToolkitCommands->MapAction(
		Commands.ForwardOver,
		FExecuteAction::CreateSP(DebuggerOb, &NGraphDebugger::StepForwardOver),
		FCanExecuteAction::CreateSP(DebuggerOb, &NGraphDebugger::CanStepForwardOver));

	ToolkitCommands->MapAction(
		Commands.StepOut,
		FExecuteAction::CreateSP(DebuggerOb, &NGraphDebugger::StepOut),
		FCanExecuteAction::CreateSP(DebuggerOb, &NGraphDebugger::CanStepOut));*/

	ToolkitCommands->MapAction(
		Commands.PausePlaySession,
		FExecuteAction::CreateStatic(&NGraphDebugger::PausePlaySession),
		FCanExecuteAction::CreateStatic(&NGraphDebugger::IsPlaySessionRunning),
		FIsActionChecked(),
		FIsActionButtonVisible::CreateStatic(&NGraphDebugger::IsPlaySessionRunning));

	ToolkitCommands->MapAction(
		Commands.ResumePlaySession,
		FExecuteAction::CreateStatic(&NGraphDebugger::ResumePlaySession),
		FCanExecuteAction::CreateStatic(&NGraphDebugger::IsPlaySessionPaused),
		FIsActionChecked(),
		FIsActionButtonVisible::CreateStatic(&NGraphDebugger::IsPlaySessionPaused));

	ToolkitCommands->MapAction(
		Commands.StopPlaySession,
		FExecuteAction::CreateStatic(&NGraphDebugger::StopPlaySession),
		FCanExecuteAction::CreateStatic(&NGraphDebugger::IsPIESimulating),
		FIsActionChecked(),
		FIsActionButtonVisible::CreateStatic(&NGraphDebugger::IsPIESimulating));
}

void FNStoryEditor::OnToggleBreakpoint()
{
	const FGraphPanelSelectionSet SelectedNodes = GetSelectedNodes();
	for (FGraphPanelSelectionSet::TConstIterator NodeIt(SelectedNodes); NodeIt; ++NodeIt)
	{
		UNStoryGraphNode* SelectedNode = Cast<UNStoryGraphNode>(*NodeIt);
		if (SelectedNode)
		{
			if (SelectedNode->GetBlock()->GetBreakpointStatus() != UNStoryBlock::ENBreakpointState::None)
			{
				SelectedNode->GetBlock()->SetBreakPointStatus(UNStoryBlock::ENBreakpointState::None);
				//Debugger->OnBreakpointRemoved(SelectedNode);
			}
			else
			{
				SelectedNode->GetBlock()->SetBreakPointStatus(UNStoryBlock::ENBreakpointState::Enabled);
				//Debugger->OnBreakpointAdded(SelectedNode);
			}
		}
	}
}

bool FNStoryEditor::CanToggleBreakpoint() const
{
	const FGraphPanelSelectionSet SelectedNodes = GetSelectedNodes();
	for (FGraphPanelSelectionSet::TConstIterator NodeIt(SelectedNodes); NodeIt; ++NodeIt)
	{
		UNStoryGraphNode* SelectedNode = Cast<UNStoryGraphNode>(*NodeIt);
		if (SelectedNode)
		{
			return true;
		}
	}

	return false;
}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Main method validating story graph called on user click toolbar button "Validate"
void FNStoryEditor::OnCommandStoryValidate() 
{

	UNStory* Story = GetActiveStory();

	FMessageLog BlueprintLog("BlueprintLog");
	   
	FFormatNamedArguments Arguments;
	//Arguments.Add(TEXT("BlueprintName"), FText::FromString(BlueprintObj->GetName()));
	Arguments.Add(TEXT("BlueprintName"), FText::FromString(Story->GetName()));
	BlueprintLog.NewPage(FText::Format(LOCTEXT("CompilationPageLabel", "Compile {BlueprintName}"), Arguments));

	

	FCompilerResultsLog LogResults;
	//LogResults.SetSourcePath(BlueprintObj->GetPathName());
	LogResults.SetSourcePath ("aaa");
	LogResults.BeginEvent(TEXT("Compile"));
	//LogResults.bLogDetailedResults = GetDefault<UBlueprintEditorSettings>()->bShowDetailedCompileResults;
	LogResults.bLogDetailedResults = false;
	//LogResults.EventDisplayThresholdMs = GetDefault<UBlueprintEditorSettings>()->CompileEventDisplayThresholdMs;
	LogResults.EventDisplayThresholdMs = 1500;
	////EBlueprintCompileOptions CompileOptions = EBlueprintCompileOptions::None;
	////if (bSaveIntermediateBuildProducts)
	////{
	////	CompileOptions |= EBlueprintCompileOptions::SaveIntermediateProducts;
	////}
	////FKismetEditorUtilities::CompileBlueprint(BlueprintObj, CompileOptions, &LogResults);

    NGraphValidatorManager GraphValidatorManager(this);
    GraphValidatorManager.ValidateStory (Story, &LogResults);

	///////////////////////////////// WYWALIC PO STRORZENIU PLIKU GRAPHVALIDATOR.cpp/.h   FNStoryEditor::ValidateStory (story, &LogResults);

	LogResults.EndEvent();

	//const bool bForceMessageDisplay = ((LogResults.NumWarnings > 0) || (LogResults.NumErrors > 0)) && !BlueprintObj->bIsRegeneratingOnLoad;
	const bool bForceMessageDisplay = ((LogResults.NumWarnings > 0) || (LogResults.NumErrors > 0)); // && !BlueprintObj->bIsRegeneratingOnLoad;
	//DumpMessagesToCompilerLog(LogResults.Messages, bForceMessageDisplay);
	{
		//void FBlueprintEditor::DumpMessagesToCompilerLog(const TArray<TSharedRef<FTokenizedMessage>>& Messages, bool bForceMessageDisplay)
		{
			CompilerResultsListing->ClearMessages();

			// Note we dont mirror to the output log here as the compiler already does that
			CompilerResultsListing->AddMessages (LogResults.Messages, true);

			//if (!bEditorMarkedAsClosed && bForceMessageDisplay && GetCurrentMode() == FBlueprintEditorApplicationModes::StandardBlueprintEditorMode)
			//{
				//TabManager->InvokeTab (FBlueprintEditorTabs::CompilerResultsID);
				TabManager->InvokeTab (ValidateTabId); //(FName("AToPies"));
			//}
		}
	}

	//UBlueprintEditorSettings const* BpEditorSettings = GetDefault<UBlueprintEditorSettings> ();
	//if ((LogResults.NumErrors > 0) && BpEditorSettings->bJumpToNodeErrors)
	//{
		//if (UEdGraphNode* NodeWithError = BlueprintEditorImpl::FindNodeWithError (LogResults))
		//{
		//	JumpToNode (NodeWithError, /*bRequestRename =*/false);
		//}
	//}

	//if (BlueprintObj->UpgradeNotesLog.IsValid ())
	//{
		//CompilerResultsListing->AddMessages (BlueprintObj->UpgradeNotesLog->Messages);
	//}

	//AppendExtraCompilerResults (CompilerResultsListing);

	// send record when player clicks compile and send the result
	// this will make sure how the users activity is
	//AnalyticsTrackCompileEvent (BlueprintObj, LogResults.NumErrors, LogResults.NumWarnings);


	/// BlueprintEditor.cpp : 3263
}

void FNStoryEditor::OnCommandStoryExport()
{
    GetActiveStoryGraph()->ExportToJSONFile();
}

void FNStoryEditor::OnCommandStoryImport()
{
    FString CompleteFilePath = FPaths::ProjectSavedDir() / "JSON" / GetActiveStory()->GetName() + ".json";
    if (!FPlatformFileManager::Get().GetPlatformFile().FileExists(*CompleteFilePath))
    {
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Blue, TEXT("Could not Find File"));
        return;
    }

    FString FileData;
    FFileHelper::LoadFileToString(FileData, *CompleteFilePath);

    FScopedTransaction const Transaction(LOCTEXT("StoryImportOp", "Import Story from Json"));
    GetActiveStoryGraph()->Modify();
    GetActiveStory()->Modify();

    LoadStoryGraph(GetActiveStory()->GetName(), ParseJSON(FileData));
}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Click on log validate
void FNStoryEditor::OnLogTokenClicked (const TSharedRef<IMessageToken>& Token)
{
/*	if (Token->GetType() == EMessageToken::Object)
	{
		const TSharedRef<FUObjectToken> UObjectToken = StaticCastSharedRef<FUObjectToken>(Token);
		if (UObjectToken->GetObject().IsValid())
		{
			JumpToHyperlink(UObjectToken->GetObject().Get());
		}
	}
	else if (Token->GetType() == EMessageToken::EdGraph)
	{
		const TSharedRef<FEdGraphToken> EdGraphToken = StaticCastSharedRef<FEdGraphToken>(Token);
		const UEdGraphPin* PinBeingReferenced = EdGraphToken->GetPin();
		const UObject* ObjectBeingReferenced = EdGraphToken->GetGraphObject();
		if (PinBeingReferenced)
		{
			JumpToPin(PinBeingReferenced);
		}
		else if (ObjectBeingReferenced)
		{
			JumpToHyperlink(ObjectBeingReferenced);
		}
	}
*/
}


void FNStoryEditor::OnSelectedNodesChanged(const TSet<UObject*>& NewSelection) const
{
	TArray<UObject*> ViewSelection;

	if (NewSelection.Num())
	{
		for (UObject* Selected : NewSelection)
		{
			ViewSelection.Add(Selected);
		}
        
        auto* StoryNode = Cast<UNStoryGraphNode>(*NewSelection.CreateConstIterator());
        if (!StoryNode)
            return;

        if (Details)
            Details->SetNode(StoryNode);
	}
	else
	{
		// Nothing selected, view the properties of this Story.
		ViewSelection.Add(GetActiveStory());

        if (Details)
            Details->SetNode(nullptr);
	}
}

void FNStoryEditor::OnNodeTitleCommitted(const FText& NewText, ETextCommit::Type CommitInfo, UEdGraphNode* NodeBeingChanged) const
{
	if (!IsValid(NodeBeingChanged))
	{
		return;
	}

	// Rename the node to the new set text.
	const FScopedTransaction Transaction(LOCTEXT("RenameNode", "Story Editor: Rename Node"));
	verify(NodeBeingChanged->Modify());
	NodeBeingChanged->OnRenameNode(NewText.ToString());
}

void FNStoryEditor::OnNodeDoubleClicked(UEdGraphNode* Node)
{
    auto* CastedNode = Cast<UNStoryGraphNode>(Node);
    if (!CastedNode)
        return;

    // Open Storyeditor?
    auto StoryAssetPath = GetInBlockAssetPath(CastedNode->GetBlock(), UNStory::StaticClass());
    if (StoryAssetPath.IsValid())
    {
        if (auto* Story = GetObjectFromPath<UNStory>(StoryAssetPath))
        {
            OpenStory(Story);
        }
    }
    else if (auto* ObjectiveBlock = Cast<UNStoryBlock_Objective>(CastedNode->GetBlock()))
    {
        if (auto* Objective = GetAssetFromBlock<UNObjective>(ObjectiveBlock))
        {
            GEditor->GetEditorSubsystem<UAssetEditorSubsystem>()->OpenEditorForAsset(Objective);
        }
    }
}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void FNStoryEditor::Synchro_Reset()
{
    LastFetch_Uri.Reset();
    LastFetch_Uri = MakeShareable<FString>(new FString());
}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void FNStoryEditor::SynchroStory()
{
    ///##### TODO: Here set fade in and lock edition


    ///##### Check if I'm log in
    auto NarraOnline = UNarraOnline::GetInstance();
    if (NarraOnline->IsLogged())
    { /// When I'm logged in, Check URI
        DoSynchroStory();
    }
    else
    {
        /// Set Story Forbidden
        SetActiveStoryEditorForbidden (true);

        ///##### Bind Login response
        //auto NarraOnline = UNarraOnline::GetInstance();
        NarraOnline->OnNarraOnlineReceived_Login.AddRaw (this, &FNStoryEditor::OnReceived_Login);
        ///##### Add Job to Task make after correct login response
        OnlineJobsLogin.Enqueue (OnlineJob::Synchro);
        ///##### Show Login Window
        const FName NarraLoginTabName("Login");
        FGlobalTabmanager::Get()->InvokeTab(NarraLoginTabName);
    };

}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void FNStoryEditor::DoSynchroStory()
{
    UNStory * ActiveStory = GetActiveStory();
    if (!ActiveStory->GetUri().IsEmpty())
    { /// URI exist - story is old
        ///##### Add Job to Task make after correct Fetch response
        OnlineJobsFetch.Enqueue (OnlineJob::CompareTime);
        /// First - get cloud version
        Synchro_FetchGraph();
        /// Second - compare modification time of local and cloud version
        /// Third - choose 
        /// Fourth - SendUpdateGraph
    }
    else
    { /// URI is empty - story is new
        Synchro_SendNewGraph();
    };

}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void FNStoryEditor::Synchro_SendNewGraph()
{
    FString RawJsonString;
    TSharedPtr<FJsonObject> JsonGraph = GetActiveStoryGraph()->ExportToJSON();
    TSharedRef<TJsonWriter<TCHAR, TPrettyJsonPrintPolicy<TCHAR>>> JsonWriter = TJsonWriterFactory<TCHAR, TPrettyJsonPrintPolicy<TCHAR>>::Create(&RawJsonString);
    FJsonSerializer::Serialize((JsonGraph.ToSharedRef()), JsonWriter);

    ///##### Add Job to Task make after correct Send New response
    OnlineJobsSendNew.Enqueue (OnlineJob::Save);
    ///##### Send json to cloud
    auto NarraOnline = UNarraOnline::GetInstance();
    NarraOnline->OnNarraOnlineReceived_PackageSendNew.AddRaw (this, &FNStoryEditor::OnReceived_PackageSendNew);
    FRequestSend RS = NarraOnline->PackageSendNew (RawJsonString);

    if (RS.IsSent)
        RequestStoryMap.Add (RS.Request, GetActiveStory());
}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void FNStoryEditor::OnReceived_PackageSendNew (TSharedPtr<IHttpRequest> Request, OnlineReturnCode Code, const FString& Msg, const FString& Id, const FString& Uri)
{
    if (RequestStoryMap.Contains(Request))
    {
        if (Code == OnlineReturnCode::Successful)
        {
            RequestStoryMap[Request]->SetUri (Uri);     /// Set uri for this story
            RequestStoryMap.Remove(Request);            /// Remove this position from Map
            /// TODO: Real save file ON HDD
            /// TODO: Fade out and unlock edition

            while (!OnlineJobsSendNew.IsEmpty())
            {
                OnlineJob Job;
                OnlineJobsSendNew.Dequeue (Job);
                switch (Job)
                {
                case OnlineJob::Save:
                    SaveAssetImpl();
                    SetActiveStoryEditorForbidden (false);
                    break;
                };
            };

        }
        else
        {
            Synchro_ShowErrorOnline(Msg);  ///TODO: maybe more information in parameters ???
            ///TODO: Should we unlock edit mode ?
        };
    };
    /// Sytuation when I do not have this request in map should be impossible

}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void FNStoryEditor::Synchro_SendUpdateGraph()
{
    FString RawJsonString;
    TSharedPtr<FJsonObject> JsonGraph = GetActiveStoryGraph()->ExportToJSON();
    TSharedRef<TJsonWriter<TCHAR, TPrettyJsonPrintPolicy<TCHAR>>> JsonWriter = TJsonWriterFactory<TCHAR, TPrettyJsonPrintPolicy<TCHAR>>::Create(&RawJsonString);
    FJsonSerializer::Serialize((JsonGraph.ToSharedRef()), JsonWriter);

    ///##### Send json to cloud
    auto NarraOnline = UNarraOnline::GetInstance();
    NarraOnline->OnNarraOnlineReceived_PackageSendUpdate.AddRaw (this, &FNStoryEditor::OnReceived_PackageSendUpdate);
    FRequestSend RS = NarraOnline->PackageSendUpdate (RawJsonString, GetActiveStory()->GetUri());

    if (RS.IsSent)
        RequestStoryMap.Add (RS.Request, GetActiveStory());
}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void FNStoryEditor::OnReceived_PackageSendUpdate (TSharedPtr<IHttpRequest> Request, OnlineReturnCode Code, const FString& Msg, const FString& Id, const FString& Uri)
{
    if (RequestStoryMap.Contains(Request))
    {
        if (Code == OnlineReturnCode::Successful)
        {
            RequestStoryMap[Request]->SetUri (Uri);     /// Set uri for this story
            RequestStoryMap.Remove(Request);            /// Remove this position from Map
            /// TODO: Real save file ON HDD
            /// TODO: Fade out and unlock edition

            while (!OnlineJobsSendUpdate.IsEmpty())
            {
                OnlineJob Job;
                OnlineJobsSendUpdate.Dequeue (Job);
                switch (Job)
                {
                case OnlineJob::Save:
                    SaveAssetImpl();
                    //SetActiveStoryEditorForbidden (false);
                    break;
                case OnlineJob::ForbiddenOff:
                    SetActiveStoryEditorForbidden (false);
                    break;
                };
            };

        }
        else
        {
            OnlineJobsSendUpdate.Empty();
            Synchro_ShowErrorOnline(Msg);
        };
    };
    /// Sytuation when I do not have this request in map should be impossible

}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void FNStoryEditor::Synchro_FetchGraph()
{
    ///##### Send json to cloud
    auto NarraOnline = UNarraOnline::GetInstance();
    NarraOnline->OnNarraOnlineReceived_PackageFetch.AddRaw (this, &FNStoryEditor::OnReceived_PackageFetch);
    FRequestSend RS = NarraOnline->PackageFetch (GetActiveStory()->GetUri());

    if (RS.IsSent)
        RequestStoryMap.Add (RS.Request, GetActiveStory());
}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void FNStoryEditor::OnReceived_PackageFetch (TSharedPtr<IHttpRequest> Request, OnlineReturnCode Code, const FString & Msg, const FString & Id, const FString & Uri, bool IsMTimeGood, int64 MTime, TSharedPtr<FJsonObject> JsonObject)
{
///TODO: I removed temporary RequestStoryMap security system of asynchronously double fetch receive - this should be done in the future
//    if (RequestStoryMap.Contains(Request))
//    {
        if (Code == OnlineReturnCode::Successful)
        {
//            RequestStoryMap[Request]->SetUri (Uri);     /// Set uri for this story
//            RequestStoryMap.Remove(Request);            /// Remove this position from Map
            LastFetch_JsonObject = JsonObject;
            LastFetch_Uri = MakeShareable<FString>(new FString(Uri));

            while (!OnlineJobsFetch.IsEmpty())
            {
                OnlineJob Job;
                OnlineJobsFetch.Dequeue (Job);
                switch (Job)
                {
                case OnlineJob::CompareTime:
                    if (!IsMTimeGood)
                    { /// Cloud Story ModTime is corrupt
                        Synchro_AskTimeOnCloudCorrupt (Request, Uri);
                    }
                    else
                    { /// Cloud Story ModTime is good
                        bool IsCloudTimeNewer = Synchro_CompareActiveStoryToCloudTime (MTime);
                        if (IsCloudTimeNewer)
                        { /// Story on Cloud is newer
                            ///TODO: Ask user what to do !!!
                            Synchro_AskTimeOnCloudIsNewer (Request, Uri);        /// RequestStoryMap release inside this function
                        }
                        else
                        { /// Active Story is newer compare to Cloud version
                            OnlineJobsSendUpdate.Enqueue (OnlineJob::Save);
                            OnlineJobsSendUpdate.Enqueue (OnlineJob::ForbiddenOff);
                            Synchro_SendUpdateGraph();
                        };
                    };
                    break;
                };
            };
        }
        else
        {
            OnlineJobsFetch.Empty();

            RequestStoryMap.Remove(Request);            /// Remove this position from Map

            LastFetch_JsonObject = nullptr;
            LastFetch_Uri->Empty();

            Synchro_ShowErrorOnline (Msg); ///TODO: maybe more information in parameters ???
        };
//    };
    /// Sytuation when I do not have this request in map should be impossible

}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool FNStoryEditor::Synchro_CompareActiveStoryToCloudTime (int64 CloudTime)
{
    /// Return true if CloudTime is newer than current ActiveStory
    FString ActiveStoryTimeStr = GetActiveStory()->GetLastModTime();
    int64 ActiveStoryTime; // FDateTime ActiveStoryTime;
    ActiveStoryTime = FCString::Atoi64(*ActiveStoryTimeStr);
    //bool IsActiveStoryTimeGood = FDateTime::ParseIso8601 (*ActiveStoryTimeStr, ActiveStoryTime);
    ///TODO: if IsActiveStoryTimeGood is false, we need to show error !!!!!!!!!!!!
    return ActiveStoryTime < CloudTime;
}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void FNStoryEditor::Synchro_AskTimeOnCloudIsNewer (TSharedPtr<IHttpRequest> Request, const FString & Uri)
{
    EAppReturnType::Type Ret = FPlatformMisc::MessageBoxExt (EAppMsgType::Type::YesNo, TEXT("Story on Cloud has newer date-time. Do you want to override it?\nSelect Yes to override Cloud version by Local version\nSelect No to override Local version by Cloud version."), TEXT("Error"));
    switch (Ret)
    {
    case EAppReturnType::Type::Yes:
        Synchro_AskTimeOnCloudIsNewer_ReceiveYes();
        break;
    case EAppReturnType::Type::No:
        Synchro_AskTimeOnCloudIsNewer_ReceiveNo (Request, Uri);
        break;
    };
    /// Clean RequestStoryMap if we do not do it before
    if (RequestStoryMap.Contains(Request))
    {
        RequestStoryMap.Remove(Request);            /// Remove this position from Map
    };

}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// User choose to overwrite story on cloud
void FNStoryEditor::Synchro_AskTimeOnCloudIsNewer_ReceiveYes()
{
    OnlineJobsSendUpdate.Enqueue (OnlineJob::Save);
    OnlineJobsSendUpdate.Enqueue (OnlineJob::ForbiddenOff);
    Synchro_SendUpdateGraph();
}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// User choose to overwrite story on hdd
void FNStoryEditor::Synchro_AskTimeOnCloudIsNewer_ReceiveNo (TSharedPtr<IHttpRequest> Request, const FString & Uri)
{
    ///##### Load Json
    LoadStoryGraph ( RequestStoryMap[Request]->GetName(), LastFetch_JsonObject);
    ///##### Update Uri
    RequestStoryMap[Request]->SetUri (Uri);     /// Set uri for this story
    RequestStoryMap.Remove(Request);            /// Remove this position from Map

    SaveAssetImpl();
    SetActiveStoryEditorForbidden (false);
}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Story on cloud have corrupt DateTime
void FNStoryEditor::Synchro_AskTimeOnCloudCorrupt (TSharedPtr<IHttpRequest> Request, const FString & Uri)
{
    EAppReturnType::Type Ret = FPlatformMisc::MessageBoxExt (EAppMsgType::Type::YesNo, TEXT("Story on Cloud has corrupted date-time. Do you want to override it?\nSelect Yes to override Cloud version by Local version\nSelect No to override Local version by Cloud version."), TEXT("Error"));
    switch (Ret)
    {
    case EAppReturnType::Type::Yes:
        Synchro_AskTimeOnCloudCorrupt_ReceiveYes();
        break;
    case EAppReturnType::Type::No:
        Synchro_AskTimeOnCloudCorrupt_ReceiveNo(Request, Uri);
        break;
    };

    /// Clean RequestStoryMap if we do not do it before
    if (RequestStoryMap.Contains(Request))
    {
        RequestStoryMap.Remove(Request);            /// Remove this position from Map
    };
}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// User choose to overwrite story on cloud
void FNStoryEditor::Synchro_AskTimeOnCloudCorrupt_ReceiveYes()
{
    OnlineJobsSendUpdate.Enqueue (OnlineJob::Save);
    OnlineJobsSendUpdate.Enqueue (OnlineJob::ForbiddenOff);
    Synchro_SendUpdateGraph();
}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// User choose to overwrite story on hdd
void FNStoryEditor::Synchro_AskTimeOnCloudCorrupt_ReceiveNo (TSharedPtr<IHttpRequest> Request, const FString & Uri)
{
    ///##### Load Json
    LoadStoryGraph (RequestStoryMap[Request]->GetName(), LastFetch_JsonObject);
    ///##### Update Uri
    RequestStoryMap[Request]->SetUri (Uri);     /// Set uri for this story
    RequestStoryMap.Remove(Request);            /// Remove this position from Map

    SaveAssetImpl();
    SetActiveStoryEditorForbidden (false);
}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void FNStoryEditor::OnReceived_Login (OnlineReturnCode Code, const FString & Msg)
{
    if (Code == OnlineReturnCode::Successful)
    {
        while (!OnlineJobsLogin.IsEmpty())
        {
            OnlineJob Job;
            OnlineJobsLogin.Dequeue (Job);
            switch (Job)
            {
            case OnlineJob::Synchro:
                DoSynchroStory();
                break;
            };
        };
    };

}

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void FNStoryEditor::Synchro_ShowErrorOnline (FString Msg)
{
    EAppReturnType::Type Ret = FPlatformMisc::MessageBoxExt (EAppMsgType::Type::Ok, *FString::Printf(TEXT("Narra Server return error:\n\n%s"), *Msg), TEXT("Error"));
}


#undef LOCTEXT_NAMESPACE