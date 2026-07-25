#include "Enemy.hpp"
#include "../core/DebugConfig.hpp"

Enemy::Enemy(const EnemyDef& def, Texture2D texture, Vector2 position, IMovementBehavior* behavior)
    : isAlive(false)          // starts dead; main.cpp spawn logic sets isAlive = true
    , position(position)
    , texture(texture)
    , def(def)
    , behavior(behavior)
{}

void Enemy::Update(Vector2 playerPos) {
    if (behavior) {
        behavior->Update(position, playerPos, def.speed);
    }
}

void Enemy::Draw(float rotationAngle) const {
    // Ports legacy enemy.cpp L11-28: draw at def.drawSize, centered on position
    float size = def.drawSize;
    Rectangle sourceRect = { 0, 0, (float)texture.width, (float)texture.height };
    Rectangle destRect   = { position.x, position.y, size, size };
    Vector2   origin     = { size / 2.0f, size / 2.0f };

    float angle = rotationAngle;
    if (angle >= 360.0f) angle -= 360.0f;

    DrawTexturePro(texture, sourceRect, destRect, origin, angle, WHITE);

    if constexpr (DebugConfig::SHOW_HITBOXES) {
        // contactRadius: the boundary that kills the player on touch
        // (hitRadius for bullet-enemy is larger but less useful to visualize)
        DrawCircleLines((int)position.x, (int)position.y, def.contactRadius, RED);
    }
}
