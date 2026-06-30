#include "SOutliner.h"
#include "UnrealNarraEditor/NarraEditorPCH.h"
#include "Widgets/Views/STableViewBase.h"
#include "Widgets/Layout/SScrollBorder.h"
#include "Editor/UnrealEd/Public/Toolkits/AssetEditorManager.h"
#include "Editor/Story/StoryEditor.h"
#include "Runtime/Story/NarraStory.h"

#include "Runtime/Fact/NarraFact.h"
#include "Runtime/Objective/NarraObjective.h"

#include "Runtime/AssetRegistry/Public/IAssetRegistry.h"
#include "Runtime/AssetRegistry/Public/AssetRegistryModule.h"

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

#include "Widgets/Views/SListView.h"
#include "Runtime/Slate/Public/Widgets/Views/STreeView.h"
#include "Editor/Story/Outliner/OutlinerElement.h"
#include "Runtime/Engine/Classes/Sound/SoundCue.h"

#include "Editor/Story/Nodes/DialogueLine/StoryGraphNode_DialogueLine.h"
#include "Runtime/Story/Blocks/DialogueLine/StoryBlock_DialogueLine.h"

#include "Runtime/Slate/Public/Widgets/Input/SSearchBox.h"
#include "Runtime/SlateCore/Public/Styling/SlateIconFinder.h"

#include "Runtime/Story/Blocks/Reroute/StoryBlock_Reroute.h"

#include "Widgets/Layout/SSeparator.h"

#include "Editor/Story/Nodes/StoryGraphNode.h"


void SNOutliner::Construct(const FArguments& Args)
{

    SAssignNew(OutlinerRoot, SVerticalBox);
    SAssignNew(OutlinerTreeRoot, SScrollBox);

    ExpandedStories.Empty();
    ExpandedBlocks.Empty();

    ConstructOutliner(OutlinerRoot.ToSharedRef());
    
    GatherExistingEntityTypes();
    GatherExistingNodeTypes();
    
    ///Hide filters tab on widget construction to avoid showing new outliner with opened filters tab.
    ScrollBox->SetVisibility(EVisibility::Collapsed);
    
    ChildSlot
    [
        Border.ToSharedRef()
        //OutlinerRoot.ToSharedRef()
    ];
    
    bShowBlocks = true;
   
    /// Change view from Local to Global scope
    bLocalTreeView = true;
    
    RefreshOutliner();
}

void SNOutliner::ConstructOutliner(TSharedPtr<SVerticalBox> Root)
{
    //Create Background
    static const FSlateBrush* Image = FNarraStyle::Get()->CreateBackgroundBrush(FLinearColor(0.0481718, 0.0481718, 0.0481718));

    Border = SNew(SBorder)
        .BorderImage(Image)
        .Padding(FMargin(5, 0, 5, 0))
        [
            OutlinerRoot.ToSharedRef()
        ];


    SAssignNew(OutlinerItemsView, STreeView<TSharedPtr<FOutlinerItem> >)
    .ItemHeight(40.0f)
    .TreeItemsSource(&OutlinerItems)     
    .OnGenerateRow(this, &SNOutliner::HandleGenerateOutlinerElement)
    .OnGetChildren(this, &SNOutliner::OnLogStatusGetChildren)
    .OnExpansionChanged(this, &SNOutliner::OnExpansionChanged)
    .OnMouseButtonClick(this, &SNOutliner::Outliner_OnMouseClick)
    .OnMouseButtonDoubleClick(this, &SNOutliner::Outliner_OnMouseDoubleClick)
    .SelectionMode(ESelectionMode::Single)
    .Visibility(EVisibility::Visible);

    OutlinerRoot->AddSlot()
    .AutoHeight()
    [
       CreateFullOutlinerWidget()
    ];
        
    SAssignNew(ScrollBox, SScrollBox);
    DrawFiltersMode(ScrollBox);
    OutlinerRoot->AddSlot()
    .AutoHeight()
        [
            ScrollBox.ToSharedRef()
        ];
    OutlinerTreeRoot->AddSlot()
        [
            OutlinerItemsView.ToSharedRef()
        ];
    OutlinerRoot->AddSlot()
        [
            OutlinerTreeRoot.ToSharedRef()
            
        ];
        
    RefreshOutliner();
}

void SNOutliner::CreateFilterButtons(TSharedPtr < SHorizontalBox >  Parent)
{
    ShowFiltersButton = SNew(SButton)
    .OnClicked_Lambda([this]
    {  
      if (ScrollBox->GetVisibility() == EVisibility::Visible)
      {
       ScrollBox->SetVisibility(EVisibility::Collapsed);
      }else
       ScrollBox->SetVisibility(EVisibility::Visible);
      return FReply::Handled();
    });

    TSharedPtr <STextBlock> TextBlockFilter = SNew(STextBlock);
    

    ///Build filter button text
    FString ButtonText = "Filters";
    TextBlockFilter->SetText(FText::FromString(ButtonText));
    //ShowFiltersButton->SetContent(TextBlockFilter.ToSharedRef());
    ShowFiltersButton->SetContent(SNew(SHorizontalBox)
        + SHorizontalBox::Slot()
        .AutoWidth()
        .HAlign(HAlign_Center)
        .VAlign(VAlign_Center)
        .Padding(4, 1,0,0)
        [
            SNew(SImage)
            .Image(FNarraStyle::Get()->GetBrush("Icon.Filter"))
            .ColorAndOpacity(FSlateColor(FLinearColor(0,0,0,0.7)))
        ]
        +SHorizontalBox::Slot()  
        .VAlign(VAlign_Center)
        .Padding(4,0)
        [
            SNew(STextBlock)
            .Text(FText::FromString("Filters"))
        ]);


    ShowFiltersButton->SetContentPadding(FMargin(0, 5, 0, 5));
    TSharedPtr <STextBlock> TextBlockSelectAllFilter = SNew(STextBlock);
    
    TSharedPtr <SButton > ToggleViewButton = SNew(SButton)
    .OnClicked_Lambda([this]
    {
     bShowBlocks = !bShowBlocks;
     RefreshOutliner();
     return FReply::Handled();
    });

    TSharedPtr <STextBlock> ToggleTextBlockFilter =
    SNew(STextBlock)
    .Text(FText::FromString("Toggle View"));

    ToggleViewButton->SetContent(ToggleTextBlockFilter.ToSharedRef());
    ToggleViewButton->SetContentPadding(FMargin(0, 5, 0, 5));

    TSharedPtr <SButton > RefreshViewButton = SNew(SButton)
    .OnClicked_Lambda([this]
    {
      RefreshOutliner();
      return FReply::Handled();
    });


    //TODO delete debug stuff
    TSharedPtr <STextBlock> RefreshTextBlockFilter =
    SNew(STextBlock)
    .Text(FText::FromString("Debug refresh to delete in future!!!"));

    RefreshViewButton->SetContent(RefreshTextBlockFilter.ToSharedRef());
    RefreshViewButton->SetContentPadding(FMargin(0, 5, 0, 5));


    TSharedPtr <SHorizontalBox> TopButtonBox = SNew(SHorizontalBox);

    Parent->AddSlot()
    .AutoWidth()
    .HAlign(HAlign_Fill)
    .Padding(5, 5, 5, 5)
    [
      TopButtonBox.ToSharedRef()
    ];
}

void SNOutliner::GatherOutlinerData()
{
    ///BLOCK
    TArray<FString> AssetRefNames;

    ///Collect all story assets from project
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::GetModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetData;
    FName ClassName = FName(UNStory::StaticClass()->GetFName());
    AssetRegistryModule.Get().GetAssetsByClass(ClassName, AssetData);

    for (auto&& Data : AssetData)
    {
        ///Check if Data is a member of UNStory class
       if(!ActiveStory)
           ActiveStory = Cast<UNStory>(Data.GetAsset());


       if (!ActiveStory)
        {
            continue;
        }

       if (OutlinerItems.Num() > 0)
       {
           continue;
       }

        if (bLocalTreeView)
        {
            if (!IsActualActiveStory(ActiveStory))
            {
                continue;
            }
        }

        OutlinerStoryElement = MakeShareable(new FOutlinerItem(ActiveStory->GetFName().ToString()));
        OutlinerStoryElement->HeaderText = ActiveStory->GetFName().ToString();
        OutlinerStoryElement->ElementType = EOutlinerElementType::Story;
        OutlinerStoryElement->Story = ActiveStory;

        for (UNStoryBlock* Block : ActiveStory->GetBlocks())
        {
            if (bShowBlocks)
            {
                FString BlockClassName;

                UNStoryBlock_Action* ActionBLock = Cast<UNStoryBlock_Action>(Block);
                if (ActionBLock)
                {
                    
                    FString Type = ActionBLock->GetActionType().Get()->GetDisplayNameText().ToString();
                    Type.RemoveFromStart("NAction");
                    BlockClassName += " Type:" + Type;
                }
              
                
                UNStoryBlock_DialogueLine* DialogueBLock = Cast<UNStoryBlock_DialogueLine>(Block);
                if (DialogueBLock)
                {
                    FString Line = DialogueBLock->GetText().ToString();
                    
                 BlockClassName += "" + Line;
                }
                
                TSharedPtr<FOutlinerItem> OutlinerBlockElement = MakeShareable(new FOutlinerItem(Block->GetEditorName(), ActiveStory, Block));
                OutlinerBlockElement->HeaderText = "";
                OutlinerBlockElement->ItemText = Block->GetEditorName();
                OutlinerBlockElement->ValueText = BlockClassName;
                OutlinerBlockElement->ElementType = EOutlinerElementType::Block;
                if ((OutlinerBlockElement->ItemText.Contains(SearchText) || OutlinerBlockElement->ValueText.Contains(SearchText) || SearchText == "") && ShouldRenderBlock(Block))
                {
                    OutlinerBlockElement->Parent = OutlinerStoryElement;
                    OutlinerStoryElement->Children.Add(OutlinerBlockElement);

                    for (const TPair<FString, FAssetRefs> AssetRefs : Block->GetAssetRefs())
                    {
                        if (Block->GetClass() == UNStoryGraphNode_Start::StaticClass())
                        {
                            OutlinerStoryElement->Block = Block;
                        }

                        for (const FSoftObjectPath AssetPath : AssetRefs.Value.Refs)
                        {
                            auto* Entity = GetObjectFromPath<UNEntity>(AssetPath);
                            if (Entity)
                            {
                                TSharedPtr<FOutlinerItem> OutlinerAssetElement = MakeShareable(new FOutlinerItem("Entity", Entity->GetName(), ActiveStory, AssetPath));
                                OutlinerAssetElement->ElementType = EOutlinerElementType::Asset;

                                OutlinerAssetElement->Parent = OutlinerBlockElement;
                                OutlinerBlockElement->Children.Add(OutlinerAssetElement);
                            }
                            else
                            {
                                UNFact* Fact = GetObjectFromPath<UNFact>(AssetPath);
                                if (Fact)
                                {
                                    TSharedPtr<FOutlinerItem> OutlinerAssetElement = MakeShareable(new FOutlinerItem("Fact", Fact->GetName(), ActiveStory, AssetPath));
                                    OutlinerAssetElement->ElementType = EOutlinerElementType::Asset;

                                    OutlinerAssetElement->Parent = OutlinerBlockElement;
                                    OutlinerBlockElement->Children.Add(OutlinerAssetElement);
                                }
                                else
                                {
                                    UNObjective* Objective = GetObjectFromPath<UNObjective>(AssetPath);
                                    if (Objective)
                                    {
                                        TSharedPtr<FOutlinerItem> OutlinerAssetElement = MakeShareable(new FOutlinerItem("Objective", Objective->GetName(), ActiveStory, AssetPath));
                                        OutlinerAssetElement->ElementType = EOutlinerElementType::Asset;


                                        OutlinerAssetElement->Parent = OutlinerBlockElement;
                                        OutlinerBlockElement->Children.Add(OutlinerAssetElement);
                                    }
                                    else
                                    {
                                        USoundCue* SoundCue = GetObjectFromPath<USoundCue>(AssetPath);
                                        if (SoundCue)
                                        {
                                            TSharedPtr<FOutlinerItem> OutlinerAssetElement = MakeShareable(new FOutlinerItem("SoundCue", SoundCue->GetName(), ActiveStory, AssetPath));
                                            OutlinerAssetElement->ElementType = EOutlinerElementType::Asset;


                                            OutlinerAssetElement->Parent = OutlinerBlockElement;
                                            OutlinerBlockElement->Children.Add(OutlinerAssetElement);
                                        }

                                        else
                                        {
                                            UNStory* StoryAsset = GetObjectFromPath<UNStory>(AssetPath);
                                            if (StoryAsset)
                                            {
                                                TSharedPtr<FOutlinerItem> OutlinerAssetElement = MakeShareable(new FOutlinerItem("Story", StoryAsset->GetName(), ActiveStory, AssetPath));
                                                OutlinerAssetElement->ElementType = EOutlinerElementType::Story;

                                                OutlinerAssetElement->Parent = OutlinerBlockElement;
                                                OutlinerBlockElement->Children.Add(OutlinerAssetElement);
                                            }

                                        }
                                    }
                                }
                            }

                        }
                    }
                }
            }
            else
            {
                for (const TPair<FString, FAssetRefs> AssetRefs : Block->GetAssetRefs())
                {
                    for (const FSoftObjectPath AssetPath : AssetRefs.Value.Refs)
                    {
                        auto* Entity = GetObjectFromPath<UNEntity>(AssetPath);
                        if (Entity && ShouldRenderEntity(Entity))
                        {
                            TSharedPtr<FOutlinerItem> OutlinerAssetElement = MakeShareable(new FOutlinerItem("Entity", Entity->GetName(), ActiveStory, AssetPath));
                            OutlinerAssetElement->ElementType = EOutlinerElementType::Asset;
                      
                            if (!OutlinerStoryElement->Children.FindByPredicate([OutlinerAssetElement](const auto& Item) { return Item->ValueText == OutlinerAssetElement->ValueText; }))
                            {
                                if (Entity->GetName().Contains(SearchText) || SearchText == "")
                                {
                                    OutlinerAssetElement->Parent = OutlinerStoryElement;
                                    OutlinerStoryElement->Children.Add(OutlinerAssetElement);
                                }
                            }
                        }
                        else
                        {
                            UNFact* Fact = GetObjectFromPath<UNFact>(AssetPath);
                            if (Fact && bShowFacts)
                            {
                                TSharedPtr<FOutlinerItem> OutlinerAssetElement = MakeShareable(new FOutlinerItem("Fact", Fact->GetName(), ActiveStory, AssetPath));
                                OutlinerAssetElement->ElementType = EOutlinerElementType::Asset;

                                if (!OutlinerStoryElement->Children.FindByPredicate([OutlinerAssetElement](const auto& Item) { return Item->ValueText == OutlinerAssetElement->ValueText; }))
                                {
                                    if (Fact->GetName().Contains(SearchText) || SearchText == "")
                                    {
                                        OutlinerAssetElement->Parent = OutlinerStoryElement;
                                        OutlinerStoryElement->Children.Add(OutlinerAssetElement);
                                    }
                                }
                            }
                            else
                            {
                                UNObjective* Objective = GetObjectFromPath<UNObjective>(AssetPath);
                                if (Objective && bShowObjectives)
                                {
                                    TSharedPtr<FOutlinerItem> OutlinerAssetElement = MakeShareable(new FOutlinerItem("Objective", Objective->GetName(), ActiveStory, AssetPath));
                                    OutlinerAssetElement->ElementType = EOutlinerElementType::Asset;


                                    if (!OutlinerStoryElement->Children.FindByPredicate([OutlinerAssetElement](const auto& Item) { return Item->ValueText == OutlinerAssetElement->ValueText; }))
                                    {
                                        if (Objective->GetName().Contains(SearchText) || SearchText == "")
                                        {
                                            OutlinerAssetElement->Parent = OutlinerStoryElement;
                                            OutlinerStoryElement->Children.Add(OutlinerAssetElement);
                                        }
                                    }
                                }
                                else
                                {
                                    USoundCue* SoundCue = GetObjectFromPath<USoundCue>(AssetPath);
                                    if (SoundCue)
                                    {
                                        TSharedPtr<FOutlinerItem> OutlinerAssetElement = MakeShareable(new FOutlinerItem("SoundCue", SoundCue->GetName(), ActiveStory, AssetPath));
                                        OutlinerAssetElement->ElementType = EOutlinerElementType::Asset;

                                        if (!OutlinerStoryElement->Children.FindByPredicate([OutlinerAssetElement](const auto& Item) { return Item->ValueText == OutlinerAssetElement->ValueText; }))
                                        {
                                            if (SoundCue->GetName().Contains(SearchText) || SearchText == "")
                                            {
                                                OutlinerAssetElement->Parent = OutlinerStoryElement;
                                                OutlinerStoryElement->Children.Add(OutlinerAssetElement);
                                            }
                                        }
                                    }
                                    else
                                    {
                                        UNStory* StoryAsset = GetObjectFromPath<UNStory>(AssetPath);
                                        if (StoryAsset)
                                        {
                                            TSharedPtr<FOutlinerItem> OutlinerAssetElement = MakeShareable(new FOutlinerItem("Story", StoryAsset->GetName(), StoryAsset, AssetPath));
                                            OutlinerAssetElement->ElementType = EOutlinerElementType::Story;

                                            if (!OutlinerStoryElement->Children.FindByPredicate([OutlinerAssetElement](const auto& Item) { return Item->ValueText == OutlinerAssetElement->ValueText; }))
                                            {
                                                if (StoryAsset->GetName().Contains(SearchText) || SearchText == "")
                                                {
                                                    OutlinerAssetElement->Parent = OutlinerStoryElement;
                                                    OutlinerStoryElement->Children.Add(OutlinerAssetElement);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        OutlinerItems.Add(OutlinerStoryElement);
    }
}

void SNOutliner::RefreshOutliner()
{
    TArray<UNStory*> ExpandedStoriesLocal;

    ExpandedStoriesLocal.Empty();
    TSet<TSharedPtr<FOutlinerItem>> ExpandedItemSet;
    OutlinerItemsView->GetExpandedItems(ExpandedItemSet);
    
    
        for (auto&  Element : ExpandedItemSet.Array())
        {
            ExpandedStoriesLocal.AddUnique(Element->Story);
        }

    ///Clear all old items
    OutlinerItems.Empty();
    GatherOutlinerData();
    OutlinerItemsView->RequestTreeRefresh();

  
        for (auto Item : OutlinerItems)
        {
            if (ExpandedStoriesLocal.Contains(Item->Story))
            {
                OutlinerItemsView->SetItemExpansion(Item, true);
            }
            for (auto InnerItem : Item->Children)
            {
                for (auto Block : ExpandedBlocks)
                {
                    if (InnerItem->Block == Block)
                    {
                        OutlinerItemsView->SetItemExpansion(InnerItem, true);
                    }
                }
            }
       }
        DrawFiltersMode(ScrollBox);
}

void SNOutliner::SoftRefresh()
{
    if (OutlinerItemsView)
        RefreshOutliner();
        //OutlinerItemsView->RequestTreeRefresh();
}

void SNOutliner::SetContextEditor(FNStoryEditor * Editor)
{
    ContextEditor = Editor;
}

bool SNOutliner::ShouldRenderEntity(UNEntity * Entity)
{
    bool bShouldRenderEntity = false;
    for (auto type : Entity->EntityTypes)
    {
        for (auto Filter : ParamFilters)
        {
            if (type == Filter.Key)
            {
                if (Filter.Value == true)
                {
                    bShouldRenderEntity = true;
                }
            }
        }
    }
    if (Entity->EntityTypes.Num() == 0)
    {
        bShouldRenderEntity = true;
    }
    if (Entity->EntityTypes.Num() == 1 && Entity->EntityTypes[0] == NULL)
    {
         bShouldRenderEntity = true;
    }
    if (Entity->EntityTypes.Num() == 1 && !(Entity->EntityTypes[0] == NULL) && Entity->EntityTypes[0].Get()->GetClass() == UNEntityType::StaticClass())
    {
        bShouldRenderEntity = true;
    }
    return bShouldRenderEntity;
}

bool SNOutliner::ShouldRenderBlock(UNStoryBlock* Block)
{
    bool bShouldRenderBlock = false;
  
        for (auto Filter : GraphFilters)
        {
            if (Block->GetClass() == Filter.Key)
            {
                if (Filter.Value == true)
                {
                    bShouldRenderBlock = true;
                }
            }
        }
    return bShouldRenderBlock;
}


bool SNOutliner::IsActualActiveStory(UNStory * Story)
{
    if (ActiveStory)
      return(ActiveStory == Story);
   
    else
    return false;
}

void SNOutliner::GatherExistingEntityTypes()
{
    for (TObjectIterator<UClass> It; It; ++It)
    {
        if (It->IsChildOf(UNEntityType::StaticClass()) && !It->HasAnyClassFlags(CLASS_Abstract))
        {
            if (!ParamFilters.Contains(*It)) // Not Working TODO fix
            {
                FString Name = It->GetName();
              //  if (Name != "NEntityType") /// filter out base class
                    ParamFilters.Add(*It, true);
            }
        }
    }
}

void SNOutliner::GatherExistingNodeTypes()
{
    for (TObjectIterator<UClass> It; It; ++It)
    {
        if (It->IsChildOf(UNStoryBlock::StaticClass()) && !It->HasAnyClassFlags(CLASS_Abstract))
        {
            if (*It == UNStoryBlock_Reroute::StaticClass())
            {
                GraphFilters.Add(*It, false);
            }
            else if (!GraphFilters.Contains(*It)) 
                GraphFilters.Add(*It, true);
        }
    }
}

void SNOutliner::DrawFiltersMode(TSharedPtr <SScrollBox> Parent)
{
    Parent->ClearChildren();
    TSharedPtr <SHorizontalBox> FilterSettingsBox = SNew(SHorizontalBox);
   
    
    SAssignNew(FilterSettingsContentButtonClear, SButton)
    .OnClicked_Lambda([this]
    {
        if (bShowBlocks)
        {
            for (auto&& Pair : GraphFilters)
            {
                if (Pair.Key == UNStoryBlock_Reroute::StaticClass())
                {
                    Pair.Value = false;

                }else
                Pair.Value = false;
            }
        }
        else
        {
            for (auto&& Pair : ParamFilters)
            {
                Pair.Value = false;
            }
            
           FactCheckBox->SetIsChecked(ECheckBoxState::Unchecked);
            bShowFacts = false;
            ObjectiveCheckBox->SetIsChecked(ECheckBoxState::Unchecked);
            bShowObjectives = false;

        }

        RefreshOutliner();
        return FReply::Handled();
    });

    TSharedPtr <STextBlock> TextBlockFilterContentClear = SNew(STextBlock);
    TextBlockFilterContentClear->SetText(FText::FromString("ClearSelected"));
    FilterSettingsContentButtonClear->SetContent(TextBlockFilterContentClear.ToSharedRef());

    FilterSettingsBox->AddSlot()
    .AutoWidth()
    .HAlign(HAlign_Center)
    [
        FilterSettingsContentButtonClear.ToSharedRef()
    ];


     ///Select All
     TSharedPtr<SButton> FilterSettingsContentButtonSelect;

     SAssignNew(FilterSettingsContentButtonSelect, SButton)
         .OnClicked_Lambda([this]
     {
         if (bShowBlocks)
         {
             for (auto&& Pair : GraphFilters)
             {
                 if(Pair.Key == UNStoryBlock_Reroute::StaticClass())
                 { 
                     Pair.Value = false;

                 }else
                 Pair.Value = true;
             }
         }
         else
         {
             for (auto&& Pair : ParamFilters)
             {
                 Pair.Value = true;
             }

             FactCheckBox->SetIsChecked(ECheckBoxState::Unchecked);
             bShowFacts = true;
             ObjectiveCheckBox->SetIsChecked(ECheckBoxState::Unchecked);
             bShowObjectives = true;
         }


         RefreshOutliner();
         return FReply::Handled();
     });


     TSharedPtr <STextBlock> TextBlockFilterContentSelect = SNew(STextBlock);
     TextBlockFilterContentSelect->SetText(FText::FromString("Select All"));
     FilterSettingsContentButtonSelect->SetContent(TextBlockFilterContentSelect.ToSharedRef());



     FilterSettingsBox->AddSlot()
         .AutoWidth()
         .HAlign(HAlign_Center)
         [
             FilterSettingsContentButtonSelect.ToSharedRef()
         ];


     ///Add filters buttons to parent
     Parent->AddSlot()
         .VAlign(VAlign_Center)
         .HAlign(HAlign_Left)
         .Padding(0, 0, 0, 10)
         [
             FilterSettingsBox.ToSharedRef()
         ];



     
     bIsFiltersSetToContent = !bShowBlocks;
    if (bIsFiltersSetToContent)
    {
        ///Old Content label
        TSharedPtr < STextBlock> DataTextBlock = SNew(STextBlock)
        .Text(FText::FromString("Data"));

         Parent->AddSlot()
         .VAlign(VAlign_Fill)
         .Padding(0, 0, 0, 5)
         [
           DataTextBlock.ToSharedRef()
         ];

        ///Facts
        TSharedPtr <SHorizontalBox> FactBox = SNew(SHorizontalBox);
        TSharedPtr < STextBlock> FactTextBlock = SNew(STextBlock);
        FactCheckBox = SNew(SCheckBox)
        .IsChecked(bShowFacts ? ECheckBoxState::Checked : ECheckBoxState::Unchecked)
        .OnCheckStateChanged_Lambda([this](ECheckBoxState bChecked)
        {
           bShowFacts = bChecked == ECheckBoxState::Checked;
           RefreshOutliner();
        });
        FString FactText = TEXT("Fact");
       

        ///Search 
        if (FactText.Contains(SearchText) || SearchText == "")
        {
          FactTextBlock->SetText((FText::FromString(FactText)));

          FactBox->AddSlot()
          .HAlign(HAlign_Left)
          .AutoWidth()
          [
            FactCheckBox.ToSharedRef()
          ];
          FactBox->AddSlot()
              .HAlign(HAlign_Left)
              .AutoWidth()
              .Padding(0, 0, 4, 0)
              [
                  SNew(SImage)
                 .Image(FNarraStyle::Get()->GetBrush("NodeIcon.Fact"))
              ];
          FactBox->AddSlot()
          .HAlign(HAlign_Left)
          .AutoWidth()
          [
            FactTextBlock.ToSharedRef()
          ];

          Parent->AddSlot()
          .VAlign(VAlign_Fill)
          .Padding(0, 4, 0, 0)
          [
             FactBox.ToSharedRef()
          ];
        }

        ///Objectives
        TSharedPtr <SHorizontalBox> ObjectiveBox = SNew(SHorizontalBox);
        TSharedPtr < STextBlock> ObjectiveTextBlock = SNew(STextBlock);
        ObjectiveCheckBox = SNew(SCheckBox)
        .IsChecked(bShowObjectives ? ECheckBoxState::Checked : ECheckBoxState::Unchecked)
        .OnCheckStateChanged_Lambda([this](ECheckBoxState bChecked)
        {
            bShowObjectives = bChecked == ECheckBoxState::Checked;
            RefreshOutliner();
        });

        FString ObjectiveText = TEXT("Objective");

        ///Search 
        if (ObjectiveText.Contains(SearchText) || SearchText == "")
        {
            ObjectiveTextBlock->SetText((FText::FromString(ObjectiveText)));

            ObjectiveBox->AddSlot()
            .HAlign(HAlign_Left)
            .AutoWidth()
            [
               ObjectiveCheckBox.ToSharedRef()
            ];
            ObjectiveBox->AddSlot()
                .HAlign(HAlign_Left)
                .AutoWidth()
                .Padding(0, 0, 4, 0)
                [
                    SNew(SImage)
                    .Image(FNarraStyle::Get()->GetBrush("NodeIcon.Objective"))
                ];

            ObjectiveBox->AddSlot()
            .HAlign(HAlign_Left)
            .AutoWidth()
            [
               ObjectiveTextBlock.ToSharedRef()
            ];

            Parent->AddSlot()
            .VAlign(VAlign_Fill)
            .Padding(0, 4, 0, 0)
            [
              ObjectiveBox.ToSharedRef()
            ];
        }

        ///Entity label
        TSharedPtr < STextBlock> EntityTextBlock = SNew(STextBlock)
        .Text(FText::FromString("Entity Types"));

        Parent->AddSlot()
        .VAlign(VAlign_Fill)
        .Padding(0, 10, 0, 5)
        [
          EntityTextBlock.ToSharedRef()
        ];
        ParamFilters.Empty();

        GatherExistingEntityTypes();
        
        for (auto&& Pair : ParamFilters)
        {
            bool* FilterValue = &Pair.Value;
            TSharedPtr <SHorizontalBox> insideBox = SNew(SHorizontalBox);
            TSharedPtr < STextBlock> insideTextBlock = SNew(STextBlock);
            TSharedPtr <SCheckBox> insideCheckBox = SNew(SCheckBox)
            .IsChecked(Pair.Value ? ECheckBoxState::Checked : ECheckBoxState::Unchecked)
            .OnCheckStateChanged_Lambda([this, FilterValue](ECheckBoxState bChecked)
            {
                *FilterValue = (bChecked == ECheckBoxState::Checked);
                RefreshOutliner();
            });
        
            FString UClassName;
           
            if (Pair.Key == NULL)
                UClassName = Pair.Key->GetDisplayNameText().ToString();
            else
                continue;

            ///Search 
            if (UClassName.Contains(SearchText) || SearchText == "")
            {
                if (UClassName.Contains("NEntity"))
                {
                    UClassName.RemoveFromStart("NEntity "); 
                }
                insideTextBlock->SetText((FText::FromString(UClassName)));

                if (UClassName.Contains("UNEntityTypeCharacter"))
                {
                    // TODO Set Icon
                }else if (UClassName.Contains("UNEntityTypeObject"))
                      {
                        // TODO Set Icon
                      } else if (UClassName.Contains("UNEntityTypeLocation"))
                             {
                                // TODO Set Icon
                              } else
                                {
                                    // TODO Set Icon
                                }


                insideBox->AddSlot()
                .HAlign(HAlign_Left)
                .AutoWidth()
                [
                   insideCheckBox.ToSharedRef()
                ];
               
                insideBox->AddSlot()
                .HAlign(HAlign_Left)
                .AutoWidth()
                .Padding(0, 0, 4, 0)
                [
                    SNew(SImage)
                    .Image(FNarraStyle::Get()->GetBrush("NodeIcon.Entity"))
                ];

                insideBox->AddSlot()
                .HAlign(HAlign_Left)
                .AutoWidth()
                [
                    insideTextBlock.ToSharedRef()
                ];

                Parent->AddSlot()
                .VAlign(VAlign_Fill)
                .Padding(0, 4, 0, 0)
                [
                   insideBox.ToSharedRef()
                ];

            }
        }
    }
    else
    {
        ///Nodes label
        TSharedPtr < STextBlock> NodesTextBlock = SNew(STextBlock)
        .Text(FText::FromString("Node types"));

        Parent->AddSlot()
        .VAlign(VAlign_Fill)
        .Padding(0, 0, 0, 5)
        [
          NodesTextBlock.ToSharedRef()
        ];

        GatherExistingNodeTypes();
        for (auto&& Pair : GraphFilters)
        {
            bool* FilterValue = &Pair.Value;
            TSharedPtr <SHorizontalBox> insideBox = SNew(SHorizontalBox);
            TSharedPtr < STextBlock> insideTextBlock = SNew(STextBlock);
            TSharedPtr <SCheckBox> insideCheckBox = SNew(SCheckBox)
            .IsChecked(Pair.Value ? ECheckBoxState::Checked : ECheckBoxState::Unchecked)
            .OnCheckStateChanged_Lambda([this, FilterValue](ECheckBoxState bChecked)
            {
                *FilterValue = (bChecked == ECheckBoxState::Checked);
                RefreshOutliner();
            });

            FString UClassName = Pair.Key->GetDisplayNameText().ToString();
            if (UClassName != "NStory Block Reroute") {
                ///Search 
                if (UClassName.Contains(SearchText) || SearchText == "")
                {

                    if (UClassName.Contains("NStory Block "))
                        UClassName.RemoveFromStart("NStory Block ");

                    insideTextBlock->SetText((FText::FromString(UClassName)));
                    insideBox->AddSlot()
                        .HAlign(HAlign_Left)
                        .VAlign(VAlign_Center)
                        .AutoWidth()
                        .Padding(0,0,0,0)
                        [
                            insideCheckBox.ToSharedRef()
                        ];

                    ///Icon
                    FSlateColor IconColor;
                    FString ReplaceFrom = " ";
                    FString ReplaceTo = "";
                    FString StylePath = UClassName.Replace(*ReplaceFrom, *ReplaceTo);

                    if (StylePath.Contains("Custom"))
                    {
                        StylePath = "NodeIcon.Custom";
                    }
                    else {
                        StylePath = "NodeIcon." + StylePath;
                    }
                    FName StyleName = FName(*StylePath);

                    auto* brush = FNarraStyle::Get()->GetBrush(StyleName);

                    if (bShowBlocks)
                    {
                        auto* NodeClass = FNStoryEditor::GetMatchingNodeClass(Pair.Key);
                        if (NodeClass)
                        {
                            auto * Node = Cast<UNStoryGraphNode>(NodeClass->GetDefaultObject());
                            IconColor = Node->GetNodeTitleColor();
                        }
                        else
                            IconColor = FLinearColor::Gray;

                    }

                    insideBox->AddSlot()
                        .HAlign(HAlign_Left)
                        .AutoWidth()
                        .VAlign(VAlign_Center)
                        .Padding(0,0,4,0)
                        [
                            SNew(SImage)
                            .ColorAndOpacity(IconColor)
                            .Image(brush)

                        ];

                    insideBox->AddSlot()
                        .HAlign(HAlign_Left)
                        .AutoWidth()
                        .VAlign(VAlign_Center)
                        [
                            insideTextBlock.ToSharedRef()
                        ];

                    Parent->AddSlot()
                        .VAlign(VAlign_Fill)
                        .Padding(0,6,0,0)
                        [
                            insideBox.ToSharedRef()
                        ];
                }
            }
            else
            {
                *FilterValue = false;
            }
        }
    }
    Parent->AddSlot()
        .VAlign(VAlign_Fill)
        .Padding(0, 8, 0, 8)
        [
          SNew(SSeparator) 
        ];
}

void SNOutliner::SetActiveStory(UNStory * Story)
{
    ActiveStory = Story;
}

void SNOutliner::SetTreeContextToLocal(bool isLocal)
{
    bLocalTreeView = isLocal;
    RefreshOutliner();
}

TSharedRef<SVerticalBox> SNOutliner::CreateFullOutlinerWidget()
{
    ///Local Variables
    SAssignNew(ScrollBox, SScrollBox);
    TSharedPtr <SHorizontalBox> ButtonBox = SNew(SHorizontalBox);

    ///Create filter buttons and add to the root panel
    CreateFilterButtons(ButtonBox);
    SAssignNew(SearchPanel, SHorizontalBox);
    SAssignNew(SearchClear, SButton)
    .Text(FText::FromString("X"))
    .OnClicked_Lambda([this]
    {
        SearchText = "";
        RefreshOutliner();
        return FReply::Handled();
    });

    SAssignNew(SearchField, SSearchBox)
    //.Text(FText::FromString(SearchText))
    .OnTextChanged_Lambda([this](const FText& NewValue )
    {
        SearchText = NewValue.ToString();
        RefreshOutliner();

        SearchField->SetText(NewValue);
    });

    SearchPanel->AddSlot()
    .AutoWidth()
    .HAlign(HAlign_Fill)
    .FillWidth(256)
     [
       SearchField.ToSharedRef()
     ];

    SearchPanel->AddSlot()
        .AutoWidth()
        .HAlign(HAlign_Center)
        .Padding(5,0,0,0)
        [
            ShowFiltersButton.ToSharedRef()
        ];

    if (SearchText != "")
    {
        SearchPanel->AddSlot()
        .AutoWidth()
        .MaxWidth(32)
        [
          SearchClear.ToSharedRef()
        ];
    }

    OutlinerRootBox->AddSlot()
    .HAlign(HAlign_Fill)
    .MaxHeight(25.0f)
    .VAlign(VAlign_Fill)
    .AutoHeight()
    .Padding(5, 5, 5, 5)
     [
         SearchPanel.ToSharedRef()
     ];

    OutlinerRootBox->AddSlot()
    .HAlign(HAlign_Left)
    .MaxHeight(50.0f)
    .AutoHeight()
    [
        ButtonBox.ToSharedRef()
    ];
 
    TSharedPtr <SHorizontalBox> OptionBox = SNew(SHorizontalBox);
    TSharedPtr < STextBlock> OptionTextBlock = SNew(STextBlock)
    .Text(FText::FromString("Tree view"));
    TSharedPtr <SCheckBox> OptionCheckBox = SNew(SCheckBox)
    .IsChecked(bShowBlocks ? ECheckBoxState::Checked : ECheckBoxState::Unchecked)
    .OnCheckStateChanged_Lambda([this](ECheckBoxState bChecked)
    {
        bShowBlocks = (bChecked == ECheckBoxState::Checked);
        bIsFiltersSetToContent = !bShowBlocks;
        RefreshOutliner();
    });
    return OutlinerRootBox.ToSharedRef();
}

void SNOutliner::HighlightAllNodesWithAsset(UNStory * Story, FSoftObjectPath AssetPath)
{
    auto Editor = FUnrealNarraEditorModule::GetEditor<FNStoryEditor>(Story);
    if (Editor)
    {
        Editor->GetActiveView()->ClearSelectionSet();

        auto Graph = Editor->GetActiveStoryGraph();
        for (auto Node : Graph->Nodes)
        {
            if (UNStoryGraphNode* StoryNode = Cast<UNStoryGraphNode>(Node))
            {
                for (auto ThisAssetPath : StoryNode->GetBlock()->GetAssetRefs())
                {
                    for (auto Ref : ThisAssetPath.Value.Refs)
                        if (Ref == AssetPath)
                            Editor->GetActiveView()->SetNodeSelection(Node, true);
                }
            }
        }
        Editor->GetActiveView()->ZoomToFit(true);
    }
}

void SNOutliner::UpdateActiveStory(UNStory* Story)
{
    ActiveStory = Story;
}

void SNOutliner::SetShowBlocks(bool InState)
{
    bShowBlocks = InState; 
}


FName SNOutliner::GetSlateIconNameForAsset(TSharedPtr<FOutlinerItem> InItem)
{
    FString StylePath = InItem->ItemText;
    if (!StylePath.Contains("Entity"))
    {
        StylePath = "NodeIcon.Asset";
    }
    else {
        StylePath = "NodeIcon." + StylePath;
    }

    return FName(*StylePath);
}


void SNOutliner::FocusOnBlock(UNStory * Story, UNStoryBlock* Block)
{
    auto Editor = FNStoryEditor::OpenStory(Story);

    auto* NodeToFocus = Editor->GetActiveStoryGraph()->FindStoryNode(Block);
    Editor->FocusWindow(NodeToFocus);

    if (NodeToFocus)
        Editor->GetActiveView()->SetNodeSelection(NodeToFocus, true);
}

void SNOutliner::FocusNextAssetOfSelected(UNStory* Story, FSoftObjectPath AssetPath)
{
    if (auto Editor = FUnrealNarraEditorModule::GetEditor<FNStoryEditor>(Story))
    {
        Editor->GetActiveView()->ClearSelectionSet();
    }

    if (SelectedAssetPath == AssetPath)
    {
        FocusOnBlock(Story, SelectedAssetsReferencedBlocks[ActualSelectedAssetID]);
        ActualSelectedAssetID++;
        if (!SelectedAssetsReferencedBlocks.IsValidIndex(ActualSelectedAssetID))
            ActualSelectedAssetID = 0;

        FocusOnBlock(Story, SelectedAssetsReferencedBlocks[ActualSelectedAssetID]);

    }
    else
    {
        SelectedAssetPath = AssetPath;
        ActualSelectedAssetID = 0;
        SelectedAssetsReferencedBlocks.Empty();

        for (auto* Block : Story->GetBlocks())
        {
            for (const TPair<FString, FAssetRefs> AssetRefs : Block->GetAssetRefs())
            {
                for (const FSoftObjectPath ThisAssetPath : AssetRefs.Value.Refs)
                {
                    if (AssetPath == ThisAssetPath)
                    {
                        if (!SelectedAssetsReferencedBlocks.Contains(Block))
                            SelectedAssetsReferencedBlocks.Add(Block);
                    }
                }
            }
        }
        FocusOnBlock(Story, SelectedAssetsReferencedBlocks[ActualSelectedAssetID]);
    }
}

SNOutliner::SNOutliner()
{
 
}

SNOutliner::SNOutliner(bool ShowBlocks)
{
    bShowBlocks = ShowBlocks;
}

TSharedRef<ITableRow> SNOutliner::HandleGenerateOutlinerElement(TSharedPtr<FOutlinerItem> InItem, const TSharedRef<STableViewBase>& OwnerTable)
{
    TSharedPtr<SImage> Image = SNew(SImage);
    FName StyleName;
    FSlateColor IconColor = FSlateColor(FColor(246, 239, 159, 255));
    bool bIsAsset = false;

    if (InItem->ElementType == EOutlinerElementType::Asset)
    {
        bIsAsset = true;
       
        StyleName = GetSlateIconNameForAsset(InItem);

        auto* brush = FNarraStyle::Get()->GetBrush(StyleName);
   
        if (bShowBlocks)
        {
            auto* NodeClass = FNStoryEditor::GetMatchingNodeClass(InItem->Parent->Block->GetClass());
            auto * Node = Cast<UNStoryGraphNode>(NodeClass->GetDefaultObject());
            IconColor = Node->GetNodeTitleColor();
        }
    }

    if (InItem->ElementType == EOutlinerElementType::Story)
    {
        bIsAsset = true;
        StyleName = "NodeIcon.Story";
        IconColor = FSlateColor(FColor(246, 239, 159, 255));
    }

    if (InItem->Block != nullptr)
    {
       FString StylePath = InItem->Block->GetClass()->GetName();
        if (StylePath.Contains("Custom"))
        {
            StylePath = "NodeIcon.Custom";
        }
        else {
            StylePath.RemoveFromStart("NStoryBlock_");
            StylePath = "NodeIcon." + StylePath;
        }
        StyleName = FName(*StylePath);

        auto* brush = FNarraStyle::Get()->GetBrush(StyleName);

        if (bShowBlocks)
        {
            auto* NodeClass = FNStoryEditor::GetMatchingNodeClass(InItem->Block->GetClass());
            auto * Node = Cast<UNStoryGraphNode>(NodeClass->GetDefaultObject());
            IconColor = Node->GetNodeTitleColor();
        }
        
    }

    if (InItem->HeaderText.Len() > 0)
    {
        if (InItem->ElementType == EOutlinerElementType::Story)
        {
            return SNew(STableRow<TSharedPtr<FOutlinerItem> >, OwnerTable)
                [
                    SNew(SHorizontalBox) // Story Image
                    + SHorizontalBox::Slot()
                .AutoWidth()
                .Padding(0, 2, 0, 2)
                .HAlign(HAlign_Right)
                [
                    SNew(SImage)
                    .Image(FNarraStyle::Get()->GetBrush("NodeIcon.Story"))
                    .ColorAndOpacity(FSlateColor(IconColor))
                ]
            + SHorizontalBox::Slot()
                .AutoWidth()
                .Padding(5, 0, 0, 0)
                .VAlign(VAlign_Center)
                [
               SNew(STextBlock)
               .Text(FText::FromString(InItem->HeaderText))
               .ColorAndOpacity(FColorList::White)
             //  .Font(FNarraStyle::Get()->GetFontStyle("LR10"))
                ]
            ];  
        }
        else if (InItem->ElementType == EOutlinerElementType::Block)
        {
            return SNew(STableRow<TSharedPtr<FOutlinerItem> >, OwnerTable)
             [
                 SNew(SHorizontalBox)
            + SHorizontalBox::Slot()
                .AutoWidth()
                .Padding(7, 0, 0, 0)
                .VAlign(VAlign_Center)
                [
               SNew(STextBlock)
               .Text(FText::FromString(InItem->HeaderText))
               .ColorAndOpacity(FColorList::White)
                ]
            ];
        }
    }
    // Block with children > 0
    if (InItem->Children.Num() > 0)
    {
        return SNew(STableRow<TSharedPtr<FOutlinerItem> >, OwnerTable)
         [

           SNew(SHorizontalBox)
             + SHorizontalBox::Slot()    // Block with children > 0
            .AutoWidth()
            .Padding(0, 4, 0, 2)
            .HAlign(HAlign_Right)
            [
                SNew(SImage)
                .Image(FNarraStyle::Get()->GetBrush(StyleName))
                .ColorAndOpacity(IconColor)
            ]
           + SHorizontalBox::Slot()
           .AutoWidth()
               .Padding(5, 0, 0, 0)
               .VAlign(VAlign_Center)
           [
             SNew(STextBlock)
             .Text(FText::FromString(InItem->ItemText))
             .ColorAndOpacity(FColorList::White)
            // .Font(FNarraStyle::Get()->GetFontStyle("LR10"))
          ]
        + SHorizontalBox::Slot()
          .Padding(4.0f, 0, 0, 0)
            .VAlign(VAlign_Center)
          [
           SNew(STextBlock)
           .Text(FText::FromString(InItem->ValueText))
           .ColorAndOpacity(FColorList::Grey)
           //.Font(FNarraStyle::Get()->GetFontStyle("LR10"))
          ]  
       ];
    }

    //Childless fields
    FString TooltipText = FString::Printf(TEXT("%s: %s"), *InItem->ItemText, *InItem->ValueText);

    /// Childless blocks and assets
    return SNew(STableRow<TSharedPtr<FOutlinerItem> >, OwnerTable)
             [
               SNew(SHorizontalBox)
              + SHorizontalBox::Slot() 
               .AutoWidth()
                .Padding(bIsAsset ? 11 : 0, 2 , 0, bIsAsset ? 3 : 0)
                .HAlign(HAlign_Right)
                [
                  SNew(SImage)
                  .Image(FNarraStyle::Get()->GetBrush(StyleName))
                  .ColorAndOpacity(IconColor)
               ]
               + SHorizontalBox::Slot()
               .Padding(5.0f, 0, 0, 0)
               .AutoWidth()
                   .VAlign(VAlign_Center)
               [
                   SNew(STextBlock)
                   .Text(FText::FromString(InItem->ItemText))
                   .ColorAndOpacity(FColorList::White)
                   //.Font(FNarraStyle::Get()->GetFontStyle("LR10"))
              ]
              + SHorizontalBox::Slot()
               .Padding(4.0f, 0, 0, 0)
                  .VAlign(VAlign_Center)
              [
               SNew(STextBlock)
               .Text(FText::FromString(InItem->ValueText))
               .ColorAndOpacity(FColorList::Grey)
               //.Font(FNarraStyle::Get()->GetFontStyle("LR10"))
             ]
          ];
}

void SNOutliner::OnLogStatusGetChildren(TSharedPtr<FOutlinerItem> InItem, TArray< TSharedPtr<FOutlinerItem> >& OutItems)
{
    OutItems = InItem->Children;
}

void SNOutliner::OnExpansionChanged(TSharedPtr<FOutlinerItem> Item, bool bIsExpanded)
{
    if (Item->ElementType== EOutlinerElementType::Story)
    {
        if (bIsExpanded)
        {
            ExpandedStories.AddUnique(Item->Story);
        }
        else
        {
            ExpandedStories.RemoveSwap(Item->Story);
        }
    }
    else if (Item->ElementType == EOutlinerElementType::Block)
    {
        if (bIsExpanded)
        {
            ExpandedBlocks.AddUnique(Item->Block);
        }
        else
        {
            ExpandedBlocks.RemoveSwap(Item->Block);
        }
    }
}

void SNOutliner::OnOutlinerObjectSelectionChanged(const TArray<FName>& SelectedItems)
{
    if (SelectedItems.Num() == 0)
    {
    }
}

void SNOutliner::Outliner_OnMouseClick(TSharedPtr<FOutlinerItem> InItem)
{
    if (InItem->ElementType == EOutlinerElementType::Story)
    {
        if (InItem->Story)
            FocusOnBlock(InItem->Story, nullptr);

    }else if(InItem->ElementType == EOutlinerElementType::Block)
    {
        if (InItem->Story && InItem->Block)
        FocusOnBlock(InItem->Story,InItem->Block);
    }
    else if (InItem->ElementType == EOutlinerElementType::Asset)
    {
        if (InItem->Story && InItem->AssetPath.IsValid())
            FocusNextAssetOfSelected(InItem->Story, InItem->AssetPath);
    }
}

void SNOutliner::Outliner_OnMouseDoubleClick(TSharedPtr<FOutlinerItem> InItem)
{
    if (InItem->ElementType == EOutlinerElementType::Story)
    {
        //Possibly place for rename functionality
    }
    else if (InItem->ElementType == EOutlinerElementType::Block)
    {

    }
    else if (InItem->ElementType == EOutlinerElementType::Asset)
    {
        if (InItem->Story && InItem->AssetPath.IsValid())
            HighlightAllNodesWithAsset(InItem->Story, InItem->AssetPath);
    }
}
