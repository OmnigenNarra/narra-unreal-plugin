// Copyright 1998-2018 Epic Games, Inc. All Rights Reserved.
namespace UnrealBuildTool.Rules
{
	public class UnrealNarra : ModuleRules
	{
		public UnrealNarra(ReadOnlyTargetRules Target) : base(Target)
		{
			DefaultBuildSettings = BuildSettingsVersion.V2;
			PrivatePCHHeaderFile = "NarraPCH.h";

			PublicIncludePaths.Add(ModuleDirectory);

			PublicDependencyModuleNames.AddRange(
				new string[]
				{
					"Core",
                    "CoreUObject",
                    "Engine",
                    "Slate",
                    "SlateCore",
                    "LevelSequence",
                    "Http",
                    "JsonUtilities"
					// ... add other public dependencies that you statically link with here ...
				}
				);

			PrivateDependencyModuleNames.AddRange(
				new string[]
				{
                    "InputCore",
                    "SlateCore",
                    "ApplicationCore",
                    "Projects",
                    "Json",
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
