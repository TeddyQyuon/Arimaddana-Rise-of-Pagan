using UnrealBuildTool;
using System.Collections.Generic;

public class BaganOpenWorldTarget : TargetRules
{
	public BaganOpenWorldTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("BaganOpenWorld");
	}
}
