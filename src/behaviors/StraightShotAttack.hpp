#pragma once
#include "IAttackBehavior.hpp"

// Fires a projectile directly at the player.
class StraightShotAttack : public IAttackBehavior {
public:
    void Update(Enemy& enemy, Vector2 playerPos, float dt, std::vector<Projectile>& projectiles) override;
};
