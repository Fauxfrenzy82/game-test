#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "TapTheStarHUD.generated.h"

UCLASS()
class TAPTHESTAR_API ATapTheStarHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;
};
