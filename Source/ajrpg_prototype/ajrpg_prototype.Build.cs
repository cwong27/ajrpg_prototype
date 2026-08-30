// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ajrpg_prototype : ModuleRules
{
	public ajrpg_prototype(ReadOnlyTargetRules Target) : base(Target)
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
			"ajrpg_prototype",
			"ajrpg_prototype/Variant_Platforming",
			"ajrpg_prototype/Variant_Platforming/Animation",
			"ajrpg_prototype/Variant_Combat",
			"ajrpg_prototype/Variant_Combat/AI",
			"ajrpg_prototype/Variant_Combat/Animation",
			"ajrpg_prototype/Variant_Combat/Gameplay",
			"ajrpg_prototype/Variant_Combat/Interfaces",
			"ajrpg_prototype/Variant_Combat/UI",
			"ajrpg_prototype/Variant_SideScrolling",
			"ajrpg_prototype/Variant_SideScrolling/AI",
			"ajrpg_prototype/Variant_SideScrolling/Gameplay",
			"ajrpg_prototype/Variant_SideScrolling/Interfaces",
			"ajrpg_prototype/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
