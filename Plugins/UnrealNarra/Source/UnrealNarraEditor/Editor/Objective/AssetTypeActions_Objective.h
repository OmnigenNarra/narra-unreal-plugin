#pragma once

#include "AssetTypeActions_Base.h"
#include "Runtime/Objective/NarraObjective.h"

class FAssetTypeActions_NObjective : public FAssetTypeActions_Base
{
public:
	FAssetTypeActions_NObjective(EAssetTypeCategories::Type InAssetCategory) : AssetCategory(InAssetCategory) {}

	// IAssetTypeActions interface
	/** Returns the name of this type */
	FText GetName() const override { return FText::FromString(TEXT("Objective")); }

	/** Returns the color associated with this type */
	FColor GetTypeColor() const override;

	/** Checks to see if the specified object is handled by this type. */
	UClass* GetSupportedClass() const override { return UNObjective::StaticClass(); }

	// if the menu has actions from another asset, like create dialogue from this text file or idk
	/** Returns true if this class can supply actions for InObjects. */
	bool HasActions(const TArray<UObject*>& InObjects) const override { return false; }

	/** Generates a menubuilder for the specified objects. */
	void GetActions(const TArray<UObject*>& InObjects, FMenuBuilder& MenuBuilder) override;

	/** Opens the asset editor for the specified objects. If EditWithinLevelEditor is valid, the world-centric editor will be used. */
	void OpenAssetEditor(const TArray<UObject*>& InObjects, TSharedPtr<class IToolkitHost> EditWithinLevelEditor = TSharedPtr<IToolkitHost>()) override;

	/** Returns the categories that this asset type. The return value is one or more flags from EAssetTypeCategories.  */
	uint32 GetCategories() override { return AssetCategory; }
	// End of IAssetTypeActions interface

private:
	/** Indicates the category used for NObjectives */
	EAssetTypeCategories::Type AssetCategory;
};
