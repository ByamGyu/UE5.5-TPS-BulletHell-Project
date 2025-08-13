// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class UE5_BulletHell : ModuleRules
{
	public UE5_BulletHell(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "AIModule", "GameplayTasks", "NavigationSystem", "UMG", "LevelSequence", "Niagara", "DataTableEditor", "CableComponent", "MotionWarping" });
	}
}
