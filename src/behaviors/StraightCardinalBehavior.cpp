#include "StraightCardinalBehavior.hpp"
#include "../core/Constants.hpp"
#include <cmath>

using namespace GameConstants;

void StraightCardinalBehavior::Update(Vector2& position, Vector2 playerPos, float speed, float tickSpeed, Vector2& movementState) {
    if (movementState.x == 0.0f && movementState.y == 0.0f) {
        // Find closest edge and move perpendicularly away from it.
        float dLeft = position.x;
        float dRight = SCREEN_WIDTH - position.x;
        float dTop = position.y;
        float dBottom = SCREEN_HEIGHT - position.y;

        float minD = dLeft;
        movementState = {1.0f, 0.0f}; // move right
        
        if (dRight < minD) { minD = dRight; movementState = {-1.0f, 0.0f}; } // move left
        if (dTop < minD) { minD = dTop; movementState = {0.0f, 1.0f}; } // move down
        if (dBottom < minD) { minD = dBottom; movementState = {0.0f, -1.0f}; } // move up
    }
    
    position.x += movementState.x * speed * tickSpeed;
    position.y += movementState.y * speed * tickSpeed;
}
