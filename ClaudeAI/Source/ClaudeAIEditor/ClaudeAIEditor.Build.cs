using UnrealBuildTool;

public class ClaudeAIEditor : ModuleRules
{
	public ClaudeAIEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"ClaudeAI",
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"UnrealEd",
			"Slate",
			"SlateCore",
			"EditorStyle",
			"ToolMenus",
			"HTTP",
			"Json",
			"JsonUtilities",
			"WorkspaceMenuStructure",
		});
	}
}
