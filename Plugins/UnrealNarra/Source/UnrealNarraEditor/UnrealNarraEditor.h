// Copyright 1998-2018 Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"
#include "Editor/UnrealEd/Public/Toolkits/ToolkitManager.h"

class FToolBarBuilder;

class FUnrealNarraEditorModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

    /**
     * Singleton-like access to this module's interface.  This is just for convenience!
     * Beware of calling this during the shutdown phase, though.  Your module might have been unloaded already.
     *
     * @return Returns singleton instance, loading the module on demand if needed
     */

    static inline FUnrealNarraEditorModule& Get()
    {
        return FModuleManager::LoadModuleChecked< FUnrealNarraEditorModule >("UnrealNarraEditor");
    }

    template<typename T>
    static TSharedPtr<T> GetEditor(UObject* Asset)
    {
        TSharedPtr<IToolkit> FoundAssetEditor = FToolkitManager::Get().FindEditorForAsset(Asset);
        return FoundAssetEditor.IsValid() ? StaticCastSharedPtr<T>(FoundAssetEditor) : nullptr;
    }

	void NarraButtonClicked();
	void NarraSettingsClicked();
	void NarraInputSettingsClicked();
	void NarraDocumentationClicked();

private:
	
	void AddToolbarExtension(FToolBarBuilder& Builder);
	TSharedRef<SWidget> GenerateNarraMenuContent();
	
	TSharedPtr<class FUICommandList> NarraCommands;
	TSharedRef<class SDockTab> OnSpawnNarraTab(const class FSpawnTabArgs& SpawnTabArgs);

	//Narra Settings
	bool HandleNarraSettingsSaved();
	void RegisterSettings();
	void UnregisterSettings();
	void BindDefaultActionInput();
	
	void OnEndPIE(const bool bIsSimulating);
	void OnPausePIE(const bool bIsSimulating);
	void OnResumePIE(const bool bIsSimulating);
};
