#pragma once
#include "Widgets/SCompoundWidget.h"
#include "GraphEditor/Private/GraphActionNode.h"
#include "Editor/Common/SNGraphHierarchy.h"
#include "Runtime/Entity/NarraEntityType.h"
#include "Runtime/Story/NarraStory.h"

#include "Runtime/Slate/Public/Widgets/Views/STreeView.h"

class SScrollBox;
class OutlinerElement;
class WidgetSwitcher;
class UNEntity;
class FNStoryEditor;
class SWidgetSwitcher;
class SOutlinerTreeView;

class SSearchBox;
class SCheckBox;

enum class EOutlinerElementType : uint8
{
    Story 	UMETA(DisplayName = "Story"),
    Block  	UMETA(DisplayName = "Block"),
    Asset 	UMETA(DisplayName = "Asset")
};

struct FOutlinerItem
{
    FString ItemText;
    FString ValueText;
    FString HeaderText;
    EOutlinerElementType ElementType;

    UNStory* Story = nullptr; 
    UNStoryBlock* Block = nullptr;
    FSoftObjectPath AssetPath;

    TSharedPtr< FOutlinerItem > Parent;
    TArray< TSharedPtr< FOutlinerItem > > Children;

    FOutlinerItem() {}
    FOutlinerItem(const FString& InItemText) : ItemText(InItemText) {}
    FOutlinerItem(const FString& InItemText, const FString& InValueText) : ItemText(InItemText), ValueText(InValueText) {}
    FOutlinerItem(const FString& InItemText, UNStory * InStory) : ItemText(InItemText), ElementType(EOutlinerElementType::Story), Story(InStory) {}
    FOutlinerItem(const FString& InItemText, UNStory * InStory, UNStoryBlock* InBlock) : ItemText(InItemText), ElementType(EOutlinerElementType::Block), Story(InStory), Block(InBlock) {}
    FOutlinerItem(const FString& InItemText, const FString& InValueText,  UNStory * InStory,  FSoftObjectPath InAssetPath) : ItemText(InItemText), ValueText(InValueText), ElementType(EOutlinerElementType::Asset), Story(InStory), AssetPath(InAssetPath) {}
};

class SNOutliner : public SCompoundWidget 
{
public:
    SLATE_BEGIN_ARGS(SNOutliner){}

    SLATE_END_ARGS()

    SNOutliner();
    SNOutliner(bool ShowBlocks);

    void Construct(const FArguments& Args);
    void ConstructOutliner(TSharedPtr<SVerticalBox> Root);
    void CreateFilterButtons(TSharedPtr < SHorizontalBox > Parent);
    void GatherOutlinerData();
    void RefreshOutliner();
    void SoftRefresh();
    void SetContextEditor(FNStoryEditor * Editor);

    bool ShouldRenderEntity(UNEntity* Entity);
    bool ShouldRenderBlock(UNStoryBlock* Block);
    bool IsActualActiveStory(UNStory * Story);
    void SetActiveStory(UNStory * Story);
    void SetTreeContextToLocal(bool isLocal);
    TSharedRef <SVerticalBox> CreateFullOutlinerWidget();
    //Gather filter classes
    void GatherExistingEntityTypes();
    void GatherExistingNodeTypes();

    void DrawFiltersMode(TSharedPtr <SScrollBox> Parent);

    void FocusNextAssetOfSelected(UNStory* Story, FSoftObjectPath AssetPath);
    void FocusOnBlock(UNStory * Story, UNStoryBlock* Block);
    void HighlightAllNodesWithAsset(UNStory * Story, FSoftObjectPath AssetPath);

     ///Debug!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    void ConstructHierarchy();
    void UpdateActiveStory(UNStory* Story);
    void SetShowBlocks(bool InState);
    FName GetSlateIconNameForAsset(TSharedPtr<FOutlinerItem> InItem);


protected:

    TSharedPtr <SCheckBox> FactCheckBox;
    TSharedPtr <SCheckBox> ObjectiveCheckBox;
    TSharedPtr<SBorder> Border;

    ///Outliner
    TSharedRef<ITableRow> HandleGenerateOutlinerElement(TSharedPtr<FOutlinerItem> InItem, const TSharedRef<STableViewBase>& OwnerTable);
    void OnLogStatusGetChildren(TSharedPtr<FOutlinerItem> InItem, TArray< TSharedPtr<FOutlinerItem> >& OutItems);
    void OnExpansionChanged(TSharedPtr<FOutlinerItem> Item, bool bIsExpanded);
    void OnOutlinerObjectSelectionChanged(const TArray<FName>& SelectedItems);
    void Outliner_OnMouseClick(TSharedPtr<FOutlinerItem> InItem);
    void Outliner_OnMouseDoubleClick(TSharedPtr<FOutlinerItem> InItem);


private:

    UNStory* ActiveStory = nullptr;
    FNStoryEditor * ContextEditor;
    //Blocks
    bool bShowBlocks = true;
    //FACT
    bool bShowFacts = true;
    //OBJECTIVES
    bool bShowObjectives = true;

    bool bIsFiltersSetToContent;
    bool bIsFiltersModeSetToAnd;

    bool bLocalTreeView;
    
    bool bShowContext = false;

//    UNStory * ActiveStory;

    TMap<UClass*, bool> ParamFilters;
    TMap<UClass*, bool> GraphFilters;
    //Tree
    TArray<UNStory*> ExpandedStories;
    TArray<UNStoryBlock*> ExpandedBlocks;

    TSharedPtr<SVerticalBox> OutlinerRoot;
    TSharedPtr<SScrollBox> OutlinerTreeRoot;

    TSharedPtr< STreeView< TSharedPtr<FOutlinerItem> > > OutlinerItemsView;
    TArray< TSharedPtr<FOutlinerItem>> OutlinerItems;

    FString SearchText;
    TSharedPtr<SHorizontalBox> SearchPanel;
    TSharedPtr<SButton> SearchClear;
    TSharedPtr <SScrollBox> ScrollBox;
    TSharedPtr < STextBlock> ViewBTNTextBlock;
    TSharedPtr < SButton> FilterSettingsContentButtonClear;
    TSharedPtr < SButton> FilterSettingsNodesButton;

    TSharedPtr < SButton> FilterSettingsModeAndButton;
    TSharedPtr < SButton> FilterSettingsModeOrButton;

    TSharedPtr <SSearchBox> SearchField;
    //Outliner root component
    TSharedPtr <SVerticalBox> OutlinerRootBox = SNew(SVerticalBox);

    TArray<FString> HighlightedAssets;
   
    FSoftObjectPath SelectedAssetPath;
    TArray<UNStoryBlock *> SelectedAssetsReferencedBlocks;
    int32 ActualSelectedAssetID;

    TSharedPtr < SWidgetSwitcher > MainWidgetSwitcher;

    TSharedPtr <SButton > ShowFiltersButton;

    ///
    TSharedPtr<FOutlinerItem> OutlinerStoryElement;

};