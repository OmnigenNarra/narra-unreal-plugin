#pragma once

#include "CoreMinimal.h"
#include "UObject/ObjectMacros.h"
#include "UObject/Object.h"
#include "InputCoreTypes.h"
#include "UObject/SoftObjectPath.h"
#include "GameFramework/PlayerInput.h"

#include "NarraSettings.generated.h"

UCLASS(config = Game, defaultconfig)
class UNarraSettings : public UObject
{
	GENERATED_BODY()

public:
	UNarraSettings(const FObjectInitializer& ObjectInitializer);
	
	UPROPERTY(EditAnywhere, config, Category = DefaultValues)
	float DialogueLineDisplayTime = 5.0;

};