// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class RoadRush : ModuleRules
{
	public RoadRush(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"ChaosVehicles",
			"PhysicsCore",
			"AIModule",
			"GameplayTasks",
			"NavigationSystem",
			"UMG",
			"SlateCore",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"Chaos"
		});
	}
}
