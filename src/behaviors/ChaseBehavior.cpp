#include "ChaseBehavior.hpp"
#include <cmath>

// Ports legacy enemy.cpp L31-43 exactly:
// compute direction vector to player, normalize, multiply by speed.
void ChaseBehavior::Update(Vector2& position, Vector2 playerPos, float speed, float tickSpeed, Vector2& movementState) {
    Vector2 dir = { playerPos.x - position.x, playerPos.y - position.y };
    float magnitude = sqrtf(dir.x * dir.x + dir.y * dir.y);
    if (magnitude != 0.0f) {
        dir.x /= magnitude;
        dir.y /= magnitude;
    }
    position.x += dir.x * speed * tickSpeed;
    position.y += dir.y * speed * tickSpeed;
}
