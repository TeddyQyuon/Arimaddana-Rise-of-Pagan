using UnrealBuildTool;
using System.Collections.Generic;

public class BaganOpenWorldEditorTarget : TargetRules
{
	public BaganOpenWorldEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("BaganOpenWorld");
	}
}
