#include "SettingsScene.hpp"
#include <raylib.h>
#include "../core/Constants.hpp"
#include "../platform/IInputProvider.hpp"

#include <cmath>

SettingsScene::SettingsScene() {
    masterVolume = (int)std::round(GetMasterVolume() * 100.0f);
}

void SettingsScene::OnEnter() {
    masterVolume = (int)std::round(GetMasterVolume() * 100.0f);
}

SceneType SettingsScene::Update(float dt, const IInputProvider& input) {
    Vector2 aimPos = input.GetAimPosition();
    
    Rectangle backBtn = { GameConstants::SCREEN_WIDTH / 2.0f - 100, GameConstants::SCREEN_HEIGHT / 2.0f + 200, 200, 60 };
    Rectangle minusBtn = { GameConstants::SCREEN_WIDTH / 2.0f - 120, GameConstants::SCREEN_HEIGHT / 2.0f, 60, 60 };
    Rectangle plusBtn = { GameConstants::SCREEN_WIDTH / 2.0f + 60, GameConstants::SCREEN_HEIGHT / 2.0f, 60, 60 };
    
    if (input.IsPrimaryFirePressed()) {
        if (CheckCollisionPointRec(aimPos, backBtn)) {
            return SceneType::Pop;
        }
        if (CheckCollisionPointRec(aimPos, minusBtn)) {
            masterVolume -= 10;
            if (masterVolume < 0) masterVolume = 0;
            SetMasterVolume(masterVolume / 100.0f);
        }
        if (CheckCollisionPointRec(aimPos, plusBtn)) {
            masterVolume += 10;
            if (masterVolume > 100) masterVolume = 100;
            SetMasterVolume(masterVolume / 100.0f);
        }
    }
    
    return SceneType::None;
}

void SettingsScene::Draw() {
    ClearBackground(BLACK);
    
    const char* title = "SETTINGS";
    int titleSize = MeasureText(title, 60);
    DrawText(title, GameConstants::SCREEN_WIDTH / 2 - titleSize / 2, 100, 60, WHITE);
    
    const char* volText = TextFormat("Master Volume: %d%%", masterVolume);
    int volSize = MeasureText(volText, 30);
    DrawText(volText, GameConstants::SCREEN_WIDTH / 2 - volSize / 2, GameConstants::SCREEN_HEIGHT / 2 - 60, 30, WHITE);
    
    Rectangle minusBtn = { GameConstants::SCREEN_WIDTH / 2.0f - 120, GameConstants::SCREEN_HEIGHT / 2.0f, 60, 60 };
    DrawRectangleRec(minusBtn, DARKGRAY);
    DrawText("-", minusBtn.x + 22, minusBtn.y + 15, 30, WHITE);
    
    Rectangle plusBtn = { GameConstants::SCREEN_WIDTH / 2.0f + 60, GameConstants::SCREEN_HEIGHT / 2.0f, 60, 60 };
    DrawRectangleRec(plusBtn, DARKGRAY);
    DrawText("+", plusBtn.x + 22, plusBtn.y + 15, 30, WHITE);
    
    Rectangle backBtn = { GameConstants::SCREEN_WIDTH / 2.0f - 100, GameConstants::SCREEN_HEIGHT / 2.0f + 200, 200, 60 };
    DrawRectangleRec(backBtn, DARKGRAY);
    int backSize = MeasureText("BACK", 30);
    DrawText("BACK", backBtn.x + backBtn.width / 2 - backSize / 2, backBtn.y + 15, 30, WHITE);
}
