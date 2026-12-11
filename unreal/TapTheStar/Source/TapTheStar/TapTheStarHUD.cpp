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
    const FString ScoreText = FString::Printf(TEXT("SCORE  %d"), PC->GetScore());
    const FString TimeText = FString::Printf(TEXT("TIME  %02d"), FMath::CeilToInt(PC->GetTimeRemaining()));

    DrawText(TEXT("TAP THE STAR"), FLinearColor(0.95f, 0.94f, 1.0f), W * 0.06f, H * 0.06f, GEngine->GetLargeFont(), 1.2f, false);
    DrawText(ScoreText, FLinearColor::White, W * 0.06f, H * 0.14f, GEngine->GetLargeFont(), 0.8f, false);
    DrawText(TimeText, FLinearColor(0.65f, 0.85f, 1.0f), W * 0.78f, H * 0.14f, GEngine->GetLargeFont(), 0.8f, false);

    if (PC->IsRoundOver())
    {
        DrawText(TEXT("ROUND COMPLETE"), FLinearColor(1.0f, 0.82f, 0.25f), W * 0.28f, H * 0.43f, GEngine->GetLargeFont(), 1.3f, false);
        DrawText(TEXT("TAP TO RESTART"), FLinearColor::White, W * 0.33f, H * 0.53f, GEngine->GetLargeFont(), 0.8f, false);
        return;
    }

    const FVector2D Star = PC->GetStarPosition() * FVector2D(W, H);
    const float Outer = FMath::Min(W, H) * 0.055f;
    const float Inner = Outer * 0.43f;
    TArray<FVector2D> Points;
    Points.Reserve(10);

    for (int32 I = 0; I < 10; ++I)
    {
        const float Radius = (I % 2 == 0) ? Outer : Inner;
        const float Angle = -PI * 0.5f + (PI / 5.0f) * I;
        Points.Add(Star + FVector2D(FMath::Cos(Angle), FMath::Sin(Angle)) * Radius);
    }

    for (int32 I = 0; I < Points.Num(); ++I)
    {
        Canvas->K2_DrawLine(Points[I], Points[(I + 1) % Points.Num()], 5.0f, FLinearColor(1.0f, 0.78f, 0.20f));
    }
}
