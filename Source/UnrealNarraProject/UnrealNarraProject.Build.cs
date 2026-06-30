// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;

public class UnrealNarraProject : ModuleRules
{
	public UnrealNarraProject(ReadOnlyTargetRules Target) : base(Target)
	{
		DefaultBuildSettings = BuildSettingsVersion.V2;
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "UnrealNarra", "UnrealNarraEditor", "Slate", "SlateCore", "UnrealEd", "GraphEditor", "EditorStyle", "Json", "CurveEditor" });

        PrivateDependencyModuleNames.AddRange(new string[] {  });
	}
}
