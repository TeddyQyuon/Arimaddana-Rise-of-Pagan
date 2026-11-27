using UnrealBuildTool;

public class BaganOpenWorld : ModuleRules
{
	public BaganOpenWorld(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"UMG"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"SlateCore"
		});
	}
}
