#pragma once
#include <raylib.h>
#include "../data/EnemyDef.hpp"
#include "../behaviors/IMovementBehavior.hpp"
#include "../systems/Animator.hpp"

// Generalized enemy driven entirely by EnemyDef + injected IMovementBehavior.
// Owns an Animator — no raw Texture2D; all frame loading goes through the Animator.
//
// Respawn rule: the ONLY way to re-enable a dead enemy is Respawn(pos).
// Never set isAlive = true directly — doing so leaves the Animator in its last
// state (e.g. mid-death clip). Respawn() resets it unconditionally.
class Enemy {
public:
    Enemy(const EnemyDef& def, Vector2 position, IMovementBehavior* behavior);

    // Re-enable this enemy at a new position, resetting the Animator to idle.
    // Call this instead of setting isAlive = true directly.
    void Respawn(Vector2 pos);

    // Advances position via behavior + animator via dt.
    void Update(Vector2 playerPos, float dt, float tickSpeed);

    // Draws current animation frame at def.drawSize, rotated by rotationAngle.
    void Draw(float rotationAngle) const;

    bool     isAlive;
    int      currentHealth; // runtime; reset to def.health on Respawn()
    Vector2  position;
    float    rotationAngle = 0.0f; // cosmetic spin, advanced by SpawnSystem per frame
    EnemyDef def; // value copy

private:
    IMovementBehavior* behavior; // non-owning; must outlive Enemy
    Animator           animator;
};
