#include "SOutlinerCore.h"
#include "NarraEditorPCH.h"
#include "SOutliner.h"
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
#include "UnrealNarra/Runtime/Narra.h" 

#include "SOutliner.h"
#include "SOutlinerHierarchy.h"

#include "Runtime/UMG/Public/Components/WidgetSwitcher.h"



///###########################################


SNOutlinerCore::SNOutlinerCore()
{

}

void SNOutlinerCore::Construct(const FArguments& Args)
{

    SAssignNew(MainWidgetSwitcher, SWidgetSwitcher);
   
    FString TabName;
        if (MainWidgetSwitcher->GetActiveWidgetIndex() == 1)
            TabName = "Outliner: Main";
        else
            TabName = "Outliner: Objective hierarchy view";
        
    SAssignNew(TabNameText, STextBlock)
        .Text(FText::FromString(TabName))
        .ColorAndOpacity(FColorList::White)
        .Font(FNarraStyle::Get()->GetFontStyle("LR12"));
    
    TSharedPtr<SVerticalBox> MainBox = SNew(SVerticalBox);
    
    MainBox->AddSlot()
        .AutoHeight()
        [
            TabNameText.ToSharedRef()

        ];

    MainBox->AddSlot()
    .AutoHeight()
    [
        SNew(SButton)
        .OnClicked_Lambda([this]()
        {
            FString OutlinerTabName;

            MainWidgetSwitcher->SetActiveWidgetIndex(MainWidgetSwitcher->GetActiveWidgetIndex() == 1 ? 0 : 1);
            
            if (MainWidgetSwitcher->GetActiveWidgetIndex() == 0)
                OutlinerTabName = "Outliner: Main";
            else 
                OutlinerTabName = "Outliner: Objective hierarchy view";
                TabNameText->SetText(FText::FromString(OutlinerTabName));
            
                return FReply::Handled();
        })
        [
            SNew(STextBlock)
            .Text(FText::FromString("Toggle view"))
            .ColorAndOpacity(FColorList::White)
            .Font(FNarraStyle::Get()->GetFontStyle("LR12"))
        ]
    ];
   
    FString OutlinerTabName = "Outliner: Objective hierarchy view";
    if (MainWidgetSwitcher->GetActiveWidgetIndex() == 1)
        OutlinerTabName = "Outliner: Main";


    MainBox->AddSlot()
    [
        MainWidgetSwitcher.ToSharedRef()
    ];

    MainWidgetSwitcher->AddSlot(0)
        [
            SNew(SNOutliner)
        ];
    
    MainWidgetSwitcher->AddSlot(1)
        [
           SNew(SOutlinerHierarchy)
        ];

    MainWidgetSwitcher->SetActiveWidgetIndex(1);
    
    ChildSlot
    [
        MainBox.ToSharedRef()
    ];  
}

