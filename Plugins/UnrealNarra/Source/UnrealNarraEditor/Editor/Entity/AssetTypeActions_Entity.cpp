#include "AssetTypeActions_Entity.h"
#include "NarraEditorPCH.h"
#include "Editor/Common/NarraStyle.h"

FColor FAssetTypeActions_NEntity::GetTypeColor() const
{
	return FNarraStyle::Get()->C_AssetEntity;
}

void FAssetTypeActions_NEntity::GetActions(const TArray<UObject*>& InObjects, FMenuBuilder& MenuBuilder)
{
	// Implement the menu actions here
}

void FAssetTypeActions_NEntity::OpenAssetEditor(const TArray<UObject*>& InObjects,
	TSharedPtr<IToolkitHost> EditWithinLevelEditor)
{
	FSimpleAssetEditor::CreateEditor(EToolkitMode::Standalone, EditWithinLevelEditor, InObjects);
}
