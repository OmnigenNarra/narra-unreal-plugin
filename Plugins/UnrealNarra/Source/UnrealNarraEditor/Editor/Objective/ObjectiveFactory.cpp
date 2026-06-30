#include "ObjectiveFactory.h"
#include "NarraEditorPCH.h"
#include "Runtime/Objective/NarraObjective.h"

UNObjectiveFactory::UNObjectiveFactory(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bCreateNew = true;
	bEditAfterNew = true;
	SupportedClass = UNObjective::StaticClass();
}

UObject* UNObjectiveFactory::FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn)
{
	UNObjective* Objective = NewObject<UNObjective>(InParent, Class, Name, Flags | RF_Transactional);
	return Objective;
}