#pragma once
#include "IInputProvider.hpp"

// Desktop implementation of IInputProvider using mouse + keyboard.
// The ONLY place in the codebase that calls GetMouseX/Y, IsMouseButtonPressed.
class MouseKeyboardInput : public IInputProvider {
public:
    Vector2 GetAimPosition() const override;
    bool IsPrimaryFirePressed() const override;
    bool IsSecondaryFirePressed() const override;
};
