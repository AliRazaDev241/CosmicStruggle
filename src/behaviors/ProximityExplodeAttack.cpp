#include "ProximityExplodeAttack.hpp"
#include "../entities/Enemy.hpp"
#include <cmath>

void ProximityExplodeAttack::Update(Enemy& enemy, Vector2 playerPos, float dt, std::vector<Projectile>& projectiles) {
    float dx = playerPos.x - enemy.position.x;
    float dy = playerPos.y - enemy.position.y;
    float dist = sqrtf(dx*dx + dy*dy);
    
    // If within explosion radius (e.g. 80 pixels), explode and kill self
    if (dist < 80.0f) {
        enemy.isAlive = false;
        // In a fuller implementation, this could spawn an explosion effect or projectile.
        // For kamikaze with kill contact effect, the collision system in StandardMode 
        // will handle killing the player if they touch, but this guarantees it triggers 
        // even if they don't exactly touch the tiny contactRadius, acting as a small blast.
    }
}
