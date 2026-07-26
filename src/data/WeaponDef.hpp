#pragma once
#include <string>
#include <unordered_map>
#include "AnimationClip.hpp"

// Mirrors data/weapons/*.json schema.
// No raylib dependency.
struct WeaponDef {
    std::string id;
    float       recoilForce;    // impulse magnitude applied to player on fire
    float       fireSpinKick;   // degrees added to rotationAngle on fire (distinct from IDLE_SPIN_SPEED)
    std::string projectileId;   // "" = no projectile spawned (e.g. shotgun_recoil Phase 1)
    int         projectileCount = 1;
    float       spreadAngle = 0.0f; // degrees total spread
    std::string soundFile;      // path relative to working directory

    // Keyed by state name ("idle", "fire", ...).
    // Optional — weapons without animation clips will have an empty map.
    std::unordered_map<std::string, AnimationClip> animations;
};
