#pragma once
#include "Framework/Commands/Commands.h"

#include "CoreMinimal.h"
#include "EditorStyleSet.h"

#include "Editor/Common/NarraStyle.h"

//#include "PaperStyle.h"

class FNStoryEditorCommands : public TCommands<FNStoryEditorCommands>
{
public:
	FNStoryEditorCommands()
		: TCommands<FNStoryEditorCommands>(
			TEXT("NarraEditor"), // Context name for fast lookup //change name to Narra.commands
			NSLOCTEXT("Narra.Common", "Common", "Common"), // Localized context name for displaying
			NAME_None, // Parent
			FNarraStyle::Get()->GetStyleSetName()
			)
	{
	}

	// TCommand<> interface
	virtual void RegisterCommands() override;
	// End of TCommand<> interface

public:
	TSharedPtr<FUICommandInfo> NarraLogIn;
	TSharedPtr<FUICommandInfo> NarraSettings;
	TSharedPtr<FUICommandInfo> NarraInputSettings;
	TSharedPtr<FUICommandInfo> NarraDocumentation;
	
	TSharedPtr<FUICommandInfo> StoryValidate;
    TSharedPtr<FUICommandInfo> StoryExport;
    TSharedPtr<FUICommandInfo> StoryImport;
};

class FNDebuggerCommands : public TCommands<FNDebuggerCommands>
{
public:
	FNDebuggerCommands()
		: TCommands<FNDebuggerCommands>(
			TEXT("BTEditor.Debugger"),
			NSLOCTEXT("Debugger", "Debugger", "Debugger"),
			NAME_None,
			FEditorStyle::GetStyleSetName()
			)
	{
	}

	TSharedPtr<FUICommandInfo> BackInto;
	TSharedPtr<FUICommandInfo> BackOver;
	TSharedPtr<FUICommandInfo> ForwardInto;
	TSharedPtr<FUICommandInfo> ForwardOver;
	TSharedPtr<FUICommandInfo> StepOut;

	TSharedPtr<FUICommandInfo> PausePlaySession;
	TSharedPtr<FUICommandInfo> ResumePlaySession;
	TSharedPtr<FUICommandInfo> StopPlaySession;

	TSharedPtr<FUICommandInfo> CurrentValues;
	TSharedPtr<FUICommandInfo> SavedValues;

	/** Initialize commands */
	virtual void RegisterCommands() override;
};