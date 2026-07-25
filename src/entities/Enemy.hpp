#pragma once
#include <raylib.h>
#include "../data/EnemyDef.hpp"
#include "../behaviors/IMovementBehavior.hpp"

// Generalized enemy driven entirely by EnemyDef + injected IMovementBehavior.
// Ports legacy enemy.hpp/.cpp — no hardcoded speed, size, or behavior.
class Enemy {
public:
    Enemy(const EnemyDef& def, Texture2D texture, Vector2 position, IMovementBehavior* behavior);

    // Delegates position update to the injected behavior.
    void Update(Vector2 playerPos);

    // Draws at def.drawSize with given rotation angle.
    // Caller accumulates rotationAngle using def.rotationSpeed.
    void Draw(float rotationAngle) const;

    bool     isAlive;
    Vector2  position;
    Texture2D texture;   // swappable (frog/blob per legacy L141-150)
    EnemyDef def;        // value copy

private:
    IMovementBehavior* behavior;  // non-owning pointer; must outlive Enemy
};
