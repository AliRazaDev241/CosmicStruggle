#pragma once
#include <raylib.h>
#include <vector>
#include "../entities/Projectile.hpp"

// Forward declaration of Enemy so IAttackBehavior can receive it.
class Enemy;

class IAttackBehavior {
public:
    virtual ~IAttackBehavior() = default;

    // Called every frame. The behavior is responsible for checking cooldowns,
    // firing projectiles, etc.
    virtual void Update(Enemy& enemy, Vector2 playerPos, float dt, std::vector<Projectile>& projectiles) = 0;
};
