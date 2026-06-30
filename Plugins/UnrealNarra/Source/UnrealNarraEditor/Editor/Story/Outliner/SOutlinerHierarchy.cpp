#include "SOutlinerHierarchy.h"
#include "NarraEditorPCH.h"
#include "SOutliner.h"
#include "Widgets/Views/STableViewBase.h"
#include "Widgets/Layout/SScrollBorder.h"
#include "Runtime/AssetRegistry/Public/AssetRegistryModule.h"
#include "Editor/Story/StoryEditor.h"
#include "Runtime/Story/NarraStory.h"

#include "Runtime/Fact/NarraFact.h"
#include "Runtime/Objective/NarraObjective.h"

#include "Runtime/AssetRegistry/Public/IAssetRegistry.h"
#include "AssetRegistryModule.h"

#include "Runtime/UMG/Public/Components/VerticalBox.h"
#include "Runtime/UMG/Public/Components/TextBlock.h"

#include "Runtime/Story/Blocks/Fact/StoryBlock_Fact.h"
#include "Runtime/AssetRegistry/Public/IAssetRegistry.h"
#include "AssetRegistryModule.h"
#include "Runtime/Entity/NarraEntity.h"
#include "Editor/Story/Nodes/Action/StoryGraphNode_Action.h"
#include "Runtime/Story/Blocks/Action/StoryBlock_Action.h"
#include "Runtime/Story/Blocks/Story/StoryBlock_Story.h"

#include "Engine/DataAsset.h"
#include "Editor/Common/NarraStyle.h"
#include "Editor/Story/StoryEditor.h" 
#include "Runtime/Narra.h" 
#include "SOutliner.h"
#include "SOutlinerCore.h"
#include "Runtime/Slate/Public/Widgets/Views/STreeView.h"
#include "Core/Public/HAL/FileManager.h"
#include "Subsystems/AssetEditorSubsystem.h"

#define LOCTEXT_NAMESPACE "StoryOutliner"

SOutlinerHierarchy::SOutlinerHierarchy()
{
   // CollectObjectives();
}

void SOutlinerHierarchy::CollectObjectives()
{
    ///Clean old searches before starting a new one
    Objectives.Empty();
    HierarchyItems.Empty();
    AllItems.Empty();

    ///Collect all Objective assets from project
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::GetModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetData;
    FName ClassName = FName(UNObjective::StaticClass()->GetFName());
    AssetRegistryModule.Get().GetAssetsByClass(ClassName, AssetData);

    for (auto&& Data : AssetData)
    {
        ///Check if Data is a member of UNObjective class
        UNObjective* Objective = Cast<UNObjective>(Data.GetAsset());

        if (!Objective || Objectives.Contains(Objective))
            continue;

      auto child = AddChild(Objective);
      
      if(!child->Parent)
      HierarchyItems.Add(child);
    }
}

void  SOutlinerHierarchy::RefreshHierarchyOutliner()
{
    HierarchyItemsView->RequestTreeRefresh();

}



void SOutlinerHierarchy::ForceRefreshHierarchyOutliner()
{
    CollectObjectives();
    HierarchyItemsView->RequestTreeRefresh();
}



TSharedPtr<FObjectiveItem> SOutlinerHierarchy::AddChild(UNObjective* Objective)
{
    if (Objectives.Contains(Objective))/// if objective is already added
    {
        for (auto Item : AllItems)
        {
            if (Item->ReferencedObjective == Objective)
                return Item; /// Return Parent if already added
        }
    }
   
    ///Create new element
    TSharedPtr<FObjectiveItem> Element = MakeShareable(new FObjectiveItem(Objective->GetFName().ToString()));
    Element->ReferencedObjective = Objective;
    Element->ValueText = Objective->Text;
   
    ///Add new element to be tracked
    Objectives.Add(Objective);
    AllItems.Add(Element);


    if (Objective->Parent)     ///Check if objective is not a top layer objective ( have no parents)
    {
       auto ParentElement = AddChild(Objective->Parent.Get()); /// Add a new element for parent ( or get if exists)

       ParentElement->Children.Add(Element);
       if(!ParentElement->ReferencedObjective->SubObjectives.Contains(Element->ReferencedObjective))
          ParentElement->ReferencedObjective->SubObjectives.Add(Element->ReferencedObjective);
      
       ParentElement->ReferencedObjective = Objective->Parent.Get();
       
       Element->Parent = ParentElement;
       Element->ReferencedObjective->Parent = ParentElement->ReferencedObjective;
    }

    return Element;
}


void SOutlinerHierarchy::Construct(const FArguments& Args)
{
    SAssignNew(HierarchyItemsView, STreeView<TSharedPtr<FObjectiveItem> >)
        .ItemHeight(40.0f)
        .TreeItemsSource(&HierarchyItems)
        .OnGenerateRow(this, &SOutlinerHierarchy::HandleGenerateHierarchyElement)
        .OnGetChildren(this, &SOutlinerHierarchy::OnHierarchyStatusGetChildren)
        .OnMouseButtonDoubleClick(this, &SOutlinerHierarchy::Hierarchy_OnMouseDoubleClick)
        .OnContextMenuOpening(this, &SOutlinerHierarchy::MakeContextMenu)
        .SelectionMode(ESelectionMode::Single)
        .ClearSelectionOnClick(false)
        .Visibility(EVisibility::Visible);
    


    //Create Background
    static const FSlateBrush* Image = FNarraStyle::Get()->CreateBackgroundBrush(FLinearColor(0.0481718, 0.0481718, 0.0481718));

    Border = SNew(SBorder)
    .BorderImage(Image)
    .Padding(FMargin(5, 0, 5, 0))
    [
        HierarchyItemsView.ToSharedRef()
    ];

    ChildSlot
    [
        Border.ToSharedRef()
    ];  
  
    ForceRefreshHierarchyOutliner();
   // RefreshHierarchyOutliner();
}

TSharedRef<ITableRow> SOutlinerHierarchy::HandleGenerateHierarchyElement(TSharedPtr<FObjectiveItem> InItem, const TSharedRef<STableViewBase>& OwnerTable)
{
    FFormatNamedArguments Arguments;
    Arguments.Add(TEXT("ItemText"), FText::FromString(InItem->ItemText));
    Arguments.Add(TEXT("ValueText"), InItem->ValueText);
   
    if(CutObjective && InItem->ReferencedObjective == CutObjective->ReferencedObjective)
    { 
        return SNew(STableRow<TSharedPtr<FOutlinerItem> >, OwnerTable)
            [
                SNew(SHorizontalBox)
                + SHorizontalBox::Slot()
                .AutoWidth()
                [
                 SNew(STextBlock)
                .Text(FText::FromString(InItem->ItemText))
                .ColorAndOpacity(FColorList::Orange)
               // .Font(FNarraStyle::Get()->GetFontStyle("LR12"))
                ]
             + SHorizontalBox::Slot()
              .Padding(4.0f, 0, 0, 0)
              [
                SNew(STextBlock)
               .Text(FText::Format(LOCTEXT("OutlinerObjectiveItemValue", "{ItemText}: {ValueText}"), Arguments))
               .ColorAndOpacity(FColorList::Orange)
              // .Font(FNarraStyle::Get()->GetFontStyle("LR12"))
              ]
            ];
    }
    else
    {
        return SNew(STableRow<TSharedPtr<FOutlinerItem> >, OwnerTable)
            [ 
                    SNew(SVerticalBox)
                    + SVerticalBox::Slot()
                    .AutoHeight()
                    [
                         SNew(STextBlock)
                         .Text(FText::FromString(InItem->ItemText))
                         .ColorAndOpacity(FColorList::White)
                        // .Font(FNarraStyle::Get()->GetFontStyle("LR12"))
                    ]
                    + SVerticalBox::Slot()
                    .Padding(4.0f, 0, 0, 0)
                    [
                         SNew(STextBlock)
                         .Text(InItem->ValueText)
                         .ColorAndOpacity(FColorList::Grey)
                        // .Font(FNarraStyle::Get()->GetFontStyle("LR12"))
                    ]
            ];
    }
}


void SOutlinerHierarchy::OnHierarchyStatusGetChildren(TSharedPtr<FObjectiveItem> InItem, TArray< TSharedPtr<FObjectiveItem> >& OutItems)
{
    OutItems = InItem->Children;
}

TSharedPtr<SWidget> SOutlinerHierarchy::MakeContextMenu()
{
    TSharedPtr<SVerticalBox> ContextMenu = SNew(SVerticalBox);

    ContextMenu->AddSlot()
        .AutoHeight()
        [
            SNew(STextBlock)
            .Text(FText::FromString("Action " + HierarchyItemsView->GetSelectedItems()[0]->ItemText))
        .ColorAndOpacity(FColorList::Grey)
        .Font(FNarraStyle::Get()->GetFontStyle("LR10"))
        ];

    ContextMenu->AddSlot()
        .AutoHeight()
        [
            SNew(SButton)
            .OnClicked_Lambda([this]()
            {
                auto items = HierarchyItemsView->GetSelectedItems();
                 CutObjective = items[0];
                // HierarchyItemsView->RebuildList();
                 ForceRefreshHierarchyOutliner();
                // RefreshHierarchyOutliner();
                 return FReply::Handled();
             })
            .Content()
            [
             SNew(STextBlock)
               .Text(FText::FromString("Cut"))
            ]
        ];


    if (CutObjective )
    {
        ContextMenu->AddSlot()
            .AutoHeight()
            [
                 SNew(STextBlock)
                .Text(FText::FromString("Actions:"))
                .ColorAndOpacity(FColorList::Grey)
                .Font(FNarraStyle::Get()->GetFontStyle("LR10"))
            ];
        ContextMenu->AddSlot()
            .AutoHeight()
            [
                SNew(SButton)
                .OnClicked_Lambda([this]()
                 {
                    if (!CutObjective)
                        return FReply::Unhandled();

                    MakeChild();
                    return FReply::Handled();
                 })
                .Content()
                [
                SNew(STextBlock)
                .Text(FText::FromString("Paste as child"))
                ]
            ];
        ContextMenu->AddSlot()
            .AutoHeight()
            [
                SNew(SButton)
                .OnClicked_Lambda([this]()
                  {
                    if (!CutObjective)
                        return FReply::Unhandled();
                    
                    MakeSibling();
                     return FReply::Handled();
                 })
                .Content()
                [
                    SNew(STextBlock)
                    .Text(FText::FromString("Paste as sibling"))
                ]
            ];
    }
      return ContextMenu.ToSharedRef();
}

void SOutlinerHierarchy::Hierarchy_OnMouseDoubleClick(TSharedPtr<FObjectiveItem> InItem)
{
    GEditor->GetEditorSubsystem<UAssetEditorSubsystem>()->OpenEditorForAssets({ InItem->ReferencedObjective });
}

void SOutlinerHierarchy::MakeChild()
{
    auto Parent = HierarchyItemsView->GetSelectedItems()[0];
   
    if (CutObjective->ReferencedObjective == Parent->ReferencedObjective)
        return;
    
    if (Parent->Children.Contains(CutObjective))
        return;

    HierarchyItems.Remove(CutObjective);

    if (auto Item = CutObjective->Parent)
    {
        Item->Children.Remove(CutObjective);
        CutObjective->Parent = nullptr;
        CutObjective->ReferencedObjective->Parent = nullptr;
    }

    Parent->ReferencedObjective->Modify();
    CutObjective->ReferencedObjective->Modify();

    CutObjective->ReferencedObjective->Parent = Parent->ReferencedObjective;
    CutObjective->Parent = Parent;
    Parent->Children.Add(CutObjective);
    
    FEditorFileUtils::EPromptReturnCode ReturnCode = FEditorFileUtils::PR_Failure;

    ///Save asset after changing its hierarchy
    if (bAutoSave)
        ReturnCode = SaveAsset(CutObjective->ReferencedObjective);

    /// Clear previously selected item
    CutObjective = nullptr;

    CollectObjectives();

    ///Refresh tree to include new changes
   // ForceRefreshHierarchyOutliner();
    RefreshHierarchyOutliner();
}

void SOutlinerHierarchy::MakeSibling()
{
    auto Sibling = HierarchyItemsView->GetSelectedItems()[0];

    if (Sibling->Parent == CutObjective->Parent)
    {
        return;
    }

    HierarchyItems.Remove(CutObjective);

    if (auto Item = CutObjective->Parent)
    {
        Item->Children.Remove(CutObjective);
        CutObjective->Parent = nullptr;
        CutObjective->ReferencedObjective->Parent = nullptr;
    }

    auto Parent = Sibling->Parent;

    if (Parent)
    {
        CutObjective->ReferencedObjective->Modify();
        CutObjective->ReferencedObjective->Parent = Parent->ReferencedObjective;
        CutObjective->Parent = Parent;
        Parent->Children.Add(CutObjective);
        
        FEditorFileUtils::EPromptReturnCode ReturnCode = FEditorFileUtils::PR_Failure;

        ///Save asset after changing its hierarchy
        if(bAutoSave)
            ReturnCode = SaveAsset(CutObjective->ReferencedObjective);
    }
    else
    {
        CutObjective->ReferencedObjective->Modify();
        CutObjective->ReferencedObjective->Parent =nullptr;
        CutObjective->Parent = nullptr;
        HierarchyItems.Add(CutObjective);

        FEditorFileUtils::EPromptReturnCode ReturnCode = FEditorFileUtils::PR_Failure;

        ///Save asset after changing its hierarchy
        if (bAutoSave)
            ReturnCode = SaveAsset(CutObjective->ReferencedObjective);
    }
   
    /// Clear previously selected item
    CutObjective = nullptr;
   
    //CollectObjectives();
    ///Refresh tree to include new changes
    //ForceRefreshHierarchyOutliner();
    RefreshHierarchyOutliner();
}

FEditorFileUtils::EPromptReturnCode SOutlinerHierarchy::SaveAsset(UDataAsset * Asset)
{
    //auto Asset = CutObjective->ReferencedObjective;
    /// Create and collect data to make save
    FString AssetDir = Asset->GetPathName();
    IFileManager::Get().MakeDirectory(*AssetDir);
    FString SavePath = FString::Printf(TEXT("%sTemp-%u-%s"), *AssetDir,0, *FPaths::GetCleanFilename(Asset->GetName()));
    UPackage* const AssetPackage = Asset->GetOutermost();
    AssetPackage->MarkPackageDirty(); 

    /// Create Array of data to save
    TArray< UPackage*> AssetsToSave;
    AssetsToSave.Add(AssetPackage);
    
    ///Save created packages
    FEditorFileUtils::EPromptReturnCode ReturnCode;
    ReturnCode = FEditorFileUtils::PromptForCheckoutAndSave(AssetsToSave, true, /*bPromptToSave=*/ true);
    
    return ReturnCode;
}

#undef LOCTEXT_NAMESPACE