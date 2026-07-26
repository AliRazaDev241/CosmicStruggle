#pragma once
#include "IMovementBehavior.hpp"

// Ports legacy enemy.cpp::Update() exactly:
// normalize direction to player, multiply by speed.
class ChaseBehavior : public IMovementBehavior {
public:
    void Update(Vector2& position, Vector2 playerPos, float speed, float tickSpeed, Vector2& movementState) override;
};
