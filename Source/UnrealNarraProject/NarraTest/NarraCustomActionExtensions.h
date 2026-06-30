#pragma once

#include "UnrealNarra/Runtime/Story/Blocks/Action/NarraActions.h"

#include "NarraCustomActionExtensions.generated.h"

UCLASS()
class UNAction_Teleport : public UNActionBase
{
	GENERATED_BODY()
public:
	virtual void Implementation(const TArray<UObject*>& Assets) const override;
};

UCLASS()
class UNAction_TeleportWithCondition : public UNAction_Teleport
{
	GENERATED_BODY()
public:
	UNAction_TeleportWithCondition();
};
