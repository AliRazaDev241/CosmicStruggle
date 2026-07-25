#pragma once
#include <string>

// Mirrors data/weapons/*.json schema.
// No raylib dependency.
struct WeaponDef {
    std::string id;
    float       recoilForce;    // impulse magnitude applied to player on fire
    float       fireSpinKick;   // degrees added to rotationAngle on fire (distinct from IDLE_SPIN_SPEED)
    std::string projectileId;   // "" = no projectile spawned (e.g. shotgun_recoil Phase 1)
    std::string soundFile;      // path relative to working directory
};
