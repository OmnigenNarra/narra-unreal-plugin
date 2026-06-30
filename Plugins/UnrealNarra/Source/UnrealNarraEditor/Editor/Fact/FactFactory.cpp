#include "FactFactory.h"
#include "NarraEditorPCH.h"
#include "Runtime/Fact/NarraFact.h"

UNFactFactory::UNFactFactory(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bCreateNew = true;
	bEditAfterNew = true;
	SupportedClass = UNFact::StaticClass();
}

UObject* UNFactFactory::FactoryCreateNew(UClass * Class, UObject * InParent, FName Name, EObjectFlags Flags, UObject * Context, FFeedbackContext * Warn)
{
	UNFact* Fact = NewObject<UNFact>(InParent, Class, Name, Flags | RF_Transactional);
	return Fact;
}