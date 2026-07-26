#include "PauseOverlay.hpp"
#include <raylib.h>
#include "../core/Constants.hpp"
#include "../platform/IInputProvider.hpp"

PauseOverlay::Result PauseOverlay::Update(const IInputProvider& input) {
    Vector2 aimPos = input.GetAimPosition();
    
    Rectangle resumeBtn = { GameConstants::SCREEN_WIDTH / 2.0f - 100, GameConstants::SCREEN_HEIGHT / 2.0f - 60, 200, 60 };
    Rectangle optionsBtn = { GameConstants::SCREEN_WIDTH / 2.0f - 100, GameConstants::SCREEN_HEIGHT / 2.0f + 20, 200, 60 };
    Rectangle quitBtn = { GameConstants::SCREEN_WIDTH / 2.0f - 100, GameConstants::SCREEN_HEIGHT / 2.0f + 100, 200, 60 };
    
    if (input.IsPrimaryFirePressed()) {
        if (CheckCollisionPointRec(aimPos, resumeBtn)) {
            return Result::Resume;
        }
        if (CheckCollisionPointRec(aimPos, optionsBtn)) {
            return Result::Settings;
        }
        if (CheckCollisionPointRec(aimPos, quitBtn)) {
            return Result::Quit;
        }
    }
    
    return Result::None;
}

void PauseOverlay::Draw() {
    DrawRectangle(0, 0, GameConstants::SCREEN_WIDTH, GameConstants::SCREEN_HEIGHT, Fade(BLACK, 0.7f));
    
    const char* title = "PAUSED";
    int titleSize = MeasureText(title, 60);
    DrawText(title, GameConstants::SCREEN_WIDTH / 2 - titleSize / 2, 150, 60, WHITE);
    
    // Resume Button
    Rectangle resumeBtn = { GameConstants::SCREEN_WIDTH / 2.0f - 100, GameConstants::SCREEN_HEIGHT / 2.0f - 60, 200, 60 };
    DrawRectangleRec(resumeBtn, DARKGRAY);
    int resumeSize = MeasureText("RESUME", 30);
    DrawText("RESUME", resumeBtn.x + resumeBtn.width / 2 - resumeSize / 2, resumeBtn.y + 15, 30, WHITE);
    
    // Options Button
    Rectangle optionsBtn = { GameConstants::SCREEN_WIDTH / 2.0f - 100, GameConstants::SCREEN_HEIGHT / 2.0f + 20, 200, 60 };
    DrawRectangleRec(optionsBtn, DARKGRAY);
    int optionsSize = MeasureText("OPTIONS", 30);
    DrawText("OPTIONS", optionsBtn.x + optionsBtn.width / 2 - optionsSize / 2, optionsBtn.y + 15, 30, WHITE);
    
    // Quit Button
    Rectangle quitBtn = { GameConstants::SCREEN_WIDTH / 2.0f - 100, GameConstants::SCREEN_HEIGHT / 2.0f + 100, 200, 60 };
    DrawRectangleRec(quitBtn, DARKGRAY);
    int quitSize = MeasureText("QUIT", 30);
    DrawText("QUIT", quitBtn.x + quitBtn.width / 2 - quitSize / 2, quitBtn.y + 15, 30, WHITE);
}
