#pragma once
#include <raylib.h>

// Thin wrappers over raylib's built-in collision functions.
// Only CollisionSystem and scenes are allowed to call these — entities never call
// raylib collision math directly.
class CollisionSystem {
public:
    // Circle vs circle. Delegates to CheckCollisionCircles.
    static bool CheckCircles(Vector2 center1, float radius1, Vector2 center2, float radius2) {
        return CheckCollisionCircles(center1, radius1, center2, radius2);
    }

    // Axis-aligned rect vs rect. Delegates to CheckCollisionRecs.
    static bool CheckRects(Rectangle a, Rectangle b) {
        return CheckCollisionRecs(a, b);
    }
};
