#pragma once
#include <string>
#include <unordered_map>
#include "AnimationClip.hpp"

// Mirrors data/enemies/*.json schema.
// No raylib dependency.
struct EnemyDef {
    std::string id;
    int         health;
    float       speed;          // px/frame chase speed
    float       drawSize;       // draw width/height in px
    float       hitRadius;      // radius for projectile-enemy collision (64 for frog)
    float       contactRadius;  // radius for player-enemy contact collision (32 for frog = 64/2)
    int         contactDamage;
    float       rotationSpeed;  // degrees/frame cosmetic spin (per-enemy, not in GameConstants)
    std::string movementBehavior; // key into behavior registry ("chase", etc.)

    // Keyed by state name ("idle", "attack", "death", ...).
    // Optional — entities without animations will have an empty map.
    std::unordered_map<std::string, AnimationClip> animations;
};
