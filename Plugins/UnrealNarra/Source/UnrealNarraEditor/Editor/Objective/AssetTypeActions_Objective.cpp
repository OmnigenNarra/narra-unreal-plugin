#include "AssetTypeActions_Objective.h"
#include "NarraEditorPCH.h"
#include "Editor/Common/NarraStyle.h"

FColor FAssetTypeActions_NObjective::GetTypeColor() const
{
	return FNarraStyle::Get()->C_AssetObjective;
}

void FAssetTypeActions_NObjective::GetActions(const TArray<UObject*>& InObjects, FMenuBuilder& MenuBuilder)
{
	// Implement the menu actions here
}

void FAssetTypeActions_NObjective::OpenAssetEditor(const TArray<UObject*>& InObjects,
	TSharedPtr<IToolkitHost> EditWithinLevelEditor)
{
	FSimpleAssetEditor::CreateEditor(EToolkitMode::Standalone, EditWithinLevelEditor, InObjects);
}
