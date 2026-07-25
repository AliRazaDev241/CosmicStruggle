#pragma once
#include <string>

// Mirrors data/projectiles/*.json schema.
// No raylib dependency beyond types that are unavoidable (none here).
struct ProjectileDef {
    std::string id;
    float       speed;        // px/frame
    float       drawScale;    // multiplier on the base 16x16 draw rect
    float       hitRadius;    // radius for projectile-enemy collision
    bool        destructible; // can player bullets destroy this projectile?
};
