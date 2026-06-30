// Copyright 1998-2018 Epic Games, Inc. All Rights Reserved.
namespace UnrealBuildTool.Rules
{
	public class UnrealNarraEditor : ModuleRules
	{
		public UnrealNarraEditor(ReadOnlyTargetRules Target) : base(Target)
		{
            DefaultBuildSettings = BuildSettingsVersion.V2;
            PrivatePCHHeaderFile = "NarraEditorPCH.h";

            bAddDefaultIncludePaths = true;
            WhitelistRestrictedFolders.AddRange(
            new string[] {
            }
            );


            PublicIncludePaths.AddRange(
			    new string[] {
                    "Runtime",
                    "Runtime/UMG/Public/Blueprint",
                    "Editor/UnrealEd/Public/Toolkits",
                    "Editor/UnrealEd",
                    "Editor/EditorStyle",
                    "Editor/EditorStyle/Public/Classes",
                }
				);

            PublicIncludePaths.Add(ModuleDirectory);

            PublicDependencyModuleNames.AddRange(
				new string[]
				{
                    "Core",
                    "CoreUObject",
                    "Engine",
                    "Slate",
                    "UnrealEd",
                    "UMG",
                    "SlateCore",
                    "UnrealNarra",
                    "Http",
                    "JsonUtilities",
                    "ToolMenus"
                }
				);

			PrivateDependencyModuleNames.AddRange(
				new string[]
				{
                    "InputCore",
                    "SlateCore",
                    "PropertyEditor",
                    "LevelEditor",
                    "EditorStyle",
                    "ApplicationCore",
                    "GraphEditor",
                    "KismetWidgets",
                    "BlueprintGraph",
                    "Projects",
                    "Json",
                    "ContentBrowser",
                    "EditorWidgets",
                    "UnrealNarra",
                    "CurveEditor",
                    "LevelSequence",
                    "WebBrowser"
                }
				);

			DynamicallyLoadedModuleNames.AddRange(
				new string[]
				{
					// ... add any modules that your module loads dynamically here ...
				}
				);
		}
	}
}
