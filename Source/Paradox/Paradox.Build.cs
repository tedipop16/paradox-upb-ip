using UnrealBuildTool;

public class Paradox : ModuleRules
{
	public Paradox(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { 
			"Core", "CoreUObject", "Engine", "InputCore", 
			"UMG", "Slate", "SlateCore",
			"EnhancedInput"
		});

		PrivateDependencyModuleNames.AddRange(new string[] {  });
	}
}
