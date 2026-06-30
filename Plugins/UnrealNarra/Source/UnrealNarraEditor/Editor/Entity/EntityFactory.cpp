#include "EntityFactory.h"
#include "NarraEditorPCH.h"
#include "Runtime/Entity/NarraEntity.h"

UNEntityFactory::UNEntityFactory(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bCreateNew = true;
	bEditAfterNew = true;
	SupportedClass = UNEntity::StaticClass();
}

UObject* UNEntityFactory::FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn)
{
	UNEntity* Entity = NewObject<UNEntity>(InParent, Class, Name, Flags | RF_Transactional);
	return Entity;
}