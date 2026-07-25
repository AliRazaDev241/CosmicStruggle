#include "MouseKeyboardInput.hpp"
#include <raylib.h>

Vector2 MouseKeyboardInput::GetAimPosition() const {
    return { (float)GetMouseX(), (float)GetMouseY() };
}

bool MouseKeyboardInput::IsPrimaryFirePressed() const {
    return IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

bool MouseKeyboardInput::IsSecondaryFirePressed() const {
    return IsMouseButtonPressed(MOUSE_BUTTON_RIGHT);
}
