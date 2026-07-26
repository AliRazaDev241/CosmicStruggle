#pragma once
#include <string>

// Mirrors one entry in the "animations" block of an entity def JSON.
// Pure data — no raylib dependency.
// Included by both def structs (EnemyDef, WeaponDef) and Animator.
struct AnimationClip {
    std::string folder;                  // e.g. "assets/art/enemies/frog/idle"
    int         frameCount           = 1;
    float       frameDurationSeconds = 1.0f;
    bool        loop                 = true;
};
