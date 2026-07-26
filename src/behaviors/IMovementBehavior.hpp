#pragma once
#include <raylib.h>

// Interface for movement behaviors. Entities never subclass per type —
// they hold an IMovementBehavior* and delegate Update() to it.
class IMovementBehavior {
public:
    virtual ~IMovementBehavior() = default;

    // Moves position toward playerPos at the given speed (px/frame).
    // movementState provides persistent storage for the behavior (e.g. bounce direction).
    virtual void Update(Vector2& position, Vector2 playerPos, float speed, float tickSpeed, Vector2& movementState) = 0;
};
