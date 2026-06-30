#pragma once
#include "LevelEditor.h"
#include "Modules/ModuleManager.h"

class SMenuThumbnail : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SMenuThumbnail)
		: _Width(32)
		, _Height(32)
	{}
	
	SLATE_ARGUMENT(uint32, Width)
	SLATE_ARGUMENT(uint32, Height)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs, const FAssetData& InAsset)
	{
		Asset = InAsset;

		FLevelEditorModule& LevelEditorModule = FModuleManager::LoadModuleChecked<FLevelEditorModule>("LevelEditor");
		TSharedPtr<FAssetThumbnailPool> ThumbnailPool = LevelEditorModule.GetFirstLevelEditor()->GetThumbnailPool();

		Thumbnail = MakeShareable(new FAssetThumbnail(Asset, InArgs._Width, InArgs._Height, ThumbnailPool));

		ChildSlot
		[
			Thumbnail->MakeThumbnailWidget()
		];
	}

private:
	FAssetData Asset;
	TSharedPtr< FAssetThumbnail > Thumbnail;
};