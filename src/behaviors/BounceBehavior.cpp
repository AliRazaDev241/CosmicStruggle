#include "BounceBehavior.hpp"
#include "../core/Constants.hpp"
#include <cstdlib>

using namespace GameConstants;

void BounceBehavior::Update(Vector2& position, Vector2 playerPos, float speed, float tickSpeed, Vector2& movementState) {
    if (movementState.x == 0.0f && movementState.y == 0.0f) {
        // Initialize with a diagonal direction towards the center of the screen
        float dx = (SCREEN_WIDTH / 2.0f) - position.x;
        float dy = (SCREEN_HEIGHT / 2.0f) - position.y;
        float mag = sqrtf(dx*dx + dy*dy);
        if (mag > 0.0f) {
            movementState.x = dx / mag;
            movementState.y = dy / mag;
        } else {
            movementState.x = 1.0f;
            movementState.y = 1.0f;
        }
    }
    
    position.x += movementState.x * speed * tickSpeed;
    position.y += movementState.y * speed * tickSpeed;
    
    if (position.x <= 0) {
        position.x = 0;
        movementState.x = -movementState.x;
    } else if (position.x >= SCREEN_WIDTH) {
        position.x = SCREEN_WIDTH;
        movementState.x = -movementState.x;
    }
    
    if (position.y <= 0) {
        position.y = 0;
        movementState.y = -movementState.y;
    } else if (position.y >= SCREEN_HEIGHT) {
        position.y = SCREEN_HEIGHT;
        movementState.y = -movementState.y;
    }
}
