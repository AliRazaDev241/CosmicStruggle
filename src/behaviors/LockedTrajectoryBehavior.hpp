#pragma once
#include "IMovementBehavior.hpp"

// Locks direction towards the player at spawn, travels straight.
class LockedTrajectoryBehavior : public IMovementBehavior {
public:
    void Update(Vector2& position, Vector2 playerPos, float speed, float tickSpeed, Vector2& movementState) override;
};
