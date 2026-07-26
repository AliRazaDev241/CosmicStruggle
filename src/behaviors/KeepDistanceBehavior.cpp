#include "KeepDistanceBehavior.hpp"
#include <cmath>

void KeepDistanceBehavior::Update(Vector2& position, Vector2 playerPos, float speed, float tickSpeed, Vector2& movementState) {
    Vector2 dir = { playerPos.x - position.x, playerPos.y - position.y };
    float magnitude = sqrtf(dir.x * dir.x + dir.y * dir.y);
    if (magnitude == 0.0f) return;
    
    dir.x /= magnitude;
    dir.y /= magnitude;
    
    float targetDistance = 300.0f; // Could be configurable in EnemyDef, but hardcoded for now
    
    if (magnitude > targetDistance + 10.0f) {
        position.x += dir.x * speed * tickSpeed;
        position.y += dir.y * speed * tickSpeed;
    } else if (magnitude < targetDistance - 10.0f) {
        position.x -= dir.x * speed * tickSpeed;
        position.y -= dir.y * speed * tickSpeed;
    }
}
