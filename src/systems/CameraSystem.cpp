#include "CameraSystem.hpp"
#include "../core/Constants.hpp"
#include <algorithm>

CameraSystem::CameraSystem() {
    renderTarget = LoadRenderTexture(GameConstants::SCREEN_WIDTH, GameConstants::SCREEN_HEIGHT);
    SetTextureFilter(renderTarget.texture, TEXTURE_FILTER_BILINEAR);
}

CameraSystem::~CameraSystem() {
    UnloadRenderTexture(renderTarget);
}

void CameraSystem::BeginDraw() {
    BeginTextureMode(renderTarget);
    ClearBackground(BLACK); // Or whatever background color is appropriate
}

void CameraSystem::EndDraw() {
    EndTextureMode();

    BeginDrawing();
    ClearBackground(BLACK);

    // Calculate scaling with letterboxing/pillarboxing
    float scale = std::min(
        (float)GetScreenWidth() / GameConstants::SCREEN_WIDTH,
        (float)GetScreenHeight() / GameConstants::SCREEN_HEIGHT
    );

    // Dest rectangle
    Rectangle dest = {
        (GetScreenWidth() - ((float)GameConstants::SCREEN_WIDTH * scale)) * 0.5f,
        (GetScreenHeight() - ((float)GameConstants::SCREEN_HEIGHT * scale)) * 0.5f,
        (float)GameConstants::SCREEN_WIDTH * scale,
        (float)GameConstants::SCREEN_HEIGHT * scale
    };

    // Source rectangle, Y flipped for OpenGL render texture
    Rectangle source = {
        0.0f,
        0.0f,
        (float)renderTarget.texture.width,
        -(float)renderTarget.texture.height
    };

    DrawTexturePro(renderTarget.texture, source, dest, {0,0}, 0.0f, WHITE);
    EndDrawing();
}
