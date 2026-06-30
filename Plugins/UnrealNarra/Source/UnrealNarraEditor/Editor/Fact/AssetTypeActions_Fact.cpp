#include "AssetTypeActions_Fact.h"
#include "NarraEditorPCH.h"
#include "Editor/Common/NarraStyle.h"

FColor FAssetTypeActions_NFact::GetTypeColor() const
{
	return FNarraStyle::Get()->C_AssetFact;
}

void FAssetTypeActions_NFact::GetActions(const TArray<UObject*>& InObjects, FMenuBuilder& MenuBuilder)
{
	// Implement the menu actions here
}

void FAssetTypeActions_NFact::OpenAssetEditor(const TArray<UObject*>& InObjects,
	TSharedPtr<IToolkitHost> EditWithinLevelEditor)
{
}
