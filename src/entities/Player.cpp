#include "Player.hpp"
#include "../core/Constants.hpp"
#include "../core/DebugConfig.hpp"
#include <cmath>

using namespace GameConstants;

Player::Player(Vector2 startPos, const WeaponDef& weaponDef)
    : position(startPos)
    , velocity({ 0.0f, 0.0f })
    , rotationAngle(0.0f)
    , spinningLeft(true)   // matches legacy L50: bool spinningLeft = true
    , weapon(weaponDef)
{
    // Player body: 1-frame idle clip.
    // folder follows §4a convention; the placeholder script / real art goes here.
    // frameCount=1 → static sprite via the uniform Animator code path (per §4a).
    AnimationClip idleClip;
    idleClip.folder               = "assets/art/player/idle";
    idleClip.frameCount           = 1;
    idleClip.frameDurationSeconds = 1.0f;
    idleClip.loop                 = true;
    playerAnimator.SetState("idle", idleClip);
}

// ---- Always-active spin (legacy L226-232, outside any gameOver guard) ----

void Player::UpdateSpin(float tickSpeed) {
    if (spinningLeft)
        rotationAngle -= IDLE_SPIN_SPEED * tickSpeed;
    else
        rotationAngle += IDLE_SPIN_SPEED * tickSpeed;

    if (rotationAngle >= 360.0f) rotationAngle -= 360.0f;
}

// ---- Physics update + animator advance ----

void Player::Update(float dt, float tickSpeed, float difficultyMultiplier) {
    // Physics (frame-rate locked at 60 fps — matches legacy L300-302)
    velocity.y += BASE_GRAVITY * difficultyMultiplier * tickSpeed;
    position.x += velocity.x * tickSpeed;
    position.y += velocity.y * tickSpeed;

    // Advance animators
    playerAnimator.Update(dt);
    weapon.Update(dt);
}

// ---- Recoil on fire (legacy L167-191) ----

void Player::ApplyRecoil(Vector2 aimPos, float recoilForce, float fireSpinKick) {
    // Safe-box: push effective aim outside the margin band so outward recoil is
    // always achievable when near an edge (PRD §4 edge-assist).
    Vector2 effectiveAim = aimPos;
    if (effectiveAim.x < SAFE_BOX_MARGIN)
        effectiveAim.x = -SAFE_BOX_MARGIN;
    if (effectiveAim.x > (float)SCREEN_WIDTH - SAFE_BOX_MARGIN)
        effectiveAim.x = (float)SCREEN_WIDTH + SAFE_BOX_MARGIN;
    if (effectiveAim.y < SAFE_BOX_MARGIN)
        effectiveAim.y = -SAFE_BOX_MARGIN;
    if (effectiveAim.y > (float)SCREEN_HEIGHT - SAFE_BOX_MARGIN)
        effectiveAim.y = (float)SCREEN_HEIGHT + SAFE_BOX_MARGIN;

    // Recoil direction: player position minus effective aim.
    // Integer truncation replicates legacy L167-168.
    int   dx        = (int)position.x - (int)effectiveAim.x;
    int   dy        = (int)position.y - (int)effectiveAim.y;
    float magnitude = sqrtf((float)(dx * dx + dy * dy));
    if (magnitude > 0.0f) {
        velocity.x += (dx / magnitude) * recoilForce;
        velocity.y += (dy / magnitude) * recoilForce;
    }

    // Spin direction (legacy L184)
    spinningLeft = (effectiveAim.x > position.x);
    if (spinningLeft)
        rotationAngle -= fireSpinKick;
    else
        rotationAngle += fireSpinKick;

    // Trigger weapon fire animation
    weapon.Fire();
}

void Player::ApplyImpulse(Vector2 dir, float force) {
    float magnitude = sqrtf(dir.x * dir.x + dir.y * dir.y);
    if (magnitude > 0.0f) {
        velocity.x += (dir.x / magnitude) * force;
        velocity.y += (dir.y / magnitude) * force;
    }
}

// ---- Kill-box death check (legacy isDeadChecker L421-432) ----

bool Player::IsDead() const {
    return (position.x + PLAYER_SIZE > (float)SCREEN_WIDTH  ||
            position.x + PLAYER_SIZE < 0.0f                  ||
            position.y + PLAYER_SIZE > (float)SCREEN_HEIGHT  ||
            position.y + PLAYER_SIZE < 0.0f);
}

// ---- Draw ----

void Player::Draw(float angleToMouse) const {
    // Player body — drawn at the sprite's natural size (96×96 for midPlayer.png),
    // matching legacy L292-298 which used playerTexture.width × playerTexture.height.
    const float bodySize = 96.0f;
    Rectangle   bodyDest = { position.x, position.y, bodySize, bodySize };
    playerAnimator.Draw(bodyDest, rotationAngle, WHITE, "player/idle");

    // Weapon sprite — delegates entirely to Weapon::Draw.
    weapon.Draw(position, angleToMouse);

#ifdef DEBUG_TOOLS_ENABLED
    if (DebugConfig::SHOW_HITBOXES) {
        DrawCircleLines((int)position.x, (int)position.y, PLAYER_HIT_RADIUS, GREEN);
    }

    if (DebugConfig::SHOW_SAFE_BOX) {
        Color safeCol = { 0, 200, 255, 50 };
        DrawRectangle(0, 0, (int)SAFE_BOX_MARGIN, SCREEN_HEIGHT, safeCol);
        DrawRectangle(SCREEN_WIDTH - (int)SAFE_BOX_MARGIN, 0, (int)SAFE_BOX_MARGIN, SCREEN_HEIGHT, safeCol);
        DrawRectangle(0, 0, SCREEN_WIDTH, (int)SAFE_BOX_MARGIN, safeCol);
        DrawRectangle(0, SCREEN_HEIGHT - (int)SAFE_BOX_MARGIN, SCREEN_WIDTH, (int)SAFE_BOX_MARGIN, safeCol);
    }
#endif
}
