#pragma once

#include "CoreMinimal.h"

#include "INarraModule.h"

UNREALNARRA_API DECLARE_LOG_CATEGORY_EXTERN(LogNarra, Log, All);

class FNarraModule : public INarraModule
{
public:
	FNarraModule() = default;
	~FNarraModule() = default;

	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};


