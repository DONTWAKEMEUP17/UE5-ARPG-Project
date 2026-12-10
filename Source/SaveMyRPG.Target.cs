using UnrealBuildTool;

public class SaveMyRPGTarget : TargetRules
{
    public SaveMyRPGTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
        ExtraModuleNames.Add("SaveMyRPG");
    }
}
