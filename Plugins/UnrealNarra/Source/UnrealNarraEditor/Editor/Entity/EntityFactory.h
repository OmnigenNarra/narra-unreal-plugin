#pragma once
#include "CoreMinimal.h"
#include "Factories/Factory.h"
#include "EntityFactory.generated.h"

/**
 *
 */
UCLASS()
class UNREALNARRAEDITOR_API UNEntityFactory : public UFactory
{
	GENERATED_BODY()

public:
	UNEntityFactory(const FObjectInitializer& ObjectInitializer);

	// UFactory interface
	virtual UObject* FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn) override;
};
