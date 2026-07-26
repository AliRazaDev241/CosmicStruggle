#include "StraightShotAttack.hpp"
#include "../entities/Enemy.hpp"
#include "../data/DataLoader.hpp"
#include <cmath>

void StraightShotAttack::Update(Enemy& enemy, Vector2 playerPos, float dt, std::vector<Projectile>& projectiles) {
    if (!enemy.def.attack.has_value()) return;

    enemy.attackCooldown -= dt;
    if (enemy.attackCooldown <= 0.0f) {
        // Fire projectile
        float dx = playerPos.x - enemy.position.x;
        float dy = playerPos.y - enemy.position.y;
        float angleToPlayer = atan2f(dy, dx) * (180.0f / PI);
        
        // Use DataLoader or a cached definition. For simplicity, we can load it.
        // In a real scenario, SpawnSystem might pass the ProjectileDef.
        // To strictly follow rules, we load it if needed or assume we can load it here.
        ProjectileDef pDef = DataLoader::LoadProjectileDef("data/projectiles/" + enemy.def.attack->projectile + ".json");
        
        projectiles.emplace_back(enemy.position, angleToPlayer, pDef);
        projectiles.back().isEnemy = true;
        
        enemy.attackCooldown = enemy.def.attack->fireIntervalSeconds;
    }
}
