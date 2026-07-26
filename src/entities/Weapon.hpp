#pragma once
#include <raylib.h>
#include <string>
#include "../data/WeaponDef.hpp"
#include "../systems/Animator.hpp"

// Owns the visual and animation state for one weapon.
// Phase 1 scope: drives animator for idle/fire states only.
// Projectile spawning and recoil application remain in main.cpp for now
// (those require DataRegistry which is Phase 3).
//
// Lifetime rule: Weapon is constructed from a WeaponDef value copy,
// so callers do not need to keep the original WeaponDef alive.
class Weapon {
public:
    explicit Weapon(const WeaponDef& def);

    // Non-copyable (Animator owns Texture2D resources).
    Weapon(const Weapon&)            = delete;
    Weapon& operator=(const Weapon&) = delete;

    // Movable.
    Weapon(Weapon&&)            = default;
    Weapon& operator=(Weapon&&) = default;

    // Advance animator; auto-returns to "idle" when non-looping "fire" clip ends.
    void Update(float dt);

    // Transition animator to "fire" state. No-op if no "fire" clip is defined.
    // Call at the same site that applies recoil / plays the fire sound.
    void Fire();

    // Return animator to "idle". Call during player restart / game-over reset.
    void Reset();

    // Draw weapon sprite centered on playerPos, rotated to aim angle.
    // Uses the Animator's current frame; draws fallback rect if frame is missing.
    void Draw(Vector2 playerPos, float angleToMouse) const;

    WeaponDef def; // value copy — safe to read from outside (recoilForce, soundFile, etc.)

private:
    Animator    animator;
    std::string activeState;
};
