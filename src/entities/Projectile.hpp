#pragma once
#include <raylib.h>
#include "../data/ProjectileDef.hpp"

// Generalized projectile driven entirely by ProjectileDef — no hardcoded values.
// Ports legacy bullet.hpp/.cpp behavior exactly.
class Projectile {
public:
    Projectile(Vector2 spawnPos, float angleDegrees, const ProjectileDef& def);

    // Moves bullet forward based on def.speed, kills if off-screen.
    void Update(float tickSpeed);

    // Draws using def.drawScale on the base 16x16 rect, rotated to fire angle.
    void Draw(Texture2D tex) const;

    Vector2      position;
    bool         isAlive;
    bool         isEnemy = false; // true if spawned by an enemy
    ProjectileDef def;   // value copy — safe inside std::vector

private:
    Vector2 velocity;
    float   angleDegrees;  // stored for draw rotation
};
