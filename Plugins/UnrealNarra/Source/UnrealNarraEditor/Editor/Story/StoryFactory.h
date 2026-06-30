// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Factories/Factory.h"
#include "StoryFactory.generated.h"

/**
 * 
 */
UCLASS()
class UNREALNARRAEDITOR_API UNStoryFactory : public UFactory
{
	GENERATED_BODY()
	
public:
	UNStoryFactory(const FObjectInitializer& ObjectInitializer);

	// UFactory interface
	virtual UObject* FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn) override;
};
