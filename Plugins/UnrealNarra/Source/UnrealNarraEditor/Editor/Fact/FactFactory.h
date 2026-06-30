#pragma once
#include "CoreMinimal.h"
#include "Factories/Factory.h"
#include "FactFactory.generated.h"

/**
 *
 */
UCLASS()
class UNREALNARRAEDITOR_API UNFactFactory : public UFactory
{
	GENERATED_BODY()

public:
	UNFactFactory(const FObjectInitializer& ObjectInitializer);

	// UFactory interface
	virtual UObject* FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn) override;
};
