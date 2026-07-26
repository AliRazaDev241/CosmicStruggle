#pragma once
#include <raylib.h>
#include "Weapon.hpp"
#include "../systems/Animator.hpp"
#include "../data/WeaponDef.hpp"

// Ports legacy main.cpp player state and all player-specific logic.
// Player never reaches into scenes/gamemodes — receives everything as arguments.
//
// Player owns:
//   - playerAnimator: body sprite animation ("idle"; real frames Phase 4 art pass)
//   - weapon:         active weapon with its own Animator (idle/fire states)
class Player {
public:
    Player(Vector2 startPos, const WeaponDef& weaponDef);

    // Always called every frame (even during game over) — matches legacy L226-232.
    // Applies IDLE_SPIN_SPEED to rotationAngle.
    void UpdateSpin();

    // Applies constant rotation frame-by-frame.
    void UpdateSpin(float tickSpeed);

    // Applies gravity, moves position by velocity, advances animators.
    void Update(float dt, float tickSpeed, float difficultyMultiplier = 1.0f);

    // Applies a velocity impulse (used for knockback).
    void ApplyImpulse(Vector2 dir, float force);

    // Called on a fire event. Applies safe-box clamping, computes recoil impulse,
    // updates spin direction and applies fireSpinKick, and signals weapon.Fire().
    // aimPos comes from IInputProvider — never calls raylib input directly.
    void ApplyRecoil(Vector2 aimPos, float recoilForce, float fireSpinKick);

    // Returns true when the bounding-box edge crosses the screen boundary.
    // Exact match of legacy isDeadChecker: playerX+PLAYER_SIZE > SCREEN_WIDTH, etc.
    bool IsDead() const;

    // Draws player body (via playerAnimator) + weapon (via weapon.Draw).
    // angleToMouse is in degrees, pre-computed by caller from IInputProvider::GetAimPosition().
    void Draw(float angleToMouse) const;

    Vector2 position;
    Vector2 velocity;
    float   rotationAngle;
    bool    spinningLeft; // true = counter-clockwise; starts true per legacy L50

    Weapon weapon; // public so main.cpp can call weapon.Reset() on restart

private:
    Animator playerAnimator; // body animation; "idle" = 1-frame static sprite for now
};
