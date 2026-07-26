#include "Projectile.hpp"
#include "../core/Constants.hpp"
#include "../core/DebugConfig.hpp"
#include <cmath>

using namespace GameConstants;

Projectile::Projectile(Vector2 spawnPos, float angleDeg, const ProjectileDef& def)
    : position(spawnPos)
    , isAlive(true)
    , def(def)
    , angleDegrees(angleDeg)
{
    // Ports legacy bullet.cpp L15-17: velocity from angle × speed
    float rad = angleDeg * (PI / 180.0f);
    velocity.x = cosf(rad) * def.speed;
    velocity.y = sinf(rad) * def.speed;
}

void Projectile::Update(float tickSpeed) {
    // Ports legacy bullet.cpp L43-50: move, then kill if off-screen
    position.x += velocity.x * tickSpeed;
    position.y += velocity.y * tickSpeed;

    if (position.x > (float)SCREEN_WIDTH  || position.x < 0.0f ||
        position.y > (float)SCREEN_HEIGHT || position.y < 0.0f) {
        isAlive = false;
    }
}

void Projectile::Draw(Texture2D tex) const {
    // Ports legacy bullet.cpp L23-37:
    // base rect 16x16, scaled by def.drawScale, rotated to fire angle
    const float base = 16.0f;
    Rectangle sourceRect = { 0, 0, (float)tex.width, (float)tex.height };
    Rectangle destRect   = { position.x, position.y, base * def.drawScale, base * def.drawScale };
    Vector2   origin     = { (base * def.drawScale) / 2.0f, (base * def.drawScale) / 2.0f };
    DrawTexturePro(tex, sourceRect, destRect, origin, angleDegrees, WHITE);

#ifdef DEBUG_TOOLS_ENABLED
    if (DebugConfig::SHOW_HITBOXES) {
        DrawCircleLines((int)position.x, (int)position.y, def.hitRadius, YELLOW);
    }
#endif
}
