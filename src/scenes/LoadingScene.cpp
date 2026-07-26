#include "LoadingScene.hpp"
#include <raylib.h>
#include "../core/Constants.hpp"

void LoadingScene::OnEnter() {
    timer = 0.0f;
}

SceneType LoadingScene::Update(float dt, const IInputProvider& input) {
    timer += dt;
    if (timer > 1.5f) { // Fake load time
        return SceneType::Menu;
    }
    return SceneType::None;
}

void LoadingScene::Draw() {
    ClearBackground(BLACK);
    const char* text = "LOADING...";
    int fontSize = 40;
    int textWidth = MeasureText(text, fontSize);
    DrawText(text, GameConstants::SCREEN_WIDTH / 2 - textWidth / 2, GameConstants::SCREEN_HEIGHT / 2 - fontSize / 2, fontSize, WHITE);
}
