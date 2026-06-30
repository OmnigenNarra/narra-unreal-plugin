#include "StoryEditorCommands.h"
#include "NarraEditorPCH.h"

#define LOCTEXT_NAMESPACE "StoryEditorCommands"

void FNStoryEditorCommands::RegisterCommands()
{
	UI_COMMAND(NarraLogIn, "Narra", "Login into Narra", EUserInterfaceActionType::Button, FInputGesture());
	UI_COMMAND(NarraSettings, "Narra Settings", "Bring up Narra Settings Panel", EUserInterfaceActionType::Button, FInputChord());
	UI_COMMAND(NarraInputSettings, "Input Settings", "Bring up Project Input Panel", EUserInterfaceActionType::Button, FInputChord());
	UI_COMMAND(NarraDocumentation, "Narra Documentation", "Open Narra documentation in WebBrowser", EUserInterfaceActionType::Button, FInputChord());

	UI_COMMAND(StoryValidate, "Validate", "Coming soon", EUserInterfaceActionType::Button, FInputChord());
    UI_COMMAND(StoryExport, "Export", "Export JSON for Web", EUserInterfaceActionType::Button, FInputChord());
    UI_COMMAND(StoryImport, "Import", "Import Story from JSON", EUserInterfaceActionType::Button, FInputChord());
}


void FNDebuggerCommands::RegisterCommands()
{
	UI_COMMAND(BackInto, "Back: Into", "Show state from previous step, can go into subtrees", EUserInterfaceActionType::Button, FInputChord());
	UI_COMMAND(BackOver, "Back: Over", "Show state from previous step, don't go into subtrees", EUserInterfaceActionType::Button, FInputChord());
	UI_COMMAND(ForwardInto, "Forward: Into", "Show state from next step, can go into subtrees", EUserInterfaceActionType::Button, FInputChord());
	UI_COMMAND(ForwardOver, "Forward: Over", "Show state from next step, don't go into subtrees", EUserInterfaceActionType::Button, FInputChord());
	UI_COMMAND(StepOut, "Step Out", "Show state from next step, leave current subtree", EUserInterfaceActionType::Button, FInputChord());

	UI_COMMAND(PausePlaySession, "Pause", "Pause simulation", EUserInterfaceActionType::Button, FInputChord());
	UI_COMMAND(ResumePlaySession, "Resume", "Resume simulation", EUserInterfaceActionType::Button, FInputChord(EKeys::F5));
	UI_COMMAND(StopPlaySession, "Stop", "Stop simulation", EUserInterfaceActionType::Button, FInputChord());

	UI_COMMAND(CurrentValues, "Current", "View current values", EUserInterfaceActionType::RadioButton, FInputChord());
	UI_COMMAND(SavedValues, "Saved", "View saved values", EUserInterfaceActionType::RadioButton, FInputChord());
}

#undef LOCTEXT_NAMESPACE