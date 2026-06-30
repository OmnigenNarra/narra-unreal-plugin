#pragma once

#include "SStoryEditor.h"
#include "EditorUndoClient.h"
#include "Toolkits/AssetEditorToolkit.h"
#include "IDetailsView.h"
#include "Misc/NotifyHook.h"

#include "Runtime/Story/NarraStory.h"
#include "Editor/Common/GraphValidatorManager.h"
#include "Editor/Story/Debugger/GraphDebugger.h"
#include "AssetTools/Public/IAssetTools.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnUpdateStoryNodes, UNStory*)
DECLARE_MULTICAST_DELEGATE_OneParam(FOnEditAsset, UObject*)

class SNStoryEditor;
class SScrollBox;
class SNOutliner;
class SOutlinerHierarchy;
struct FGraphHierarchyNode;

enum class OnlineReturnCode;
class IHttpRequest;
class SNDetails;

//////////////////////////////////////////////////////////////////////////
// FNStoryEditor
class FNStoryEditor : public FAssetEditorToolkit, public FGCObject, public FNotifyHook, public FEditorUndoClient
{
public:
	SLATE_BEGIN_ARGS(FNStoryEditor) {}
	SLATE_END_ARGS()

	FNStoryEditor();
	virtual ~FNStoryEditor();

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Statics
    static const FName GraphCanvasTabID;
    static const FName PaletteTabId;
    static const FName FindInStoryTabId;
    static const FName ValidateTabId;
    static const FName OutlinerTabId;
    static const FName DebugTabId;
    static const FName ObjectivesTabId;
    static const FName AssetsTabId;
    static const FName DetailsTabId;
    static const FName StoryHierarchyTabId;
    static const FName IntercomTabId;

    static void InitClasses();
    static UClass* GetMatchingBlockClass(UClass* NodeClass);
    static UClass* GetMatchingNodeClass(UClass* BlockClass);
    static UClass* GetMatchingHelperClass(UClass* GraphHelperClass);
    static UClass* GetMatchingGraphHelperClass(UClass* HelperClass);
    static TSharedRef<FNStoryEditor> CreateEditor(EToolkitMode::Type mode, TSharedPtr<IToolkitHost> edit_within_level_editor, UNStory*);

    static TArray<UClass*> NodeClasses;
    static TArray<UClass*> BlockClasses;
    static TArray<UClass*> HelperClasses;
    static TArray<UClass*> GraphHelperClasses;

    static FOnUpdateStoryNodes OnUpdateStoryNodes;

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Begin IToolkit interface
	virtual void RegisterTabSpawners(const TSharedRef<class FTabManager>& TabManager) override;
	virtual void UnregisterTabSpawners(const TSharedRef<class FTabManager>& TabManager) override;
	virtual FText GetBaseToolkitName() const override;
	virtual FText GetToolkitName() const override;
    virtual FName GetToolkitFName() const override { return FName(TEXT("StoryEditor")); }
    virtual FText GetToolkitToolTipText() const override { return GetToolTipTextForObject(StoriesBeingEdited[0]); }
    virtual FLinearColor GetWorldCentricTabColorScale() const override { return FLinearColor::White; }
    virtual FString GetWorldCentricTabPrefix() const override { return FString(TEXT("StoryEditor")); }
    virtual bool OnRequestClose() override;
	// End IToolkit Interface

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Begin FAssetEditorToolkit
    virtual FString GetDocumentationLink() const override { return FString(TEXT("Plugins/UnrealNarra/StoryEditor")); }
    virtual bool CanSaveAsset() const override;
    virtual bool CanSaveAssetAs() const override { return CanSaveAsset(); }
    virtual void SaveAsset_Execute() override;
    virtual void SaveAssetAs_Execute() override;
    void SaveAssetImpl();
	//~ End of FAssetEditorToolkit

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Begin IAssetEditorInstance
    virtual void FocusWindow(UObject* ObjectToFocusOn = nullptr) override;
	// End of IAssetEditorInstance

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//~ Begin FEditorUndoClient
    virtual void PostUndo(bool bSuccess) override;
    virtual void PostRedo(bool bSuccess) override;

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Begin FSerializableObject interface, FGCObject
    virtual void AddReferencedObjects(FReferenceCollector& Collector) override;
	// End FEditorUndoClient

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void Initialize(const EToolkitMode::Type Mode, const TSharedPtr<IToolkitHost>& InitToolkitHost, UNStory* InitStory);
    void EditStory(UNStory* NewStory, bool bAddEditingObject = true);

    // The Edit function
    static TSharedPtr<FNStoryEditor> OpenStory(UNStory* Story, UObject* ObjectToFocus = nullptr);

    // Getters
    class UNStoryGraph* GetActiveStoryGraph() const;
    UNStoryGraph* GetGraphOfStory(UNStory* ParStory) const;
    UNStory* GetActiveStory() const;
    TArray<UNStory*> GetStoriesBeingEdited();
    const TSet<UObject*> GetSelectedNodes() const;
    TSharedPtr<SNStoryEditor> GetActiveView() const;
    TSharedPtr<SNDetails> GetDetailsView() const;
	bool IsActiveStoryEditorEditable() const;
	bool IsActiveStoryEditorForbidden() const;

	//Setters
	void SetActiveStoryEditorEditable(bool isEditable);
	void SetActiveStoryEditorForbidden(bool isForbidden);

    // Helpers
	void ClearViewportSelection() const;
	void RefreshViewport() const;
    void Refresh();
    void JumpToObject(const UObject* Object);
    void RefreshOutliner() const;
    void RefreshHierarchy() const;
    void RefreshObjectivesHierarchy();
    UNStory* Hierarchy_GetFirstRootStory(const TArray<UNStory*>& Stories, const TArray<UNStory*>& Skiplist) const;
    void Hierarchy_InsertChildStories(TSharedPtr<FGraphHierarchyNode> Parent) const;
    void OnAssetAdded(const FAssetData&);
    void OnAssetRemoved(const FAssetData&);
    void OnAssetRenamed(const FAssetData&, const FString&);
    void OnAssetUpdated(const FAssetData&);
	
    void OnStoryNodeContentChanged(UNStory* ChangedStory) const;
    
	// Called by a graph title bar to handle Lockbutton Functionality
	FReply OnLockButtonClicked();

private:
	virtual void AddEditingObject(UObject* Object) override;
	void AddUniqueEditingObject(UObject* Object);

	// Begin FNotifyHook interface
	void NotifyPostChange(const FPropertyChangedEvent& PropertyChangedEvent, FProperty* PropertyThatChanged) override;
    // End FNotifyHook interface

	// Widgets
	TSharedRef<SNStoryEditor> CreateGraphEditorWidget(UNStory* StoryBeingEdited);
	void CreateGraphHierarchyWidget();

	// See GraphEditorCommands for more details.
	void BindEditorCommands();
    void BindDebuggerToolbarCommands();

	void ExtendMenu();
	void ExtendToolbar();

    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Tabs
	TSharedRef<SDockTab> SpawnTab_GraphCanvas(const FSpawnTabArgs& Args);
	TSharedRef<SDockTab> SpawnTab_Validate(const FSpawnTabArgs& Args);
	TSharedRef<SDockTab> SpawnTab_Outliner(const FSpawnTabArgs& Args);
    TSharedRef<SDockTab> SpawnTab_Objectives(const FSpawnTabArgs& Args);
    TSharedRef<SDockTab> SpawnTab_Assets(const FSpawnTabArgs& Args);
	TSharedRef<SDockTab> SpawnTab_Debugger(const FSpawnTabArgs& Args);
    TSharedRef<SDockTab> SpawnTab_Details(const FSpawnTabArgs& Args);
    TSharedRef<SDockTab> SpawnTab_StoryHierarchy(const FSpawnTabArgs& Args);
    TSharedRef<SDockTab> SpawnTab_Intercom(const FSpawnTabArgs& Args);

    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Commands
    // Undo
	void OnCommandUndoGraphAction() const;
	void OnCommandRedoGraphAction() const;

    // Delete
    bool CanDeleteNodes() const;
	void OnCommandDeleteSelectedNodes() const;

    // Copy
    bool CanCopyNodes() const;
	void OnCommandCopySelectedNodes() const;

    // Paste
    bool CanPasteNodes() const;
	void OnCommandPasteNodes();
	void PasteNodesHere(const FVector2D& Location);

    // Validate
    void OnCommandStoryValidate();

    // Import / Export
    void OnCommandStoryExport();
    void OnCommandStoryImport();

	// Debugger
	void OnEnableBreakpoint();
	bool CanEnableBreakpoint() const;
	void OnToggleBreakpoint();
	bool CanToggleBreakpoint() const;
    void OnDisableBreakpoint();
	bool CanDisableBreakpoint() const;
	void OnAddBreakpoint();
	bool CanAddBreakpoint() const;
	void OnRemoveBreakpoint();
	bool CanRemoveBreakpoint() const;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Synchronization
    void Synchro_Reset();
    void Synchro_SendNewGraph();
    void OnReceived_PackageSendNew (TSharedPtr<IHttpRequest> Request, OnlineReturnCode Code, const FString& Msg, const FString& Id, const FString& Uri);
    void Synchro_SendUpdateGraph();
    void OnReceived_PackageSendUpdate (TSharedPtr<IHttpRequest> Request, OnlineReturnCode Code, const FString& Msg, const FString& Id, const FString& Uri);
    void Synchro_FetchGraph();
    void OnReceived_PackageFetch (TSharedPtr<IHttpRequest> Request, OnlineReturnCode Code, const FString& Msg, const FString& Id, const FString& Uri, bool IsMTimeGood, int64 MTime, TSharedPtr<FJsonObject> JsonObject);
    bool Synchro_CompareActiveStoryToCloudTime (int64 CloudTime);    /// Return true if CloudTime is newer
    void SynchroStory();        /// Complete function
    void DoSynchroStory();      /// Core functionality when Login correct
    void OnReceived_Login (OnlineReturnCode Code, const FString & Msg);
    void Synchro_ShowErrorOnline (FString Msg);
    void Synchro_AskTimeOnCloudCorrupt (TSharedPtr<IHttpRequest> Request, const FString & Uri);
    void Synchro_AskTimeOnCloudCorrupt_ReceiveYes();
    void Synchro_AskTimeOnCloudCorrupt_ReceiveNo (TSharedPtr<IHttpRequest> Request, const FString & Uri);
    void Synchro_AskTimeOnCloudIsNewer (TSharedPtr<IHttpRequest> Request, const FString & Uri);
    void Synchro_AskTimeOnCloudIsNewer_ReceiveYes();
    void Synchro_AskTimeOnCloudIsNewer_ReceiveNo (TSharedPtr<IHttpRequest> Request, const FString & Uri);

    enum class OnlineJob    /// Jobs to do after correct Login response
    {
        Send = 0,
        Fetch,
        Synchro,
        CompareTime,
        Save,               /// Save to HDD
        ForbiddenOff        /// Turn off forbidden block on story editor
    };
    TMap< TSharedPtr<IHttpRequest>, UNStory* >  RequestStoryMap;
    static TQueue<OnlineJob>        OnlineJobsLogin;
    static TQueue<OnlineJob>        OnlineJobsFetch;
    static TQueue<OnlineJob>        OnlineJobsSendNew;
    static TQueue<OnlineJob>        OnlineJobsSendUpdate;
    TSharedPtr<FJsonObject>         LastFetch_JsonObject;
    TSharedPtr<FString>             LastFetch_Uri;


    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Graph controls
    void RemoveAllStoryGraphNodes(UNStory* Story) const;
    UEdGraph* CreateNewGraph(UObject* ParentScope, const FName& GraphName, TSubclassOf<UEdGraph> GraphClass, TSubclassOf<UEdGraphSchema> SchemaClass) const;
    class UNStoryGraph* CreateNewStoryGraph(class UNStory* Story) const;
	void OnSelectedNodesChanged(const TSet<class UObject*>& NewSelection) const;
	void OnNodeTitleCommitted(const FText& NewText, ETextCommit::Type CommitInfo, UEdGraphNode* NodeBeingChanged) const;
	void OnNodeDoubleClicked(UEdGraphNode* Node);
    void OnLogTokenClicked(const TSharedRef<class IMessageToken>& Token);

	void LoadStoryGraph(UNStory* NewStory);
    void LoadStoryGraph(const FString& StoryName, TSharedPtr<FJsonObject> MainObj);

    TSharedPtr<SNOutliner> OutlinerBlocks;
    TSharedPtr<SOutlinerHierarchy>  OutlinerObjectives;
    TSharedPtr<SNOutliner> OutlinerAssets;
    TSharedPtr<class SNGraphHierarchy> GraphHierarchy;
    TSharedPtr<class SWebBrowserView> Intercom;
    bool bIntercomInitialized;

	void ValidateCreateWidget();

	// Data
    TArray<UNStory*> StoriesBeingEdited;
    TArray<TSharedPtr<SNStoryEditor>> GraphEditorViews;
    TMap<UNStory*, UNStoryGraph*> StoryGraphMap;
    int32 ActiveStoryIdx;

    TSharedPtr<class NGraphDebugger> Debugger;
    TSharedPtr<SNOutliner> Outliner;
    TSharedPtr<SOutlinerHierarchy> Objectives;

    TSharedPtr<SNDetails> Details;

    TSharedPtr<class SWidget> CompilerResults;
    TSharedPtr<class IMessageLogListing> CompilerResultsListing;

	TSharedPtr<FUICommandList> GraphEditorCommands;
    FOnEditAsset OnEditAsset;
};
