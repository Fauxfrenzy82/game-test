#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TapTheStarPlayerController.generated.h"

UCLASS()
class TAPTHESTAR_API ATapTheStarPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    ATapTheStarPlayerController();

    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupInputComponent() override;

    int32 GetScore() const { return Score; }
    float GetTimeRemaining() const { return TimeRemaining; }
    FVector2D GetStarPosition() const { return StarPosition; }
    bool IsRoundOver() const { return bRoundOver; }

private:
    void HandleTouch(ETouchIndex::Type FingerIndex, FVector Location);
    void HandleMouseTap();
    void ProcessTap(const FVector2D& ScreenPosition);
    void MoveStar();

    int32 Score = 0;
    float TimeRemaining = 30.0f;
    FVector2D StarPosition = FVector2D(0.5f, 0.5f);
    bool bRoundOver = false;
};
