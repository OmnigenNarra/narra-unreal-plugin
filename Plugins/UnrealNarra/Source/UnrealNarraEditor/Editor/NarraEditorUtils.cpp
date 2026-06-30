#include "NarraEditorUtils.h"
#include "NarraEditorPCH.h"
#include "AssetRegistryModule.h"
#include "Factories/Factory.h"
#include "AssetToolsModule.h"
#include "Editor/Story/Nodes/Story/StoryGraphNode_Story.h"

int32 GetPinIndex(const class UEdGraphPin* TargetPin)
{
    int32 Result = 0;

    for (auto* Pin : TargetPin->GetOwningNode()->GetAllPins())
    {
        if (Pin == TargetPin)
            return Result;

        ++Result;
    }

    checkNoEntry();
    return -1;
}

int32 GetPinIndexInDirection(const UEdGraphPin* TargetPin, enum EEdGraphPinDirection Dir)
{
	int32 Result = 0;

	for (auto* Pin : TargetPin->GetOwningNode()->GetAllPins())
	{
		if (Pin->Direction != Dir)
			continue;

		if (Pin == TargetPin)
			return Result;

		++Result;
	}

	checkNoEntry();
	return -1;
}

UEdGraphPin* GetPinFromDirIndex(UEdGraphNode* Node, int32 DirIdx, EEdGraphPinDirection Dir)
{
	int32 DirMatchedPins = 0;

	for (auto* Pin : Node->GetAllPins())
	{
		if (Pin->Direction != Dir)
			continue;

		if (DirIdx == DirMatchedPins)
			return Pin;

		++DirMatchedPins;
	}

    // Might whiff on reading pins from story blocks.
    check(Cast<UNStoryGraphNode_Story>(Node));
	return nullptr;
}

UObject* CreateNewAsset(UClass* AssetClass, const FString& Name, const FString& Path)
{
    FAssetToolsModule& AssetToolsModule = FModuleManager::Get().LoadModuleChecked<FAssetToolsModule>("AssetTools");

    // Attempt to create a new asset
    for (TObjectIterator<UClass> It; It; ++It)
    {
        UClass* CurrentClass = *It;
        if (CurrentClass->IsChildOf(UFactory::StaticClass()) && !(CurrentClass->HasAnyClassFlags(CLASS_Abstract)))
        {
            UFactory* Factory = Cast<UFactory>(CurrentClass->GetDefaultObject());
            if (Factory->CanCreateNew() && Factory->ImportPriority >= 0 && Factory->SupportedClass == AssetClass)
            {
                if (!Path.IsEmpty())
                    return AssetToolsModule.Get().CreateAssetWithDialog(Name, Path, AssetClass, Factory);
                else
                    return AssetToolsModule.Get().CreateAssetWithDialog(AssetClass, Factory);
            }
        }
    }
    return nullptr;
}
