#include "MouseKeyboardInput.hpp"
#include <raylib.h>

#include "../core/Constants.hpp"
#include <algorithm>

Vector2 MouseKeyboardInput::GetAimPosition() const {
    float scale = std::min(
        (float)GetScreenWidth() / GameConstants::SCREEN_WIDTH,
        (float)GetScreenHeight() / GameConstants::SCREEN_HEIGHT
    );
    Vector2 offset = {
        (GetScreenWidth() - ((float)GameConstants::SCREEN_WIDTH * scale)) * 0.5f,
        (GetScreenHeight() - ((float)GameConstants::SCREEN_HEIGHT * scale)) * 0.5f
    };
    
    float mx = (GetMouseX() - offset.x) / scale;
    float my = (GetMouseY() - offset.y) / scale;
    return { mx, my };
}

bool MouseKeyboardInput::IsPrimaryFirePressed() const {
    return IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

bool MouseKeyboardInput::IsSecondaryFirePressed() const {
    return IsMouseButtonPressed(MOUSE_BUTTON_RIGHT);
}
