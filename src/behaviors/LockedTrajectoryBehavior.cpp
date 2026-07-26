#include "LockedTrajectoryBehavior.hpp"
#include <cmath>

void LockedTrajectoryBehavior::Update(Vector2& position, Vector2 playerPos, float speed, float tickSpeed, Vector2& movementState) {
    if (movementState.x == 0.0f && movementState.y == 0.0f) {
        float dx = playerPos.x - position.x;
        float dy = playerPos.y - position.y;
        float mag = sqrtf(dx*dx + dy*dy);
        if (mag > 0.0f) {
            movementState.x = dx / mag;
            movementState.y = dy / mag;
        } else {
            movementState.x = 1.0f;
            movementState.y = 0.0f;
        }
    }
    
    position.x += movementState.x * speed * tickSpeed;
    position.y += movementState.y * speed * tickSpeed;
}
