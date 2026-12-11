#include "TapTheStarPlayerController.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "InputCoreTypes.h"
#include "Misc/ConfigCacheIni.h"

namespace
{
    constexpr float RoundLength = 30.0f;
    constexpr float TargetRadius = 38.0f;
    constexpr float HitTolerance = TargetRadius + 16.0f;
}

ATapTheStarPlayerController::ATapTheStarPlayerController()
{
    PrimaryActorTick.bCanEverTick = true;
    bEnableTouchEvents = true;
    bEnableClickEvents = true;
    bShowMouseCursor = false;
}

void ATapTheStarPlayerController::BeginPlay()
{
    Super::BeginPlay();
    GConfig->GetInt(TEXT("TapTheStar"), TEXT("BestScore"), BestScore, GGameUserSettingsIni);
    MoveStar();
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
            FinishRound();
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
        StartRound();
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
    if (FVector2D::Distance(ScreenPosition, TargetPixels) <= HitTolerance)
    {
        ++Score;
        MoveStar();
    }
}

void ATapTheStarPlayerController::MoveStar()
{
    int32 ViewportX = 0;
    int32 ViewportY = 0;
    GetViewportSize(ViewportX, ViewportY);

    if (ViewportX <= 132 || ViewportY <= 495)
    {
        StarPosition = FVector2D(0.5f, 0.55f);
        return;
    }

    const float X = FMath::FRandRange(66.0f, static_cast<float>(ViewportX) - 66.0f);
    const float Y = FMath::FRandRange(330.0f, static_cast<float>(ViewportY) - 165.0f);
    StarPosition = FVector2D(X / ViewportX, Y / ViewportY);
}

void ATapTheStarPlayerController::FinishRound()
{
    bRoundOver = true;
    if (Score > BestScore)
    {
        BestScore = Score;
        GConfig->SetInt(TEXT("TapTheStar"), TEXT("BestScore"), BestScore, GGameUserSettingsIni);
        GConfig->Flush(false, GGameUserSettingsIni);
    }
}

void ATapTheStarPlayerController::StartRound()
{
    Score = 0;
    TimeRemaining = RoundLength;
    bRoundOver = false;
    MoveStar();
}
