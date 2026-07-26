#pragma once
#include "IMovementBehavior.hpp"

// Moves in a straight line, bouncing off screen edges.
class BounceBehavior : public IMovementBehavior {
public:
    void Update(Vector2& position, Vector2 playerPos, float speed, float tickSpeed, Vector2& movementState) override;
};
