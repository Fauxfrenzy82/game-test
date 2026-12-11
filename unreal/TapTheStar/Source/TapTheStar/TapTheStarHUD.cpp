#include "TapTheStarHUD.h"
#include "TapTheStarPlayerController.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"

void ATapTheStarHUD::DrawHUD()
{
    Super::DrawHUD();

    if (!Canvas)
    {
        return;
    }

    const ATapTheStarPlayerController* PC = Cast<ATapTheStarPlayerController>(GetOwningPlayerController());
    if (!PC)
    {
        return;
    }

    const float W = Canvas->ClipX;
    const float H = Canvas->ClipY;
    const UFont* Font = GEngine->GetLargeFont();
    const FString ScoreText = FString::Printf(TEXT("%d"), PC->GetScore());
    const FString TimeText = FString::Printf(TEXT("%d"), FMath::CeilToInt(PC->GetTimeRemaining()));
    const FString BestText = FString::Printf(TEXT("BEST  %d"), PC->GetBestScore());

    DrawRect(FLinearColor(0.035f, 0.047f, 0.09f, 1.0f), 0.0f, 0.0f, W, H);

    // Quiet decorative starfield.
    for (int32 I = 0; I < 24; ++I)
    {
        const float X = FMath::Fmod(static_cast<float>(I * 83 + 29), W);
        const float Y = FMath::Fmod(static_cast<float>(I * 137 + 61), H);
        Canvas->K2_DrawLine(FVector2D(X - 1.5f, Y), FVector2D(X + 1.5f, Y), 1.0f, FLinearColor(0.55f, 0.68f, 1.0f, 0.32f));
    }

    DrawText(TEXT("TAP THE STAR"), FLinearColor(0.96f, 0.97f, 1.0f), W * 0.29f, H * 0.105f, const_cast<UFont*>(Font), 1.0f, false);
    DrawText(TEXT("30-SECOND REFLEX CHALLENGE"), FLinearColor(0.53f, 0.57f, 0.71f), W * 0.27f, H * 0.16f, const_cast<UFont*>(Font), 0.43f, false);

    DrawText(TEXT("SCORE"), FLinearColor(0.55f, 0.60f, 0.73f), W * 0.07f, H * 0.255f, const_cast<UFont*>(Font), 0.48f, false);
    DrawText(ScoreText, FLinearColor::White, W * 0.07f, H * 0.30f, const_cast<UFont*>(Font), 1.45f, false);
    DrawText(TEXT("TIME"), FLinearColor(0.55f, 0.60f, 0.73f), W * 0.80f, H * 0.255f, const_cast<UFont*>(Font), 0.48f, false);
    const FLinearColor TimerColor = PC->GetTimeRemaining() <= 10.0f ? FLinearColor(1.0f, 0.81f, 0.44f) : FLinearColor::White;
    DrawText(TimeText, TimerColor, W * 0.80f, H * 0.30f, const_cast<UFont*>(Font), 1.45f, false);
    DrawText(BestText, FLinearColor(0.67f, 0.71f, 0.84f), W * 0.40f, H * 0.365f, const_cast<UFont*>(Font), 0.55f, false);

    if (PC->IsRoundOver())
    {
        DrawRect(FLinearColor(0.02f, 0.03f, 0.08f, 0.82f), 0.0f, 0.0f, W, H);
        DrawText(TEXT("TIME'S UP"), FLinearColor::White, W * 0.33f, H * 0.43f, const_cast<UFont*>(Font), 1.35f, false);
        const FString ResultText = FString::Printf(TEXT("You scored %d"), PC->GetScore());
        DrawText(ResultText, FLinearColor(1.0f, 0.78f, 0.34f), W * 0.38f, H * 0.49f, const_cast<UFont*>(Font), 0.8f, false);
        DrawText(TEXT("TAP ANYWHERE TO PLAY AGAIN"), FLinearColor(0.76f, 0.80f, 0.91f), W * 0.23f, H * 0.57f, const_cast<UFont*>(Font), 0.55f, false);
        return;
    }

    const FVector2D Star = PC->GetStarPosition() * FVector2D(W, H);
    const float Outer = FMath::Min(W, H) * (38.0f / 480.0f);
    const float Inner = Outer * 0.46f;

    // Three soft outline passes create a simple glow without expensive effects.
    for (int32 Pass = 2; Pass >= 0; --Pass)
    {
        const float Radius = Outer * (1.55f - Pass * 0.20f);
        const float Thickness = Pass == 0 ? 4.0f : 2.0f;
        const FLinearColor GlowColor = Pass == 0
            ? FLinearColor(1.0f, 0.78f, 0.34f, 1.0f)
            : FLinearColor(1.0f, 0.72f, 0.25f, 0.16f);

        TArray<FVector2D> Points;
        Points.Reserve(10);
        for (int32 I = 0; I < 10; ++I)
        {
            const float RadiusAtPoint = (I % 2 == 0) ? Radius : Radius * 0.46f;
            const float Angle = -PI * 0.5f + (PI / 5.0f) * I;
            Points.Add(Star + FVector2D(FMath::Cos(Angle), FMath::Sin(Angle)) * RadiusAtPoint);
        }
        for (int32 I = 0; I < Points.Num(); ++I)
        {
            Canvas->K2_DrawLine(Points[I], Points[(I + 1) % Points.Num()], Thickness, GlowColor);
        }
    }

    Canvas->K2_DrawLine(Star - FVector2D(3.0f, 0.0f), Star + FVector2D(3.0f, 0.0f), 2.0f, FLinearColor(1.0f, 0.96f, 0.84f));
    DrawText(TEXT("TAP THE GLOWING STAR"), FLinearColor(0.76f, 0.80f, 0.91f), W * 0.31f, H * 0.90f, const_cast<UFont*>(Font), 0.58f, false);
    DrawText(TEXT("No ads  |  No internet needed"), FLinearColor(0.41f, 0.46f, 0.59f), W * 0.31f, H * 0.94f, const_cast<UFont*>(Font), 0.45f, false);
}
