#include "Enemy.hpp"
#include "../core/DebugConfig.hpp"

// ---- Construction ----

Enemy::Enemy(const EnemyDef& def, Vector2 position, IMovementBehavior* behavior, IAttackBehavior* attackBehavior)
    : isAlive(false) // starts dead; caller must call Respawn() to activate
    , currentHealth(def.health)
    , position(position)
    , def(def)
    , behavior(behavior)
    , attackBehavior(attackBehavior)
    , movementState({0.0f, 0.0f})
    , attackCooldown(0.0f)
{
    // If the def has an "idle" clip, prime the animator now.
    // Respawn() will call SetState again (resetting to frame 0), so this is just
    // a safe initial state — it ensures the Animator is never completely unset.
    if (this->def.animations.count("idle")) {
        animator.SetState("idle", this->def.animations.at("idle"));
    }
}

// ---- Respawn ----

void Enemy::Respawn(Vector2 pos) {
    position      = pos;
    isAlive       = true;
    currentHealth = def.health; // reset HP so a previously-killed enemy starts fresh
    rotationAngle = 0.0f;       // reset cosmetic spin
    movementState = {0.0f, 0.0f};
    attackCooldown = 0.0f;
    // Always reset animator to idle from frame 0 — never resume a prior state.
    if (def.animations.count("idle")) {
        animator.SetState("idle", def.animations.at("idle"));
    }
}

// ---- Update ----

void Enemy::Update(Vector2 playerPos, float dt, float tickSpeed, std::vector<Projectile>& projectiles) {
    animator.Update(dt);
    if (behavior) {
        behavior->Update(position, playerPos, def.speed, tickSpeed, movementState);
    }
    if (attackBehavior) {
        attackBehavior->Update(*this, playerPos, dt, projectiles);
    }
}

// ---- Draw ----

void Enemy::Draw(float rotationAngle) const {
    // Ports legacy enemy.cpp L11-28: draw at def.drawSize, centered on position.
    float     size = def.drawSize;
    Rectangle dest = { position.x, position.y, size, size };

    // Fallback label: "id/state" — maps directly to the frame folder path.
    std::string state = animator.ActiveState().empty() ? "idle" : animator.ActiveState();
    std::string label = def.id + "/" + state;

    animator.Draw(dest, rotationAngle, WHITE, label);

#ifdef DEBUG_TOOLS_ENABLED
    if (DebugConfig::SHOW_HITBOXES) {
        DrawCircleLines((int)position.x, (int)position.y, def.contactRadius, RED);
    }
#endif
}
