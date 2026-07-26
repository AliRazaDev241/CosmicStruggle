#pragma once
#include "IMovementBehavior.hpp"

// Travels straight in the direction it was spawned, despawns off-screen.
class StraightCardinalBehavior : public IMovementBehavior {
public:
    void Update(Vector2& position, Vector2 playerPos, float speed, float tickSpeed, Vector2& movementState) override;
};
