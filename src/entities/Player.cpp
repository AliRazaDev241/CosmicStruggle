#include "Player.hpp"
#include "../core/Constants.hpp"
#include "../core/DebugConfig.hpp"
#include <cmath>

using namespace GameConstants;

Player::Player(Vector2 startPos)
    : position(startPos)
    , velocity({ 0.0f, 0.0f })
    , rotationAngle(0.0f)
    , spinningLeft(true)   // matches legacy L50: bool spinningLeft = true
{}

// ---- Always-active spin (legacy L226-232, outside any gameOver guard) ----

void Player::UpdateSpin() {
    if (spinningLeft)
        rotationAngle -= IDLE_SPIN_SPEED;
    else
        rotationAngle += IDLE_SPIN_SPEED;

    if (rotationAngle >= 360.0f) rotationAngle -= 360.0f;
}

// ---- Physics update (legacy L300-302, inside !gameOver draw block) ----

void Player::Update(float difficultyMultiplier) {
    velocity.y += BASE_GRAVITY * difficultyMultiplier;
    position.x += velocity.x;
    position.y += velocity.y;
}

// ---- Recoil on fire (legacy L167-191) ----

void Player::ApplyRecoil(Vector2 aimPos, float recoilForce, float fireSpinKick) {
    // Safe-box: if aim lands within margin band of any screen edge, push effective
    // aim point further outside that edge so outward recoil is always achievable
    // (PRD §4 edge-assist). Margin stored in GameConstants::SAFE_BOX_MARGIN.
    Vector2 effectiveAim = aimPos;
    if (effectiveAim.x < SAFE_BOX_MARGIN)
        effectiveAim.x = -SAFE_BOX_MARGIN;
    if (effectiveAim.x > (float)SCREEN_WIDTH - SAFE_BOX_MARGIN)
        effectiveAim.x = (float)SCREEN_WIDTH + SAFE_BOX_MARGIN;
    if (effectiveAim.y < SAFE_BOX_MARGIN)
        effectiveAim.y = -SAFE_BOX_MARGIN;
    if (effectiveAim.y > (float)SCREEN_HEIGHT - SAFE_BOX_MARGIN)
        effectiveAim.y = (float)SCREEN_HEIGHT + SAFE_BOX_MARGIN;

    // Recoil direction: player position minus effective aim (away from click).
    // Integer truncation replicates legacy L167-168:
    //   int positionVectorX = playerX - GetMouseX();
    int dx = (int)position.x - (int)effectiveAim.x;
    int dy = (int)position.y - (int)effectiveAim.y;
    float magnitude = sqrtf((float)(dx * dx + dy * dy));
    if (magnitude > 0.0f) {
        velocity.x += (dx / magnitude) * recoilForce;
        velocity.y += (dy / magnitude) * recoilForce;
    }

    // Spin direction: legacy L184 spinningDirectionChecker compares GetMouseX() > int(playerX).
    // spinningLeft = true → counter-clockwise (subtract angle).
    spinningLeft = (effectiveAim.x > position.x);
    if (spinningLeft)
        rotationAngle -= fireSpinKick;
    else
        rotationAngle += fireSpinKick;
}

// ---- Kill-box death check (legacy isDeadChecker L421-432) ----

bool Player::IsDead() const {
    // Triggers the instant playerX + PLAYER_SIZE crosses a screen edge —
    // NOT once fully off-screen. Exact match of legacy conditions.
    return (position.x + PLAYER_SIZE > (float)SCREEN_WIDTH  ||
            position.x + PLAYER_SIZE < 0.0f                  ||
            position.y + PLAYER_SIZE > (float)SCREEN_HEIGHT  ||
            position.y + PLAYER_SIZE < 0.0f);
}

// ---- Draw (legacy L291-298 player, L327-344 weapon) ----

void Player::Draw(Texture2D playerTex, Texture2D revolverTex, Texture2D shotgunTex,
                  float angleToMouse, bool isShotgunActive) const {
    // Player sprite — centered on position, rotated (legacy L292-298)
    Vector2 pOrigin = { playerTex.width / 2.0f, playerTex.height / 2.0f };
    DrawTexturePro(
        playerTex,
        Rectangle{ 0, 0, (float)playerTex.width, (float)playerTex.height },
        Rectangle{ position.x, position.y, (float)playerTex.width, (float)playerTex.height },
        pOrigin,
        rotationAngle,
        WHITE
    );

    // Weapon sprite — rotates toward aim angle (legacy L327-344)
    if (!isShotgunActive) {
        // Revolver: scaled to 80%/90%, origin offset matches legacy L318
        Vector2 wOrigin = { revolverTex.width / 2.0f - 26, revolverTex.height / 2.0f - 13 };
        DrawTexturePro(
            revolverTex,
            Rectangle{ 0, 0, (float)revolverTex.width, (float)revolverTex.height },
            Rectangle{ position.x, position.y, revolverTex.width * 0.8f, revolverTex.height * 0.9f },
            wOrigin, angleToMouse, WHITE
        );
    } else {
        // Shotgun: scaled to 150%, origin offset matches legacy L319
        Vector2 wOrigin = { shotgunTex.width / 2.0f - 24, shotgunTex.height / 2.0f - 5 };
        DrawTexturePro(
            shotgunTex,
            Rectangle{ 0, 0, (float)shotgunTex.width, (float)shotgunTex.height },
            Rectangle{ position.x, position.y, shotgunTex.width * 1.5f, shotgunTex.height * 1.5f },
            wOrigin, angleToMouse, WHITE
        );
    }

    if constexpr (DebugConfig::SHOW_HITBOXES) {
        DrawCircleLines((int)position.x, (int)position.y, PLAYER_HIT_RADIUS, GREEN);
    }

    if constexpr (DebugConfig::SHOW_SAFE_BOX) {
        Color safeCol = { 0, 200, 255, 50 };
        DrawRectangle(0, 0, (int)SAFE_BOX_MARGIN, SCREEN_HEIGHT, safeCol);
        DrawRectangle(SCREEN_WIDTH - (int)SAFE_BOX_MARGIN, 0, (int)SAFE_BOX_MARGIN, SCREEN_HEIGHT, safeCol);
        DrawRectangle(0, 0, SCREEN_WIDTH, (int)SAFE_BOX_MARGIN, safeCol);
        DrawRectangle(0, SCREEN_HEIGHT - (int)SAFE_BOX_MARGIN, SCREEN_WIDTH, (int)SAFE_BOX_MARGIN, safeCol);
    }
}
