#include "MenuScene.hpp"
#include <raylib.h>
#include "../core/Constants.hpp"
#include "../platform/IInputProvider.hpp"

SceneType MenuScene::Update(float dt, const IInputProvider& input) {
    Vector2 aimPos = input.GetAimPosition();
    
    Rectangle playBtn = { GameConstants::SCREEN_WIDTH / 2.0f - 100, GameConstants::SCREEN_HEIGHT / 2.0f - 100, 200, 60 };
    Rectangle quitBtn = { GameConstants::SCREEN_WIDTH / 2.0f - 100, GameConstants::SCREEN_HEIGHT / 2.0f + 220, 200, 60 };
    
    // We want to detect initial click (pressed) but IInputProvider IsPrimaryFirePressed() maps to IsMouseButtonPressed
    if (input.IsPrimaryFirePressed()) {
        if (CheckCollisionPointRec(aimPos, playBtn)) {
            return SceneType::Gameplay;
        }
        if (CheckCollisionPointRec(aimPos, quitBtn)) {
            return SceneType::Quit;
        }
        
        Rectangle settingsBtn = { GameConstants::SCREEN_WIDTH / 2.0f - 100, GameConstants::SCREEN_HEIGHT / 2.0f + 140, 200, 60 };
        if (CheckCollisionPointRec(aimPos, settingsBtn)) {
            return SceneType::PushSettings;
        }
    }
    
    return SceneType::None;
}

void MenuScene::Draw() {
    ClearBackground(BLACK);
    
    const char* title = "COSMIC STRUGGLE";
    int titleSize = MeasureText(title, 60);
    DrawText(title, GameConstants::SCREEN_WIDTH / 2 - titleSize / 2, 100, 60, WHITE);
    
    // Play Button
    Rectangle playBtn = { GameConstants::SCREEN_WIDTH / 2.0f - 100, GameConstants::SCREEN_HEIGHT / 2.0f - 100, 200, 60 };
    DrawRectangleRec(playBtn, DARKGRAY);
    int playSize = MeasureText("PLAY", 30);
    DrawText("PLAY", playBtn.x + playBtn.width / 2 - playSize / 2, playBtn.y + 15, 30, WHITE);
    
    // Stubs
    Rectangle endlessBtn = { GameConstants::SCREEN_WIDTH / 2.0f - 100, GameConstants::SCREEN_HEIGHT / 2.0f - 20, 200, 60 };
    DrawRectangleRec(endlessBtn, GRAY);
    int endlessSize = MeasureText("ENDLESS", 30);
    DrawText("ENDLESS", endlessBtn.x + endlessBtn.width / 2 - endlessSize / 2, endlessBtn.y + 15, 30, LIGHTGRAY);
    
    Rectangle bugBtn = { GameConstants::SCREEN_WIDTH / 2.0f - 100, GameConstants::SCREEN_HEIGHT / 2.0f + 60, 200, 60 };
    DrawRectangleRec(bugBtn, GRAY);
    int bugSize = MeasureText("REPORT BUG", 30);
    DrawText("REPORT BUG", bugBtn.x + bugBtn.width / 2 - bugSize / 2, bugBtn.y + 15, 30, LIGHTGRAY);
    
    Rectangle settingsBtn = { GameConstants::SCREEN_WIDTH / 2.0f - 100, GameConstants::SCREEN_HEIGHT / 2.0f + 140, 200, 60 };
    DrawRectangleRec(settingsBtn, DARKGRAY);
    int settingsSize = MeasureText("SETTINGS", 30);
    DrawText("SETTINGS", settingsBtn.x + settingsBtn.width / 2 - settingsSize / 2, settingsBtn.y + 15, 30, WHITE);

    // Quit Button
    Rectangle quitBtn = { GameConstants::SCREEN_WIDTH / 2.0f - 100, GameConstants::SCREEN_HEIGHT / 2.0f + 220, 200, 60 };
    DrawRectangleRec(quitBtn, DARKGRAY);
    int quitSize = MeasureText("QUIT", 30);
    DrawText("QUIT", quitBtn.x + quitBtn.width / 2 - quitSize / 2, quitBtn.y + 15, 30, WHITE);
}
