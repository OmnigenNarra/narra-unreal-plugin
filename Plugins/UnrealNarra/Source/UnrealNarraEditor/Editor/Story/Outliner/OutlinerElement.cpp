// Fill out your copyright notice in the Description page of Project Settings.

#include "Editor/Story/Outliner/OutlinerElement.h"
#include "Runtime/SlateCore/Public/Widgets/SBoxPanel.h"
#include "Runtime/Story/NarraStory.h"
#include "Runtime/UMG/Public/Components/TextBlock.h"

#include "Runtime/Fact/NarraFact.h"
#include "Runtime/Objective/NarraObjective.h"
#include "Runtime/Entity/NarraEntity.h"
#include "Runtime/Story/Blocks/Action/StoryBlock_Action.h"

OutlinerElement::OutlinerElement()
{
    this->Story = nullptr;
    this->Block = nullptr;
    this->AssetPath.Reset();
    bIsAssetType = false;
}

OutlinerElement::OutlinerElement(UNStory* Story, UNStoryBlock* Block, FSoftObjectPath AssetPath)
{
    this->Story = Story;
    this->Block = Block;
    this->AssetPath = AssetPath;
    bIsAssetType = true;
}

OutlinerElement::OutlinerElement(UNStory* Story, UNStoryBlock* Block)
{
    this->Story = Story;
    this->Block = Block;
    this->AssetPath.Reset();
    bIsAssetType = false;
}

OutlinerElement::~OutlinerElement()
{
}

TSharedRef<SHorizontalBox> OutlinerElement::CreateWidgetForElement()
{
    TSharedPtr<SHorizontalBox> MainElementBox = SNew(SHorizontalBox);
    if ((!Story) || (!Block))// || (bIsAssetType && AssetData))
    return MainElementBox.ToSharedRef();

    TSharedPtr <STextBlock> ElementTextBlock;
    if (bIsAssetType)
    {
        if(!AssetPath.IsValid())
        return MainElementBox.ToSharedRef();

        ElementTextBlock = SNew(STextBlock)
            .Text((FText::FromString(CreateAssetName())));
    } 
    else // BLOCK
    {
        CreateBlockName();

        ElementTextBlock = SNew(STextBlock)
            .Text((FText::FromString(CreateBlockName())));
    
    }
    MainElementBox->AddSlot()
        [
            ElementTextBlock.ToSharedRef()
        ];

    return MainElementBox.ToSharedRef();
}

FString OutlinerElement::CreateBlockName()
{
        FString BlockClassName = Block->GetCleanClassName() + " Node";
        FString BlockName = Block->GetEditorName() + " (" + BlockClassName;// +")";

        UNStoryBlock_Action* ActionBlock = Cast<UNStoryBlock_Action>(Block);
        if (ActionBlock)
        {
       /*     ENActionType ActionTypeEnum = Cast<UNStoryBlock_Action>(ActionBlock)->GetActionType();
            static UEnum* const Enum = FindObjectChecked<UEnum>(ANY_PACKAGE, TEXT("ENActionType"));
            FString ActionType = Enum->GetNameByValue(static_cast<uint8>(ActionTypeEnum)).ToString();
            ActionType.RemoveFromStart("ENActionType::");
            BlockName += ": " + ActionType;// +"";*/
        }
        BlockName += ")";
        return BlockName;
}

FString OutlinerElement::CreateAssetName()
{
    auto* Entity = GetObjectFromPath<UNEntity>(AssetPath);
    if (Entity)
    {
        return Entity->GetName();
    }
    else
    {
        UNFact* Fact = GetObjectFromPath<UNFact>(AssetPath);
        if (Fact)
        {
           return Fact->GetName();
        }
        else
        {
            UNObjective* Objective = GetObjectFromPath<UNObjective>(AssetPath);
            if (Objective)
            {
              return Objective->GetName();
            }
        }
    }
    return "";
}
