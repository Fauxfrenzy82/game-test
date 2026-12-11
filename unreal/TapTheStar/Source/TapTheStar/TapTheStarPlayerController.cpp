#include "TapTheStarPlayerController.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "InputCoreTypes.h"

ATapTheStarPlayerController::ATapTheStarPlayerController()
{
    PrimaryActorTick.bCanEverTick = true;
    bEnableTouchEvents = true;
    bEnableClickEvents = true;
    bShowMouseCursor = false;
}

void ATapTheStarPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();

    if (InputComponent)
    {
        InputComponent->BindTouch(IE_Pressed, this, &ATapTheStarPlayerController::HandleTouch);
        InputComponent->BindKey(EKeys::LeftMouseButton, IE_Pressed, this, &ATapTheStarPlayerController::HandleMouseTap);
    }
}

void ATapTheStarPlayerController::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (!bRoundOver)
    {
        TimeRemaining = FMath::Max(0.0f, TimeRemaining - DeltaSeconds);
        if (TimeRemaining <= 0.0f)
        {
            bRoundOver = true;
        }
    }
}

void ATapTheStarPlayerController::HandleTouch(ETouchIndex::Type FingerIndex, FVector Location)
{
    ProcessTap(FVector2D(Location.X, Location.Y));
}

void ATapTheStarPlayerController::HandleMouseTap()
{
    float X = 0.0f;
    float Y = 0.0f;
    if (GetMousePosition(X, Y))
    {
        ProcessTap(FVector2D(X, Y));
    }
}

void ATapTheStarPlayerController::ProcessTap(const FVector2D& ScreenPosition)
{
    if (bRoundOver)
    {
        Score = 0;
        TimeRemaining = 30.0f;
        bRoundOver = false;
        MoveStar();
        return;
    }

    int32 ViewportX = 0;
    int32 ViewportY = 0;
    GetViewportSize(ViewportX, ViewportY);
    if (ViewportX <= 0 || ViewportY <= 0)
    {
        return;
    }

    const FVector2D TargetPixels(StarPosition.X * ViewportX, StarPosition.Y * ViewportY);
    if (FVector2D::Distance(ScreenPosition, TargetPixels) <= 90.0f)
    {
        ++Score;
        MoveStar();
    }
}

void ATapTheStarPlayerController::MoveStar()
{
    StarPosition.X = FMath::FRandRange(0.15f, 0.85f);
    StarPosition.Y = FMath::FRandRange(0.20f, 0.80f);
}
