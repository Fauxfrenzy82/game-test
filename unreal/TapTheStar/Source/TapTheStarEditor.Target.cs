using UnrealBuildTool;
using System.Collections.Generic;

public class TapTheStarEditorTarget : TargetRules
{
    public TapTheStarEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        ExtraModuleNames.Add("TapTheStar");
    }
}
