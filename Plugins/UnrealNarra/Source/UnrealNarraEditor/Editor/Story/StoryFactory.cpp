// Fill out your copyright notice in the Description page of Project Settings.
#include "StoryFactory.h"
#include "NarraEditorPCH.h"
#include "Runtime/Story/NarraStory.h"

UNStoryFactory::UNStoryFactory(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bCreateNew = true;
	bEditAfterNew = true;
	SupportedClass = UNStory::StaticClass();
}

UObject* UNStoryFactory::FactoryCreateNew(UClass * Class, UObject * InParent, FName Name, EObjectFlags Flags, UObject * Context, FFeedbackContext * Warn)
{
	UNStory* story = NewObject<UNStory>(InParent, Class, Name, Flags | RF_Transactional);
	return story;
}
