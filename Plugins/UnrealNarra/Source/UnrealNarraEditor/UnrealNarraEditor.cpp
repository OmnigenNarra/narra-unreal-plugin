// Copyright 1998-2018 Epic Games, Inc. All Rights Reserved.

#include "UnrealNarraEditor.h"

#include "LevelEditor.h"
#include "AssetToolsModule.h"
#include "Editor/Common/NarraStyle.h"
#include "Editor/Story/AssetTypeActions_Story.h"
#include "Editor/Fact/AssetTypeActions_Fact.h"
#include "Editor/Objective/AssetTypeActions_Objective.h"
#include "Editor/Entity/AssetTypeActions_Entity.h"
#include "Editor/Story/StoryFactory.h"
#include "Editor/Entity/EntityFactory.h"
#include "Editor/Objective/ObjectiveFactory.h"
#include "Editor/Fact/FactFactory.h"
#include "UnrealEd/Public/PackageTools.h"
#include "UnrealEd/Public/FileHelpers.h"
#include "Editor/Story/StoryEditorCommands.h"
#include "Framework/Multibox/MultiBoxBuilder.h"
#include "PropertyEditorModule.h"
#include "Editor/Settings/NarraSettingsDetails.h"

#include "Widgets/Docking/SDockTab.h"
#include "Editor/Online/SLoginTab.h"
#include "Misc/ConfigCacheIni.h"
#include "Runtime/Narra.h"

//narra settings headers
#include "GameFramework/InputSettings.h"
#include "Editor/Settings/NarraSettings.h"
#include "ISettingsModule.h"
#include "ISettingsSection.h"
#include "ISettingsContainer.h"

static const FName NarraLoginTabName("Login");

#define LOCTEXT_NAMESPACE "FToNamePlugEditorModule"

void RegisterAssetTypeAction(IAssetTools& AssetTools, TSharedRef<IAssetTypeActions> Action)
{
    AssetTools.RegisterAssetTypeActions(Action);
}

void FUnrealNarraEditorModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module

    // Register asset types
    IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools").Get();

    auto category = AssetTools.RegisterAdvancedAssetCategory(FName(TEXT("Narra")), FText::FromString(TEXT("Narra")));
	RegisterAssetTypeAction(AssetTools, MakeShareable(new FAssetTypeActions_NStory(category)));
// 	RegisterAssetTypeAction(AssetTools, MakeShareable(new FAssetTypeActions_NFact(category)));
// 	RegisterAssetTypeAction(AssetTools, MakeShareable(new FAssetTypeActions_NObjective(category)));
	RegisterAssetTypeAction(AssetTools, MakeShareable(new FAssetTypeActions_NEntity(category)));

    FNarraStyle::Initialize();

	FNStoryEditorCommands::Register();

	NarraCommands = MakeShareable(new FUICommandList);
	//NarraCommands->MapAction(FNStoryEditorCommands::Get().NarraLogIn, FExecuteAction::CreateRaw(this, &FUnrealNarraEditorModule::NarraButtonClicked), FCanExecuteAction());
	NarraCommands->MapAction(FNStoryEditorCommands::Get().NarraSettings, FExecuteAction::CreateRaw(this, &FUnrealNarraEditorModule::NarraSettingsClicked), FCanExecuteAction());
	NarraCommands->MapAction(FNStoryEditorCommands::Get().NarraInputSettings, FExecuteAction::CreateRaw(this, &FUnrealNarraEditorModule::NarraInputSettingsClicked), FCanExecuteAction());
	NarraCommands->MapAction(FNStoryEditorCommands::Get().NarraDocumentation, FExecuteAction::CreateRaw(this, &FUnrealNarraEditorModule::NarraDocumentationClicked), FCanExecuteAction());

	FLevelEditorModule& LevelEditorModule = FModuleManager::LoadModuleChecked<FLevelEditorModule>("LevelEditor");

	{
		TSharedRef<FExtender> ToolbarExtender = MakeShareable(new FExtender);
		ToolbarExtender->AddToolBarExtension("Settings", EExtensionHook::After,	NarraCommands, FToolBarExtensionDelegate::CreateRaw(this, &FUnrealNarraEditorModule::AddToolbarExtension));

		LevelEditorModule.GetToolBarExtensibilityManager()->AddExtender(ToolbarExtender);
	}

	FGlobalTabmanager::Get()->RegisterNomadTabSpawner(NarraLoginTabName, FOnSpawnTab::CreateRaw(this, &FUnrealNarraEditorModule::OnSpawnNarraTab))
		.SetDisplayName(LOCTEXT("NarraTabTitle", "Narra Login"))
		.SetMenuType(ETabSpawnerMenuType::Hidden);

	FPropertyEditorModule& PropertyModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");
	PropertyModule.RegisterCustomClassLayout("NarraSettings", FOnGetDetailCustomizationInstance::CreateStatic(&FNarraSettingsDetails::MakeInstance));

	RegisterSettings();
	HandleNarraSettingsSaved();
	BindDefaultActionInput();
	//UInputSettings* InputSettings = GetMutableDefault<UInputSettings>();
	//InputSettings->ReloadConfig();

	FEditorDelegates::EndPIE.AddRaw(this, &FUnrealNarraEditorModule::OnEndPIE);
    FEditorDelegates::PausePIE.AddRaw(this, &FUnrealNarraEditorModule::OnPausePIE);
    FEditorDelegates::ResumePIE.AddRaw(this, &FUnrealNarraEditorModule::OnResumePIE);
}

void FUnrealNarraEditorModule::ShutdownModule()
{
    FNarraStyle::Shutdown();
	FNStoryEditorCommands::Unregister();
	FGlobalTabmanager::Get()->UnregisterNomadTabSpawner(NarraLoginTabName);
	UnregisterSettings();

	FEditorDelegates::EndPIE.RemoveAll(this);
	FEditorDelegates::PausePIE.RemoveAll(this);
	FEditorDelegates::ResumePIE.RemoveAll(this);
}

/* Narra Toolbar ***************************************************************************************************************/
void FUnrealNarraEditorModule::AddToolbarExtension(FToolBarBuilder& Builder)
{
	Builder.AddToolBarButton(FNStoryEditorCommands::Get().NarraLogIn);
	Builder.AddComboButton(
		FUIAction(),
		FOnGetContent::CreateRaw(this, &FUnrealNarraEditorModule::GenerateNarraMenuContent),
		LOCTEXT("NarraCombobox", "Narra Options"),
		LOCTEXT("NarraComboboxToolTip", "Narra options menu"),
		FSlateIcon(FEditorStyle::GetStyleSetName(), "LevelEditor.Build"),
		true);
}

//static function
TSharedRef<SWidget> FUnrealNarraEditorModule::GenerateNarraMenuContent()
{
	const bool bShouldCloseWindowAfterMenuSelection = true;
	FMenuBuilder MenuBuilder(bShouldCloseWindowAfterMenuSelection, NarraCommands.ToSharedRef());

	MenuBuilder.BeginSection("MenuSettings", LOCTEXT("MenuSettings", "NarraSettings"));
	{
		MenuBuilder.AddMenuEntry(FNStoryEditorCommands::Get().NarraSettings);
		MenuBuilder.AddMenuEntry(FNStoryEditorCommands::Get().NarraInputSettings);
	}
	MenuBuilder.EndSection();
	MenuBuilder.BeginSection("MenuDocumentation", LOCTEXT("MenuDocumentation", "Documentation"));
	{
		MenuBuilder.AddMenuEntry(FNStoryEditorCommands::Get().NarraDocumentation);
	}
	MenuBuilder.EndSection();

	return MenuBuilder.MakeWidget();
}

void FUnrealNarraEditorModule::NarraButtonClicked()
{
	FGlobalTabmanager::Get()->InvokeTab(NarraLoginTabName);
}

void FUnrealNarraEditorModule::NarraSettingsClicked()
{
	FModuleManager::LoadModuleChecked<ISettingsModule>("Settings").ShowViewer("Project", "Plugins", "General");
}

void FUnrealNarraEditorModule::NarraInputSettingsClicked()
{
	FModuleManager::LoadModuleChecked<ISettingsModule>("Settings").ShowViewer("Project", "Engine", "Input");
}

void FUnrealNarraEditorModule::NarraDocumentationClicked()
{
	FString TheURL = "https://sites.google.com/walkabout.games/narra-onboarding/starting-your-first-stories";
	FPlatformProcess::LaunchURL(*TheURL, nullptr, nullptr);
}

TSharedRef<SDockTab> FUnrealNarraEditorModule::OnSpawnNarraTab(const FSpawnTabArgs& SpawnTabArgs)
{
	TSharedRef<SDockTab> SpawnedTab = SNew(SDockTab)
        .TabRole(ETabRole::NomadTab);
	
        SpawnedTab->SetContent(SNew(SLoginTab));
	
        return SpawnedTab;
}

/* Narra Settings *************************************************************************************************************/
bool FUnrealNarraEditorModule::HandleNarraSettingsSaved()
{
	UNarraSettings* Settings = GetMutableDefault<UNarraSettings>();
	Settings->SaveConfig();

	return true;
}

void FUnrealNarraEditorModule::RegisterSettings()
{
	if (ISettingsModule* SettingsModule = FModuleManager::GetModulePtr<ISettingsModule>("Settings"))
	{
		//Separate tab 
		/*ISettingsContainerPtr SettingsContainer = SettingsModule->GetContainer("Project");
		SettingsContainer->DescribeCategory("Narra",
			LOCTEXT("NarraCategoryName", "Narra"),
			LOCTEXT("NarraCategoryDescription", "Configuration of Narra"));*/

		ISettingsSectionPtr SettingsSection = SettingsModule->RegisterSettings("Project", "Plugins", "General",
			LOCTEXT("GeneralSettingsName", "Narra"),
			LOCTEXT("GeneralSettingsDescription", "General Settings for Narra Plugin"),
			GetMutableDefault<UNarraSettings>()
		);

		if (SettingsSection.IsValid())
		{
			SettingsSection->OnModified().BindRaw(this, &FUnrealNarraEditorModule::HandleNarraSettingsSaved);
		}
	}
}

void FUnrealNarraEditorModule::UnregisterSettings()
{
	if (ISettingsModule* SettingsModule = FModuleManager::GetModulePtr<ISettingsModule>("Settings"))
	{
		SettingsModule->UnregisterSettings("Project", "Plugins", "General");
	}
}

void FUnrealNarraEditorModule::BindDefaultActionInput()
{
	TArray<UClass*> Interactions;
	FInputActionKeyMapping NewActionMapping;
	GetDerivedClasses(UNActionBase::StaticClass(), Interactions);

	UInputSettings* Settings = GetMutableDefault<UInputSettings>();
	if (!Settings)
		return;

	for (auto& i : Interactions)
	{
		NewActionMapping = FInputActionKeyMapping(i->GetFName(), EKeys::Invalid, false, false, false, false);

		// Add input mapping.
		FName ActionName = i->GetFName();

		TArray<FInputActionKeyMapping> ActionMappings;
		Settings->GetActionMappingByName(ActionName, ActionMappings);
		if (ActionMappings.Num() == 0)
		{
			Settings->AddActionMapping(NewActionMapping);
			Settings->SaveKeyMappings();
		}
	}
}

void FUnrealNarraEditorModule::OnEndPIE(const bool bIsSimulating)
{
    UNStory::bHoldExec = false;

	UInputSettings* Settings = GetMutableDefault<UInputSettings>();
	if (!Settings)
		return;

	Settings->ReloadConfig();
}

void FUnrealNarraEditorModule::OnPausePIE(const bool bIsSimulating)
{
    UNStory::bHoldExec = true;
}

void FUnrealNarraEditorModule::OnResumePIE(const bool bIsSimulating)
{
    UNStory::bHoldExec = false;
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FUnrealNarraEditorModule, UnrealNarraEditor)
