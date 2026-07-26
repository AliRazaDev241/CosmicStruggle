#pragma once
#include "IAttackBehavior.hpp"

// Explodes instantly when near the player.
class ProximityExplodeAttack : public IAttackBehavior {
public:
    void Update(Enemy& enemy, Vector2 playerPos, float dt, std::vector<Projectile>& projectiles) override;
};
