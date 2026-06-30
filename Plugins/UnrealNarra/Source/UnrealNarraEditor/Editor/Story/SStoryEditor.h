#pragma once
#include "GraphEditor.h"
#include "Widgets/DeclarativeSyntaxSupport.h"
#include "Widgets/SOverlay.h"
#include "SStoryGraphPanel.h"
#include "CoreMinimal.h"
#include "SlateFwd.h"
#include "Misc/Attribute.h"
#include "Layout/Visibility.h"
#include "Styling/SlateColor.h"
#include "Input/Reply.h"
#include "EdGraph/EdGraphPin.h" // for FEdGraphPinReference

//////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////// D I S C L A I M E R //////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
// This class was created by copy-pasting private Editor files, which have since been updated.
// It should be rewritten using SGraphEditorImpl as reference.
//////////////////////////////////////////////////////////////////////////////////////////////

class SGraphPanel;
class UEdGraph;
struct FEdGraphEditAction;
struct FGraphContextMenuArguments;
struct FNotificationInfo;
struct Rect;


/** Struct used for generically aligning nodes */
struct FAlignmentData
{
    FAlignmentData(UEdGraphNode* InNode, int32& InTargetProperty, float InTargetOffset)
        : Node(InNode), TargetProperty(InTargetProperty), TargetOffset(InTargetOffset)
    {}

    /** The node to position */
    UEdGraphNode* Node;
    /** The property within the node to read/write */
    int32& TargetProperty;
    /** The offset from the property to consider for alignment */
    float TargetOffset;

    /** Get the destination target from this alignment data (property + offset) */
    float GetTarget() const
    {
        return float(TargetProperty) + TargetOffset;
    }
};

enum class EAlignType : uint8
{
    Minimum, Middle, Maximum
};

/** Helper class for aligning nodes */
struct FAlignmentHelper
{
    /** Construct from a graph editor, an orientation, and an alignment type */
    FAlignmentHelper(TSharedRef<SGraphEditor> InGraphEditor, EOrientation InOrientation, EAlignType InAlignType)
        : GraphEditor(MoveTemp(InGraphEditor))
    {
        // We align to the node that was clicked on, if available (not when invoked from a key shortcut)
        CardinalNode = GraphEditor->GetGraphNodeForMenu();

        Orientation = InOrientation;
        AlignType = InAlignType;

        // Collect all the alignment data for all the selected nodes
        for (UObject* It : GraphEditor->GetSelectedNodes())
        {
            if (UEdGraphNode* Node = Cast<UEdGraphNode>(It))
            {
                AlignmentData.Add(GetAlignmentDataForNode(Node));
            }
        }

        // Sort the data based on target - important for future algorithms
        AlignmentData.Sort([](const FAlignmentData& A, const FAlignmentData& B) {
            return A.GetTarget() < B.GetTarget();
            });
    }

    /** Align all the nodes */
    void Align()
    {
        if (AlignmentData.Num() > 1)
        {
            float Target = DetermineAlignmentTarget();

            for (FAlignmentData& Entry : AlignmentData)
            {
                Entry.Node->Modify();
                Entry.TargetProperty = Target - Entry.TargetOffset;
            }
        }
    }

private:

    /** Collect alignment data for a given node, based on our settings */
    FAlignmentData GetAlignmentDataForNode(UEdGraphNode* Node);

    /** Determine the horizontal/vertical position that all nodes should align to */
    float DetermineAlignmentTarget()
    {
        if (CardinalNode)
        {
            return GetAlignmentDataForNode(CardinalNode).GetTarget();
        }

        if (AlignType == EAlignType::Minimum)
        {
            float Target = TNumericLimits<float>::Max();
            for (const FAlignmentData& Entry : AlignmentData)
            {
                Target = FMath::Min(Target, Entry.GetTarget());
            }
            return Target;
        }
        else if (AlignType == EAlignType::Maximum)
        {
            float Target = TNumericLimits<float>::Lowest();
            for (const FAlignmentData& Entry : AlignmentData)
            {
                Target = FMath::Max(Target, Entry.GetTarget());
            }
            return Target;
        }
        else
        {
            // Use the mean
            float SumTotal = 0.f;
            for (const FAlignmentData& Entry : AlignmentData)
            {
                SumTotal += Entry.GetTarget();
            }
            return SumTotal / AlignmentData.Num();
        }
    }

    /** The graph editor */
    TSharedRef<SGraphEditor> GraphEditor;
    /** Whether we are aligning horizontally/vertically */
    EOrientation Orientation;
    /** Whether we are aligning to the minimum/middle/maximum bounds */
    EAlignType AlignType;
    /** The cardinal node that all other nodes should align to (possibly null) */
    UEdGraphNode* CardinalNode;
    /** Generated alignment data */
    TArray<FAlignmentData> AlignmentData;
};

// NARRA STUFF BEGIN
/** Info about events occurring in/on the graph */
struct FStoryGraphEvents
{
    /** Called when selection changes */
    SGraphEditor::FOnSelectionChanged OnSelectionChanged;
    /** Called when a node is double clicked */
    FSingleNodeEvent OnNodeDoubleClicked;
    /* Called when focus moves to graph */
    SGraphEditor::FOnFocused OnFocused;
    /* Called when an actor is dropped on graph */
    SGraphEditor::FOnDropActor OnDropActor;
    /* Called when a streaming level is dropped on graph */
    SGraphEditor::FOnDropStreamingLevel OnDropStreamingLevel;
    /** Called when text is being committed on the graph to verify */
    FOnNodeVerifyTextCommit OnVerifyTextCommit;
    /** Called when text is committed on the graph */
    FOnNodeTextCommitted OnTextCommitted;
    /** Called to create context menu */
    SGraphEditor::FOnCreateActionMenu OnCreateActionMenu;
    /** Called to spawn a node in the graph using a shortcut */
    SGraphEditor::FOnSpawnNodeByShortcut OnSpawnNodeByShortcut;
    /** Called when a keymap spawns a node */
    SGraphEditor::FOnNodeSpawnedByKeymap OnNodeSpawnedByKeymap;
    /** Called when the user generates a warning tooltip because a connection was invalid */
    SGraphEditor::FOnDisallowedPinConnection OnDisallowedPinConnection;

    SGraphEditor::FOnCreateNodeOrPinMenu OnCreateNodeOrPinMenu;
};
// NARRA STUFF END

class SNStoryEditor : public /*4.23 SCompoundWidget*/ SGraphEditor
{
// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *
// * * * * * * * ** * * * * * UE 4.23 * * * * * * * * * * * * * * *
// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * *

// public:
// 	DECLARE_DELEGATE_OneParam(FOnFocused, const TSharedRef<SNStoryEditor>&);
// 
// 	/** Info about events occurring in/on the graph */
// 	struct FEvents
// 	{
// 		/** Called when selection changes */
// 		SGraphEditor::FOnSelectionChanged OnSelectionChanged;
// 		/** Called when a node is double clicked */
// 		FSingleNodeEvent OnNodeDoubleClicked;
// 		/* Called when focus moves to graph */
// 		FOnFocused OnFocused;
// 		/* Called when an actor is dropped on graph */
// 		SGraphEditor::FOnDropActor OnDropActor;
// 		/* Called when a streaming level is dropped on graph */
// 		SGraphEditor::FOnDropStreamingLevel OnDropStreamingLevel;
// 		/** Called when text is being committed on the graph to verify */
// 		FOnNodeVerifyTextCommit OnVerifyTextCommit;
// 		/** Called when text is committed on the graph */
// 		FOnNodeTextCommitted OnTextCommitted;
// 		/** Called to create context menu */
// 		SGraphEditor::FOnCreateActionMenu OnCreateActionMenu;
// 		/** Called to spawn a node in the graph using a shortcut */
// 		SGraphEditor::FOnSpawnNodeByShortcut OnSpawnNodeByShortcut;
// 		/** Called when a keymap spawns a node */
// 		SGraphEditor::FOnNodeSpawnedByKeymap OnNodeSpawnedByKeymap;
// 		/** Called when the user generates a warning tooltip because a connection was invalid */
// 		SGraphEditor::FOnDisallowedPinConnection OnDisallowedPinConnection;
// 	};
// 
// 	SLATE_BEGIN_ARGS(SNStoryEditor)
// 		: _AdditionalCommands(static_cast<FUICommandList*>(NULL))
// 		, _IsEditable(true)
// 		, _IsForbidden(false)
// 		, _DisplayAsReadOnly(false)
// 		, _IsEmpty(false)
// 		, _GraphToEdit(NULL)
// 		, _GraphToDiff(NULL)
// 		, _AutoExpandActionMenu(true)
// 		, _ShowGraphStateOverlay(true)
// 	{}
// 
// 	SLATE_ARGUMENT(TSharedPtr<FUICommandList>, AdditionalCommands)
// 		SLATE_ATTRIBUTE(bool, IsEditable)
// 		SLATE_ATTRIBUTE(bool, IsForbidden)
// 		SLATE_ATTRIBUTE(bool, DisplayAsReadOnly)
// 		SLATE_ATTRIBUTE(bool, IsEmpty)
// 		SLATE_ARGUMENT(TSharedPtr<SWidget>, TitleBar)
// 		SLATE_ATTRIBUTE(FGraphAppearanceInfo, Appearance)
// 		SLATE_EVENT(FEdGraphEvent, OnGraphModuleReloaded)
// 		SLATE_ARGUMENT(UEdGraph*, GraphToEdit)
// 		SLATE_ARGUMENT(UEdGraph*, GraphToDiff)
// 		SLATE_ARGUMENT(FEvents, GraphEvents)
// 		SLATE_ARGUMENT(bool, AutoExpandActionMenu)
// 		SLATE_EVENT(FSimpleDelegate, OnNavigateHistoryBack)
// 		SLATE_EVENT(FSimpleDelegate, OnNavigateHistoryForward)
// 
// 		//Show overlay elements for the graph state such as the PIE and read-only borders and text
// 		SLATE_ATTRIBUTE(bool, ShowGraphStateOverlay)
// 	SLATE_END_ARGS()
// 
// 	/**
// 	 * Loads the GraphEditorModule and constructs a GraphEditor as a child of this widget.
// 	 *
// 	 * @param InArgs   Declaration params from which to construct the widget.
// 	 */
// 	void Construct(const FArguments& InArgs);
// 	void CreateVisuals(const FArguments& InArgs);
// 
// 	UEdGraph* GetCurrentGraph() const
// 	{
// 		return EdGraphObj;
// 	}
// 
// 	void OnModuleReloaded();
// 
// 	// Invoked to let this widget know that the GraphEditor module is being unloaded.
// 	void OnModuleUnloading();
// 
// 	void NotifyPrePropertyChange(const FString& PropertyName);
// 	void NotifyPostPropertyChange(const FPropertyChangedEvent& PropertyChangeEvent, const FString& PropertyName);
// 
// 	void OnClosedActionMenu();
// 
// 	FActionMenuContent GraphEd_OnGetContextMenuFor(const FGraphContextMenuArguments& SpawnInfo);
// 
// 	//void GraphEd_OnPanelUpdated();
// 
// 	// SWidget interface
// 	virtual void Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime) override;
// 
// 	void FocusLockedEditorHere();
// 
// 	virtual FReply OnFocusReceived(const FGeometry& MyGeometry, const FFocusEvent& InFocusEvent) override;
// 	virtual FReply OnMouseButtonDown(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;
// 	virtual FReply OnKeyDown(const FGeometry& MyGeometry, const FKeyEvent& InKeyEvent) override;
// 	virtual bool SupportsKeyboardFocus() const override;
// 	// End of SWidget interface
// 
// 	// SGraphEditor interface
// 	virtual const TSet<class UObject*>& GetSelectedNodes() const;
// 	virtual void ClearSelectionSet();
// 	virtual void SetNodeSelection(UEdGraphNode* Node, bool bSelect);
// 	virtual void SelectAllNodes();
// 	virtual FVector2D GetPasteLocation() const;
// 	virtual bool IsNodeTitleVisible(const UEdGraphNode* Node, bool bRequestRename);
// 	virtual void JumpToNode(const UEdGraphNode* JumpToMe, bool bRequestRename = false, bool bSelectNode = true);
// 	virtual void JumpToPin(const UEdGraphPin* JumpToMe);
// 	virtual UEdGraphPin* GetGraphPinForMenu();
// 	virtual UEdGraphNode* GetGraphNodeForMenu();
// 	virtual void ZoomToFit(bool bOnlySelection);
// 	virtual bool GetBoundsForNode(const UEdGraphNode* InNode, class FSlateRect& Rect, float Padding) const;
// 	virtual void NotifyGraphChanged();
// 	virtual TSharedPtr<SWidget> GetTitleBar() const;
// 	virtual void SetViewLocation(const FVector2D& Location, float ZoomAmount, const FGuid& BookmarkId = FGuid());
// 	virtual void GetViewLocation(FVector2D& Location, float& ZoomAmount);
// 	virtual void GetViewBookmark(FGuid& BookmarkId);
// 	virtual void LockToGraphEditor(TWeakPtr<SGraphEditor> Other);
// 	virtual void UnlockFromGraphEditor(TWeakPtr<SGraphEditor> Other);
// 	virtual void AddNotification(FNotificationInfo& Info, bool bSuccess);
// 	virtual void SetPinVisibility(SGraphEditor::EPinVisibility Visibility);
// 	virtual TSharedRef<FActiveTimerHandle> RegisterActiveTimer(float TickPeriod, FWidgetActiveTimerDelegate TickFunction);
// 	virtual void StraightenConnections();
// 	virtual void StraightenConnections(UEdGraphPin* SourcePin, UEdGraphPin* PinToAlign);
// 	virtual void RefreshNode(UEdGraphNode& Node);
// 	virtual void CaptureKeyboard();
// 	virtual void SetNodeFactory(const TSharedRef<class FGraphNodeFactory>& NewNodeFactory);
// 	// End of SGraphEditor interface
// 
//     TSharedPtr<SStoryGraphPanel> GraphPanel;
// 
// 	bool IsGraphEditable() const;
// 	void SetGraphEditable(bool isEditable);
// 	bool IsGraphForbidden() const;
// 	void SetGraphForbidden(bool isForbidden);
// protected:
// 	//
// 	// COMMAND HANDLING
// 	// 
// 	bool CanReconstructNodes() const;
// 	bool CanBreakNodeLinks() const;
// 	bool CanBreakPinLinks() const;
// 
// 	void ReconstructNodes();
// 	void BreakNodeLinks();
// 	void BreakPinLinks(bool bSendNodeNotification);
// 
// 	// SGraphEditor interface
// 	virtual void OnGraphChanged(const FEdGraphEditAction& InAction);
// 	// End of SGraphEditorInterface
// 
// private:
// 
// 	static void RegisterEditor(const TSharedRef<SNStoryEditor>& InGraphEditor);
// 
// 	UEdGraph* EdGraphObj;
// 
// 	TSharedPtr< FUICommandList > Commands;
// 	mutable TSet<UEdGraphNode*> SelectedNodeCache;
// 
// 	/** The panel contains the GraphNode widgets, draws the connections, etc */
// 	SOverlay::FOverlaySlot* GraphPanelSlot;
// 	TSharedPtr<SWidget>	TitleBar;
// 
// 	FEdGraphPinReference  GraphPinForMenu;
// 	TWeakObjectPtr<UEdGraphNode> GraphNodeForMenu;
// 	bool bResetMenuContext;
// 
// 	/** Info on the appearance */
// 	TAttribute<FGraphAppearanceInfo> Appearance;
// 
// 	FOnFocused OnFocused;
// 	SGraphEditor::FOnCreateActionMenu OnCreateActionMenu;
// 
// 	///** Is the graph editable (can nodes be moved, etc...)? */
// 	TAttribute<bool> IsEditable;
// 	
// 	TAttribute<bool> IsForbidden;
// 
// 	/** Attribute for displaying the graph as read-only, which is a visual state only where IsEditable is a functional state */
// 	///** Should the graph display all nodes in a read-only state (grayed)? This does not affect functionality of using them (IsEditable) */
// 	TAttribute<bool> DisplayAsReadOnly;
// 
// 	bool bAutoExpandActionMenu;
// 
// 	/** Whether to show the state (read only / PIE etc) Overlay on the panel */
// 	TAttribute<bool> ShowGraphStateOverlay;
// 
// 	//FOnViewChanged	OnViewChanged;
// 	TArray< TWeakPtr<SGraphEditor> > LockedGraphs;
// 
// 	/** Function to check whether PIE is active to display "Simulating" text in graph panel*/
// 	EVisibility PIENotification() const;
// 
// 	/** Function to check whether we should show read-only text in the panel */
// 	EVisibility ReadOnlyVisibility() const;
// 
// 	EVisibility LockedVisibility() const;
// 
// 	/** Returns dynamic text, meant to passively instruct the user on what to do in the graph */
// 	FText GetInstructionText() const;
// 	/** Function to check whether we should show instruction text to the user */
// 	EVisibility InstructionTextVisibility() const;
// 	/** Returns a 0.0 to 1.0 value, denoting the instruction text's fade percent */
// 	float GetInstructionTextFade() const;
// 	/** A dynamic tint for the instruction text (allows us to nicely fade it in/out) */
// 	FLinearColor InstructionTextTint() const;
// 	/** Determines the color of the box containing the instruction text */
// 	FSlateColor InstructionBorderColor() const;
// 
// 	/** Notification list to pass messages to editor users  */
// 	TSharedPtr<SNotificationList> NotificationListPtr;
// 
// 	/** Callback to navigate backward in the history */
// 	FSimpleDelegate OnNavigateHistoryBack;
// 	/** Callback to navigate forward in the history */
// 	FSimpleDelegate OnNavigateHistoryForward;
// 
// 	/** Invoked when a node is created by a keymap */
// 	SGraphEditor::FOnNodeSpawnedByKeymap OnNodeSpawnedByKeymap;
// 
// 	/** One-off active timer to ensure the graph is refreshes as needed */
// 	EActiveTimerReturnType TriggerRefresh(double InCurrentTime, float InDeltaTime);
// 
// 	FText GetZoomText() const;
// 
// 	FSlateColor GetZoomTextColorAndOpacity() const;
// 
// 	/** Helper function to decide whether to display the graph in a read-only state */
// 	bool DisplayGraphAsReadOnly() const;
// 
// 	bool IsLocked() const;
// 
// 	bool bIsActiveTimerRegistered;
// 
// 	/** Active GraphEditor wrappers; we will notify these about the module being unloaded so they can handle it gracefully. */
// 	static TArray< TWeakPtr<SNStoryEditor> > AllInstances;
// 
// 	// This callback is triggered whenever the graph module is reloaded
// 	FEdGraphEvent OnGraphModuleReloadedCallback;
// 
// 	// The graph editor module needs to access AllInstances, but no-one else should be able to
// 	friend class FGraphEditorModule;

public:
    SLATE_BEGIN_ARGS(SNStoryEditor)
        : _AdditionalCommands(TSharedPtr<FUICommandList>())
        , _IsEditable(true)
        , _DisplayAsReadOnly(false)
    {}


    SLATE_ARGUMENT(TSharedPtr<FUICommandList>, AdditionalCommands)
        SLATE_ATTRIBUTE(bool, IsEditable)
        SLATE_ATTRIBUTE(bool, IsForbidden) // NARRA ADDED
        SLATE_ATTRIBUTE(bool, DisplayAsReadOnly)
        SLATE_ARGUMENT(TSharedPtr<SWidget>, TitleBar)
        SLATE_ATTRIBUTE(FGraphAppearanceInfo, Appearance)
        SLATE_ARGUMENT(UEdGraph*, GraphToEdit)
        SLATE_ARGUMENT(UEdGraph*, GraphToDiff)
        SLATE_ARGUMENT(/*SGraphEditor::FGraphEditorEvents NARRA CHANGED*/ FStoryGraphEvents, GraphEvents)
        SLATE_ARGUMENT(bool, AutoExpandActionMenu)
        SLATE_EVENT(FSimpleDelegate, OnNavigateHistoryBack)
        SLATE_EVENT(FSimpleDelegate, OnNavigateHistoryForward)

        /** Show overlay elements for the graph state such as the PIE and read-only borders and text */
        SLATE_ATTRIBUTE(bool, ShowGraphStateOverlay)
        SLATE_END_ARGS()

        void Construct(const FArguments& InArgs);
//private:
    TSharedPtr< FUICommandList > Commands;
    mutable TSet<UEdGraphNode*> SelectedNodeCache;

    /** The panel contains the GraphNode widgets, draws the connections, etc */
    SOverlay::FOverlaySlot* GraphPanelSlot;
    TSharedPtr<SGraphPanel> GraphPanel;
    TSharedPtr<SWidget>	TitleBar;

    FEdGraphPinReference  GraphPinForMenu;
    TWeakObjectPtr<UEdGraphNode> GraphNodeForMenu;
    bool bResetMenuContext;

    /** Info on the appearance */
    TAttribute<FGraphAppearanceInfo> Appearance;

    SGraphEditor::FOnFocused OnFocused;
    SGraphEditor::FOnCreateActionMenu OnCreateActionMenu;
    SGraphEditor::FOnCreateNodeOrPinMenu OnCreateNodeOrPinMenu;

    TAttribute<bool> IsEditable;

    /** Attribute for displaying the graph as read-only, which is a visual state only where IsEditable is a functional state */
    TAttribute<bool> DisplayAsReadOnly;

    bool bAutoExpandActionMenu;

    /** Whether to show the state (read only / PIE etc) Overlay on the panel */
    TAttribute<bool> ShowGraphStateOverlay;

    //FOnViewChanged	OnViewChanged;
    TArray< TWeakPtr<SGraphEditor> > LockedGraphs;

    /** Function to check whether PIE is active to display "Simulating" text in graph panel*/
    EVisibility PIENotification() const;

    /** Function to check whether we should show read-only text in the panel */
    EVisibility ReadOnlyVisibility() const;

    /** Returns dynamic text, meant to passively instruct the user on what to do in the graph */
    FText GetInstructionText() const;
    /** Function to check whether we should show instruction text to the user */
    EVisibility InstructionTextVisibility() const;
    /** Returns a 0.0 to 1.0 value, denoting the instruction text's fade percent */
    float GetInstructionTextFade() const;
    /** A dynamic tint for the instruction text (allows us to nicely fade it in/out) */
    FLinearColor InstructionTextTint() const;
    /** Determines the color of the box containing the instruction text */
    FSlateColor InstructionBorderColor() const;

    /** Notification list to pass messages to editor users  */
    TSharedPtr<SNotificationList> NotificationListPtr;

    /** Callback to navigate backward in the history */
    FSimpleDelegate OnNavigateHistoryBack;
    /** Callback to navigate forward in the history */
    FSimpleDelegate OnNavigateHistoryForward;

    /** Invoked when a node is created by a keymap */
    FOnNodeSpawnedByKeymap OnNodeSpawnedByKeymap;

public:
    virtual ~SNStoryEditor();

    void OnClosedActionMenu();

    FActionMenuContent GraphEd_OnGetContextMenuFor(const FGraphContextMenuArguments& SpawnInfo);

    //void GraphEd_OnPanelUpdated();

    // SWidget interface
    virtual void Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime) override;

    void FocusLockedEditorHere();

    virtual FReply OnFocusReceived(const FGeometry& MyGeometry, const FFocusEvent& InFocusEvent) override;
    virtual FReply OnMouseButtonDown(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;
    virtual FReply OnKeyDown(const FGeometry& MyGeometry, const FKeyEvent& InKeyEvent) override;
    virtual bool SupportsKeyboardFocus() const override;
    // End of SWidget interface

    // SGraphEditor interface
    virtual const TSet<class UObject*>& GetSelectedNodes() const override;
    virtual void ClearSelectionSet() override;
    virtual void SetNodeSelection(UEdGraphNode* Node, bool bSelect) override;
    virtual void SelectAllNodes() override;
    virtual FVector2D GetPasteLocation() const override;
    virtual bool IsNodeTitleVisible(const UEdGraphNode* Node, bool bRequestRename) override;
    virtual void JumpToNode(const UEdGraphNode* JumpToMe, bool bRequestRename = false, bool bSelectNode = true) override;
    virtual void JumpToPin(const UEdGraphPin* JumpToMe) override;
    virtual UEdGraphPin* GetGraphPinForMenu() override;
    virtual UEdGraphNode* GetGraphNodeForMenu() override;
    virtual void ZoomToFit(bool bOnlySelection) override;
    virtual bool GetBoundsForSelectedNodes(class FSlateRect& Rect, float Padding) override;
    virtual bool GetBoundsForNode(const UEdGraphNode* InNode, class FSlateRect& Rect, float Padding) const override;
    virtual void NotifyGraphChanged() override;
    virtual TSharedPtr<SWidget> GetTitleBar() const override;
    virtual void SetViewLocation(const FVector2D& Location, float ZoomAmount, const FGuid& BookmarkId = FGuid()) override;
    virtual void GetViewLocation(FVector2D& Location, float& ZoomAmount) override;
    virtual void GetViewBookmark(FGuid& BookmarkId) override;
    virtual void LockToGraphEditor(TWeakPtr<SGraphEditor> Other) override;
    virtual void UnlockFromGraphEditor(TWeakPtr<SGraphEditor> Other) override;
    virtual void AddNotification(FNotificationInfo& Info, bool bSuccess) override;
    virtual void SetPinVisibility(SGraphEditor::EPinVisibility Visibility) override;
    virtual TSharedRef<FActiveTimerHandle> RegisterActiveTimer(float TickPeriod, FWidgetActiveTimerDelegate TickFunction) override;
    virtual void StraightenConnections() override;
    virtual void StraightenConnections(UEdGraphPin* SourcePin, UEdGraphPin* PinToAlign) override;
    virtual void RefreshNode(UEdGraphNode& Node) override;
    virtual void CaptureKeyboard() override;
    virtual void SetNodeFactory(const TSharedRef<class FGraphNodeFactory>& NewNodeFactory) override;
    virtual void OnAlignTop() override;
    virtual void OnAlignMiddle() override;
    virtual void OnAlignBottom() override;
    virtual void OnAlignLeft() override;
    virtual void OnAlignCenter() override;
    virtual void OnAlignRight() override;

    virtual void OnStraightenConnections() override;

    virtual void OnDistributeNodesH() override;
    virtual void OnDistributeNodesV() override;

    virtual int32 GetNumberOfSelectedNodes() const override;

    virtual UEdGraphNode* GetSingleSelectedNode() const override;
    // End of SGraphEditor interface
//protected:
    //
    // COMMAND HANDLING
    // 
    bool CanReconstructNodes() const;
    bool CanBreakNodeLinks() const;
    bool CanBreakPinLinks() const;

    void ReconstructNodes();
    void BreakNodeLinks();
    void BreakPinLinks(bool bSendNodeNotification);

    // SGraphEditor interface
    virtual void OnGraphChanged(const FEdGraphEditAction& InAction) override;
    // End of SGraphEditorInterface

//private:
    /** One-off active timer to ensure the graph is refreshes as needed */
    EActiveTimerReturnType TriggerRefresh(double InCurrentTime, float InDeltaTime);

    FText GetZoomText() const;

    FSlateColor GetZoomTextColorAndOpacity() const;

    bool IsGraphEditable() const;
    bool IsGraphForbidden() const { return IsForbidden.Get(); }; // NARRA ADDED

    /** Helper function to decide whether to display the graph in a read-only state */
    bool DisplayGraphAsReadOnly() const;

    bool IsLocked() const;

    void RegisterContextMenu(const class UEdGraphSchema* Schema, struct FToolMenuContext& MenuContext) const;
    class UToolMenu* GenerateContextMenu(const class UEdGraphSchema* Schema, struct FToolMenuContext& MenuContext) const;

    static void RegisterContextMenuFor_EdGraphSchema(const FName ParentMenuName);
    static FName GetNodeParentContextMenuName(UClass* InClass);
    static FName GetNodeContextMenuName(UClass* InClass);
    static void AddContextMenuCommentSection(UToolMenu* InMenu);

//private:
    bool bIsActiveTimerRegistered;

    // ********************************************************
    // NARRA ADDED
    // ********************************************************
    TAttribute<bool> IsForbidden;
    static TArray< TWeakPtr<SNStoryEditor> > AllInstances;
    static void RegisterEditor(const TSharedRef<SNStoryEditor>& InGraphEditor);
};
