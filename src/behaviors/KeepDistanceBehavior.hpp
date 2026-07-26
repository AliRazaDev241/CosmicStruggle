#pragma once
#include "IMovementBehavior.hpp"

// Chases the player up to a minimum distance, then maintains it.
class KeepDistanceBehavior : public IMovementBehavior {
public:
    void Update(Vector2& position, Vector2 playerPos, float speed, float tickSpeed, Vector2& movementState) override;
};
