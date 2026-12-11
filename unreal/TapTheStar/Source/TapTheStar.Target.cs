using UnrealBuildTool;
using System.Collections.Generic;

public class TapTheStarTarget : TargetRules
{
    public TapTheStarTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        ExtraModuleNames.Add("TapTheStar");
    }
}
