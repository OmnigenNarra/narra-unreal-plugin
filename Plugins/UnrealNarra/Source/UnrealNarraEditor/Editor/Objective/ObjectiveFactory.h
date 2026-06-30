#pragma once
#include "CoreMinimal.h"
#include "Factories/Factory.h"
#include "ObjectiveFactory.generated.h"

/**
 *
 */
UCLASS()
class UNREALNARRAEDITOR_API UNObjectiveFactory : public UFactory
{
	GENERATED_BODY()

public:
	UNObjectiveFactory(const FObjectInitializer& ObjectInitializer);

	// UFactory interface
	virtual UObject* FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn) override;
};
