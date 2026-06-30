#pragma once
#include "Widgets/SCompoundWidget.h"
#include "GraphEditor/Private/GraphActionNode.h"
#include "Editor/Common/SNGraphHierarchy.h"
#include "Runtime/Entity/NarraEntityType.h"
#include "Runtime/Story/NarraStory.h"
#include "FileHelpers.h"

class UNObjective;

struct FObjectiveItem
{
    FString ItemText;
    FText ValueText;
    FString HeaderText;

    TSharedPtr< FObjectiveItem > Parent;
    TArray< TSharedPtr< FObjectiveItem > > Children;
    UNObjective * ReferencedObjective;

    FObjectiveItem() {}
    FObjectiveItem(const FString& InItemText) : ItemText(InItemText) {}
    FObjectiveItem(const FString& InItemText, const FText& InValueText) : ItemText(InItemText), ValueText(InValueText) {}
};


class SOutlinerHierarchy : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SOutlinerHierarchy) {}
    SLATE_END_ARGS()

    SOutlinerHierarchy();
    
    void Construct(const FArguments& Args);
    void CollectObjectives();
    void RefreshHierarchyOutliner();
    void ForceRefreshHierarchyOutliner();
private:

   
    TSharedPtr<FObjectiveItem> AddChild(UNObjective* Objective);
    void MakeChild();
    void MakeSibling();
    void MakeParent();

    ///Hierarchy
    TSharedRef<ITableRow> HandleGenerateHierarchyElement(TSharedPtr<FObjectiveItem> InItem, const TSharedRef<STableViewBase>& OwnerTable);
    void OnHierarchyStatusGetChildren(TSharedPtr<FObjectiveItem> InItem, TArray< TSharedPtr<FObjectiveItem> >& OutItems);

    TSharedPtr<SWidget> MakeContextMenu();
    void Hierarchy_OnMouseDoubleClick(TSharedPtr<FObjectiveItem> InItem);

    TSharedPtr<FObjectiveItem> TryToFindParent (TSharedPtr<FObjectiveItem> InItem, UNObjective* ParentObjective);


    FEditorFileUtils::EPromptReturnCode SaveAsset(UDataAsset * Asset);
    TSharedPtr< STreeView< TSharedPtr<FObjectiveItem> > > HierarchyItemsView;
    TArray< TSharedPtr<FObjectiveItem>> HierarchyItems;
    TArray< TSharedPtr<FObjectiveItem>> AllItems;
    TArray<UNObjective*> Objectives;
    TSharedPtr< FObjectiveItem > CutObjective;


    /// DEBUG VARIABLES !!! :)
    bool bAutoSave = true;
    TSharedPtr<SBorder> Border;
};