using UnrealBuildTool;
using System.IO;

public class MonolithBlueprint : ModuleRules
{
	public MonolithBlueprint(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"MonolithCore",
			"UnrealEd",
			"BlueprintGraph",
			"BlueprintEditorLibrary",
			"SubobjectDataInterface",
			"Kismet",
			"KismetCompiler",
			"EditorScriptingUtilities",
			"Json",
			"JsonUtilities"
		});

		// UE 5.7 compatibility: explicit include paths for modules whose paths
		// are not automatically resolved by the dependency system
		string EngineDir = Path.GetFullPath(Target.RelativeEnginePath);
		PrivateIncludePaths.Add(Path.Combine(EngineDir, "Source", "Editor", "BlueprintEditorLibrary", "Public"));
		PrivateIncludePaths.Add(Path.Combine(EngineDir, "Plugins", "Editor", "EditorScriptingUtilities", "Source", "EditorScriptingUtilities", "Public"));
	}
}
