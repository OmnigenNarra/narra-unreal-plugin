// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"


#include "IUserListEntry.h"
#include "Runtime/Common/RuntimeUtils.h" 
/**
 * 
 */
class UNStory;
class UNStoryBlock;
class UNREALNARRAEDITOR_API OutlinerElement : public IUserListEntry, public SCompoundWidget
{
public:
    OutlinerElement();
	OutlinerElement(UNStory* Story, UNStoryBlock* Block, FSoftObjectPath AssetPath);
    OutlinerElement(UNStory* Story,UNStoryBlock* Block);
	~OutlinerElement();
    TSharedRef<SHorizontalBox> CreateWidgetForElement();

    FString CreateBlockName();
    FString CreateAssetName();

    bool bIsAssetType;
    //TList<OutlinerElement> ChildElements;

    UNStory* Story;
    UNStoryBlock* Block;
    FSoftObjectPath AssetPath;

    TArray<OutlinerElement> Children;
};
