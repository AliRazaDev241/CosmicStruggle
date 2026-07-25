#pragma once
#include <raylib.h>

// Ports legacy main.cpp player state and all player-specific logic.
// Player never reaches into scenes/gamemodes — receives everything as arguments.
class Player {
public:
    explicit Player(Vector2 startPos);

    // Always called every frame (even during game over) — matches legacy L226-232.
    // Applies IDLE_SPIN_SPEED to rotationAngle.
    void UpdateSpin();

    // Called only when !gameOver — matches legacy L300-302 inside the !gameOver draw block.
    // Applies BASE_GRAVITY * difficultyMultiplier to velocityY, then integrates position.
    // difficultyMultiplier defaults to 1.0f (no difficulty system yet — Phase 5).
    void Update(float difficultyMultiplier = 1.0f);

    // Called on a fire event. Applies safe-box clamping, computes recoil impulse,
    // updates spin direction and applies fireSpinKick.
    // aimPos comes from IInputProvider — never calls raylib input directly.
    void ApplyRecoil(Vector2 aimPos, float recoilForce, float fireSpinKick);

    // Returns true when the bounding-box edge crosses the screen boundary.
    // Exact match of legacy isDeadChecker: playerX+PLAYER_SIZE > SCREEN_WIDTH, etc.
    bool IsDead() const;

    // Draws player sprite + weapon sprite.
    // angleToMouse is in degrees, pre-computed by caller from IInputProvider::GetAimPosition().
    void Draw(Texture2D playerTex, Texture2D revolverTex, Texture2D shotgunTex,
              float angleToMouse, bool isShotgunActive) const;

    Vector2 position;
    Vector2 velocity;
    float   rotationAngle;
    bool    spinningLeft;  // true = counter-clockwise (subtract from angle); starts true per legacy L50
};
