// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class TheNightMaze : ModuleRules
{
	public TheNightMaze(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"TheNightMaze",
			"TheNightMaze/Variant_Horror",
			"TheNightMaze/Variant_Horror/UI",
			"TheNightMaze/Variant_Shooter",
			"TheNightMaze/Variant_Shooter/AI",
			"TheNightMaze/Variant_Shooter/UI",
			"TheNightMaze/Variant_Shooter/Weapons"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
