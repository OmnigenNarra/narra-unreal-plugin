#pragma once
#include "Widgets/SCompoundWidget.h"
#include "Widgets/Views/STreeView.h"
#include "GraphEditor/Private/GraphActionNode.h"
#include "Engine/DataAsset.h"

class FNStoryEditor;

struct FGraphHierarchyNode
{
    FGraphHierarchyNode(UDataAsset* Asset) : Object(Asset)
    {
	}

	FSoftObjectPath Object;
    TSharedPtr<FGraphHierarchyNode> Parent;
	TArray<TSharedPtr<FGraphHierarchyNode>> Children;

    template<typename T>
    T* GetObject() const
    {
        return GetObjectFromPath<T>(Object);
    }
};

class SNGraphHierarchy : public SCompoundWidget, public FGCObject
{
	SLATE_BEGIN_ARGS(SNGraphHierarchy) {}
	SLATE_ARGUMENT(UClass*, AssetClass)
	SLATE_END_ARGS()

	virtual void AddReferencedObjects(FReferenceCollector& Collector) override;
	void Construct(const FArguments& InArgs, FNStoryEditor* InStoryEditor, bool bIsReadOnly = true);
    void SetContent(const TArray<TSharedPtr<FGraphHierarchyNode>>& RootNodes);

	void SetSelectedAsset(UObject* Asset);

    TSharedPtr<FGraphHierarchyNode> TreeRoot;

protected:
	TSharedRef<ITableRow> MakeWidget(TSharedPtr<FGraphHierarchyNode> InItem, const TSharedRef<STableViewBase>& OwnerTable, bool bIsReadOnly);
	void OnItemSelected(TSharedPtr< FGraphHierarchyNode > InClickedItem, ESelectInfo::Type Info);
	void OnGetChildren(TSharedPtr<FGraphHierarchyNode> InItem, TArray< TSharedPtr<FGraphHierarchyNode> >& OutChildren);
	void OnSetExpansionRecursive(TSharedPtr<FGraphHierarchyNode> InTreeNode, bool bInIsItemExpanded);
	void ExpandAll(TSharedPtr<FGraphHierarchyNode> Node);
	void SelectMatchingNodes(UObject* Asset, TSharedPtr<FGraphHierarchyNode> Node);
    TSharedPtr<FGraphHierarchyNode> FindRootNode(TSharedPtr<FGraphHierarchyNode> ChildNode);

	TSharedPtr<STreeView<TSharedPtr<FGraphHierarchyNode>>> TreeView;
	UClass* AssetClass;

    FNStoryEditor* StoryEditor;
};