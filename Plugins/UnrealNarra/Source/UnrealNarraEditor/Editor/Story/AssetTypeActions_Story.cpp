#include "AssetTypeActions_Story.h"
#include "NarraEditorPCH.h"
#include "StoryEditor.h"
#include "Editor/Common/NarraStyle.h"
#include "Subsystems/AssetEditorSubsystem.h"

FColor FAssetTypeActions_NStory::GetTypeColor() const
{
	return FNarraStyle::Get()->C_AssetStory;
}

void FAssetTypeActions_NStory::GetActions(const TArray<UObject*>& InObjects, FMenuBuilder& MenuBuilder)
{
	// Implement the menu actions here
}

void FAssetTypeActions_NStory::OpenAssetEditor(const TArray<UObject*>& InObjects,
	TSharedPtr<IToolkitHost> EditWithinLevelEditor)
{
	const EToolkitMode::Type mode = EditWithinLevelEditor.IsValid() ? EToolkitMode::WorldCentric : EToolkitMode::Standalone;

	for (UObject* object : InObjects)
	{
		// Only handle dialogues
		if (UNStory* story = Cast<UNStory>(object))
		{
			UE_LOG(LogNarra, Log, TEXT("Clicked a Story = `%s`"), TEXT("Story name"));

			// Default Editor
			FNStoryEditor::CreateEditor(EToolkitMode::Standalone, EditWithinLevelEditor, story);
		}
	}
}

void FAssetTypeActions_NStory::AssetsActivated(const TArray<UObject*>& InObjects, EAssetTypeActivationMethod::Type ActivationType)
{
	if (ActivationType == EAssetTypeActivationMethod::DoubleClicked || ActivationType == EAssetTypeActivationMethod::Opened)
	{
		if (InObjects.Num() == 1)
		{
            FNStoryEditor::OpenStory(Cast<UNStory>(InObjects[0]));
		}
		else if (InObjects.Num() > 1)
		{
			GEditor->GetEditorSubsystem<UAssetEditorSubsystem>()->OpenEditorForAssets(InObjects);
		}
	}
}
