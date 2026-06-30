#pragma once
#include "SGraphPanel.h"
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SNodePanel.h"

class UBlueprint;

class SStoryGraphPanel : public SGraphPanel
{
public:
	SLATE_BEGIN_ARGS(SStoryGraphPanel)
		: _OnGetContextMenuFor()
		, _OnSelectionChanged()
		, _OnNodeDoubleClicked()
        , _GraphObj(static_cast<UEdGraph*>(NULL))
        , _GraphObjToDiff(static_cast<UEdGraph*>(NULL))
		, _InitialZoomToFit(false)
		, _IsEditable(true)
		, _IsForbidden(false)
		, _DisplayAsReadOnly(false)
		, _ShowGraphStateOverlay(true)
		, _OnUpdateGraphPanel()
	{
		_Clipping = EWidgetClipping::ClipToBounds;
	}

	SLATE_EVENT(FOnGetContextMenuFor, OnGetContextMenuFor)
		SLATE_EVENT(SGraphEditor::FOnSelectionChanged, OnSelectionChanged)
		SLATE_EVENT(FSingleNodeEvent, OnNodeDoubleClicked)
		SLATE_EVENT(SGraphEditor::FOnDropActor, OnDropActor)
		SLATE_EVENT(SGraphEditor::FOnDropStreamingLevel, OnDropStreamingLevel)
		SLATE_ARGUMENT(class UEdGraph*, GraphObj)
		SLATE_ARGUMENT(class UEdGraph*, GraphObjToDiff)
		SLATE_ARGUMENT(bool, InitialZoomToFit)
		SLATE_ATTRIBUTE(bool, IsEditable)
		SLATE_ATTRIBUTE(bool, IsForbidden)
		SLATE_ATTRIBUTE(bool, DisplayAsReadOnly)
		/** Show overlay elements for the graph state such as the PIE and read-only borders and text */
		SLATE_ATTRIBUTE(bool, ShowGraphStateOverlay)
		SLATE_EVENT(FOnNodeVerifyTextCommit, OnVerifyTextCommit)
		SLATE_EVENT(FOnNodeTextCommitted, OnTextCommitted)
		SLATE_EVENT(SGraphEditor::FOnSpawnNodeByShortcut, OnSpawnNodeByShortcut)
		SLATE_EVENT(FOnUpdateGraphPanel, OnUpdateGraphPanel)
		SLATE_EVENT(SGraphEditor::FOnDisallowedPinConnection, OnDisallowedPinConnection)
		//SLATE_ATTRIBUTE( FGraphAppearanceInfo, Appearance )
	SLATE_END_ARGS();

	void Construct(const FArguments& InArgs);

	virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const override;

	void PaintBackground(const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32& DrawLayerId) const;

	/** Helper method to add a new node to the panel */
	void AddNode(class UEdGraphNode* Node);

	/** Helper method to remove a node from the panel */
	void RemoveNode(const UEdGraphNode* Node);

private:
	TAttribute<bool> DisplayAsReadOnly;
	TAttribute<bool> IsForbidden;
};

// NARRA ADDED
// Context used to aid debugging displays for nodes
// Same as FKismetNodeInfoContext
struct FNStoryNodeInfoContext : public FNodeInfoContext
{
public:
	struct FObjectUUIDPair
	{
	public:
		class UObject* Object;
		int32 UUID;
	public:
		FObjectUUIDPair(class UObject* InObject, int32 InUUID) : Object(InObject), UUID(InUUID) {}

		FString GetDisplayName() const
		{
			if (AActor* Actor = Cast<AActor>(Object))
			{
				return Actor->GetActorLabel();
			}
			else
			{
				return (Object != NULL) ? Object->GetName() : TEXT("(null)");
			}
		}
	};

	TMap<class UEdGraphNode*, TArray<FObjectUUIDPair> > NodesWithActiveLatentActions;

	// Set of pins with watches
	TSet<UEdGraphPin*> WatchedPinSet;

	// Set of nodes with a pin that is being watched
	TSet<UEdGraphNode*> WatchedNodeSet;

	// Source blueprint for the graph
	UBlueprint* SourceBlueprint;

	// Object being debugged for the graph
	UObject* ActiveObjectBeingDebugged;

public:
	FNStoryNodeInfoContext(class UEdGraph* SourceGraph);
};