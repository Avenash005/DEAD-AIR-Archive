using UnrealBuildTool;

public class Main01 : ModuleRules
{
    public Main01(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "InputCore", "RenderCore", "RHI", "GeometryCore", "GeometryFramework", "AudioMixer" });
    }
}
