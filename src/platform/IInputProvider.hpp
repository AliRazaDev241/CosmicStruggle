#pragma once
#include <raylib.h>

// All gameplay and UI code talks to IInputProvider — never to raylib input functions directly.
// Desktop implementation: MouseKeyboardInput.
// Android implementation (Phase 8): TouchInput.
class IInputProvider {
public:
    virtual ~IInputProvider() = default;

    virtual Vector2 GetAimPosition() const = 0;          // mouse position (desktop) / tap (Android)
    virtual bool IsPrimaryFirePressed() const = 0;       // left-click / tap
    virtual bool IsSecondaryFirePressed() const = 0;     // right-click (Windows-only by design)
};
