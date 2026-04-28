using UnrealBuildTool;
using System.Collections.Generic;

public class ParadoxEditorTarget : TargetRules
{
	public ParadoxEditorTarget( TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
		ExtraModuleNames.Add("Paradox");
	}
}
