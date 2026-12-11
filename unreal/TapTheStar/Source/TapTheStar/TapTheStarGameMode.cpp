#include "TapTheStarGameMode.h"
#include "TapTheStarHUD.h"
#include "TapTheStarPlayerController.h"

ATapTheStarGameMode::ATapTheStarGameMode()
{
    PlayerControllerClass = ATapTheStarPlayerController::StaticClass();
    HUDClass = ATapTheStarHUD::StaticClass();
}
