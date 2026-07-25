#include <raylib.h>
#include <nlohmann/json.hpp>

#include "core/Constants.hpp"
#include "core/DebugConfig.hpp"
#include "platform/MouseKeyboardInput.hpp"
#include "data/WeaponDef.hpp"
#include "data/ProjectileDef.hpp"
#include "data/EnemyDef.hpp"
#include "entities/Player.hpp"
#include "entities/Projectile.hpp"
#include "entities/Enemy.hpp"
#include "behaviors/ChaseBehavior.hpp"
#include "systems/CollisionSystem.hpp"

#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cmath>

using json = nlohmann::json;
using namespace GameConstants;

// ---- JSON loaders (Phase 3 DataRegistry will own this; Phase 1 keeps it here) ----

static WeaponDef LoadWeaponDef(const std::string& path) {
    std::ifstream f(path);
    json j = json::parse(f);
    return WeaponDef{
        j["id"].get<std::string>(),
        j["recoilForce"].get<float>(),
        j["fireSpinKick"].get<float>(),
        j["projectileId"].get<std::string>(),
        j["soundFile"].get<std::string>()
    };
}

static ProjectileDef LoadProjectileDef(const std::string& path) {
    std::ifstream f(path);
    json j = json::parse(f);
    return ProjectileDef{
        j["id"].get<std::string>(),
        j["speed"].get<float>(),
        j["drawScale"].get<float>(),
        j["hitRadius"].get<float>(),
        j["destructible"].get<bool>()
    };
}

static EnemyDef LoadEnemyDef(const std::string& path) {
    std::ifstream f(path);
    json j = json::parse(f);
    return EnemyDef{
        j["id"].get<std::string>(),
        j["health"].get<int>(),
        j["speed"].get<float>(),
        j["drawSize"].get<float>(),
        j["hitRadius"].get<float>(),
        j["contactRadius"].get<float>(),
        j["contactDamage"].get<int>(),
        j["rotationSpeed"].get<float>(),
        j["movementBehavior"].get<std::string>()
    };
}

// Angle from 'from' to 'to', in degrees. Ports legacy angleToMouseCalculator.
static float AngleToPoint(Vector2 from, Vector2 to) {
    return atan2f(to.y - from.y, to.x - from.x) * (180.0f / PI);
}

// Ports legacy GenerateOffScreenPosition: left/right/top only — bottom never spawns.
// srand(time(0)) re-seeded every call, replicating legacy L138 (intentional bug preserved).
static Vector2 GenerateOffScreenPosition() {
    srand((unsigned int)time(0));
    int side = rand() % 3;
    switch (side) {
        case 0: return { -50.0f,                        (float)(rand() % SCREEN_HEIGHT) };
        case 1: return { (float)(SCREEN_WIDTH + 50),    (float)(rand() % SCREEN_HEIGHT) };
        case 2: return { (float)(rand() % SCREEN_WIDTH), -50.0f                         };
    }
    return { -50.0f, 0.0f };
}

// ---- Main ----

int main(void) {
    InitAudioDevice();
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Cosmic Struggle");

    Image icon = LoadImage("assets/art/icon.png");
    SetWindowIcon(icon);
    UnloadImage(icon);

    SetTargetFPS(60);

    // --- Sounds (volumes match legacy exactly) ---
    Sound bgMusic        = LoadSound("assets/audio/music/bgMusic.wav");   SetSoundVolume(bgMusic,        0.45f);
    Sound deathSound     = LoadSound("assets/audio/sfx/deathSound.wav");  SetSoundVolume(deathSound,     0.6f);
    Sound shotgunSound   = LoadSound("assets/audio/sfx/shotgun.wav");     SetSoundVolume(shotgunSound,   0.25f);
    Sound revolverSound  = LoadSound("assets/audio/sfx/revolver.wav");    SetSoundVolume(revolverSound,  0.35f);
    Sound enemyDeathSnd  = LoadSound("assets/audio/sfx/enemyDeath.wav");  SetSoundVolume(enemyDeathSnd,  0.4f);
    Sound playerDeathSnd = LoadSound("assets/audio/sfx/playerDeath.wav"); SetSoundVolume(playerDeathSnd, 0.8f);

    // --- Textures ---
    Texture2D backgroundTex = LoadTexture("assets/art/background.png");
    Texture2D playerTex     = LoadTexture("assets/art/player/midPlayer.png");
    Texture2D revolverTex   = LoadTexture("assets/art/weapons/pistol.png");
    Texture2D shotgunTex    = LoadTexture("assets/art/weapons/shotgun.png");
    Texture2D bulletTex     = LoadTexture("assets/art/projectiles/pistol_bullet.png");
    Texture2D frogTex       = LoadTexture("assets/art/enemies/frog/frog_idle.png");
    Texture2D blobTex       = LoadTexture("assets/art/enemies/frog/blob_idle.png");

    // --- Load defs from JSON (Phase 3 DataRegistry will centralise this) ---
    WeaponDef    pistolDef  = LoadWeaponDef("data/weapons/pistol.json");
    WeaponDef    shotgunDef = LoadWeaponDef("data/weapons/shotgun_recoil.json");
    ProjectileDef bulletDef = LoadProjectileDef("data/projectiles/pistol_bullet.json");
    EnemyDef      frogDef   = LoadEnemyDef("data/enemies/frog.json");

    // --- Game objects ---
    MouseKeyboardInput input;
    ChaseBehavior      chaseBehavior;

    Player player({ (float)SCREEN_WIDTH / 2.0f, (float)SCREEN_HEIGHT / 2.0f - 120.0f });

    Texture2D enemyTexPool[2] = { frogTex, blobTex };
    Enemy enemy(frogDef, frogTex, { 50.0f, 50.0f }, &chaseBehavior);

    std::vector<Projectile> projectiles;
    bool revolverShot    = false; // sticky after first left-click — matches legacy L55/L159/L194
    bool isShotgunActive = false; // which weapon sprite to show
    bool gameOver        = false;
    bool isDead          = false;
    float alpha          = 0.0f;
    const float fadeSpeed = 3.0f; // matches legacy L97
    float enemyRotAngle  = 0.0f;
    int killCount        = 0;

    Color darkRed = { 149,   9,   9, 255 };

    Color black   = {   0,   0,   0, 255 };

    // ---- Game loop ----
    while (!WindowShouldClose()) {

        // -- Restart (legacy L118-130) --
        // NOTE: projectiles, revolverShot, isShotgunActive, spinningLeft intentionally NOT reset
        if (gameOver && IsKeyPressed(KEY_R)) {
            gameOver             = false;
            isDead               = false;
            enemy.isAlive        = false;
            killCount            = 0;
            player.position      = { (float)SCREEN_WIDTH / 2.0f, (float)SCREEN_HEIGHT / 2.0f - 120.0f };
            player.velocity      = { 0.0f, 0.0f };
            player.rotationAngle = 0.0f;
            alpha                = 0.0f;
            StopSound(deathSound);
        }

        // -- Enemy spawn (legacy L133-152) --
        if (!enemy.isAlive) {
            enemy.position = GenerateOffScreenPosition();
            enemy.texture  = enemyTexPool[rand() % 2];
            enemy.isAlive  = true;
        }

        // -- Input / fire (only when !gameOver — legacy L155-224) --
        if (!gameOver) {
            Vector2 aimPos       = input.GetAimPosition();
            float   angleToMouse = AngleToPoint(player.position, aimPos);

            if (input.IsPrimaryFirePressed()) {
                isShotgunActive = false;
                revolverShot    = true;
                // Spawn bullet at player+10,+10 — matches legacy L162
                projectiles.emplace_back(
                    Vector2{ player.position.x + 10.0f, player.position.y + 10.0f },
                    angleToMouse,
                    bulletDef
                );
                player.ApplyRecoil(aimPos, pistolDef.recoilForce, pistolDef.fireSpinKick);
                PlaySound(revolverSound);
            }

            if (input.IsSecondaryFirePressed()) {
                isShotgunActive = true;
                // Recoil + sound only, no bullet — matches legacy L198-222
                player.ApplyRecoil(aimPos, shotgunDef.recoilForce, shotgunDef.fireSpinKick);
                PlaySound(shotgunSound);
            }
        }

        // -- Idle spin ALWAYS runs (even during game over — legacy L226-232 outside all guards) --
        player.UpdateSpin();

        // -- Enemy update ALWAYS runs if alive (legacy L237-239 outside gameOver guard) --
        if (enemy.isAlive) {
            enemy.Update(player.position);
        }

        // ---- Draw ----
        BeginDrawing();

            ClearBackground(WHITE);
            DrawTexture(backgroundTex, 0, 0, WHITE);

            if constexpr (DebugConfig::SHOW_FPS) {
                DrawFPS(15, 15);
            }

            // Kill count — shown during game over too (fadedRed version drawn again below)
            std::string killCountText = "Kills: " + std::to_string(killCount);
            DrawText(killCountText.c_str(), SCREEN_WIDTH - 200, 50, 35, WHITE);

            // Death screen overlay (legacy L252-258) — alpha fades in at +3/frame
            if (gameOver) {
                alpha += fadeSpeed;
                if (alpha > 255.0f) alpha = 255.0f;
                Color fadedBlack = Fade(black,   alpha / 255.0f);
                Color fadedRed   = Fade(darkRed, alpha / 255.0f);
                DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, fadedBlack);
                DrawText("You Died",          SCREEN_WIDTH / 2 - 200, SCREEN_HEIGHT / 2 - 80,  100, fadedRed);
                DrawText("Git Gud",           SCREEN_WIDTH / 2 - 60,  SCREEN_HEIGHT / 2 + 80,  35,  fadedRed);
                DrawText("Press R to Retry",  SCREEN_WIDTH / 2 - 105, SCREEN_HEIGHT / 2 + 180, 25,  fadedRed);
                DrawText(killCountText.c_str(), SCREEN_WIDTH - 200,    50,                      35,  fadedRed);
            }

            // Projectile loop (legacy L261-283)
            // Only processed when revolverShot && !gameOver — matches legacy L264
            for (int i = (int)projectiles.size() - 1; i >= 0; i--) {
                Projectile& proj = projectiles[i];

                if (proj.isAlive && !gameOver && revolverShot) {
                    proj.Draw(bulletTex);
                    proj.Update();

                    // Bullet-enemy collision: bullet radius=8, enemy hitRadius=64 (legacy L267)
                    if (enemy.isAlive &&
                        CollisionSystem::CheckCircles(proj.position, bulletDef.hitRadius,
                                                      enemy.position, frogDef.hitRadius)) {
                        projectiles.erase(projectiles.begin() + i);
                        killCount++;
                        enemy.isAlive = false;
                        PlaySound(enemyDeathSnd);
                        continue;
                    }
                } else if (!proj.isAlive) {
                    projectiles.erase(projectiles.begin() + i);
                }
            }

            // -- Player, enemy, physics, death check (legacy L285-364, only when !gameOver) --
            if (!gameOver) {
                // Draw enemy before incrementing its rotation (legacy L288 then L321)
                if (enemy.isAlive) {
                    enemy.Draw(enemyRotAngle);
                }
                enemyRotAngle += frogDef.rotationSpeed; // increments even if enemy dead — matches legacy L321

                Vector2 aimPos       = input.GetAimPosition();
                float   angleToMouse = AngleToPoint(player.position, aimPos);

                player.Draw(playerTex, revolverTex, shotgunTex, angleToMouse, isShotgunActive);

                // Gravity + position integration (legacy L300-302, inside !gameOver block)
                player.Update(1.0f);

                // Music loop via poll — matches legacy L304-306 (NOT a loop flag)
                if (!IsSoundPlaying(bgMusic)) {
                    PlaySound(bgMusic);
                }

                // Kill border is intentionally not drawn — death boundary is invisible in the final game.

                // Death checks (legacy L353-362)
                // kill-box: exact isDeadChecker conditions (playerX+PLAYER_SIZE > screenWidth etc.)
                bool borderDeath  = player.IsDead();
                // player-enemy: player radius=PLAYER_HIT_RADIUS=15, enemy contactRadius=32
                bool enemyContact = enemy.isAlive &&
                    CollisionSystem::CheckCircles(player.position, PLAYER_HIT_RADIUS,
                                                  enemy.position,  frogDef.contactRadius);

                if (borderDeath || enemyContact) {
                    if (enemyContact) {
                        PlaySound(playerDeathSnd); // only on enemy contact; border death is silent
                    }
                    gameOver = true;
                } else {
                    gameOver = false;
                }

            } else if (!isDead) {
                // First frame of death (legacy L310-313): stop music, play death sound
                isDead = true;
                StopSound(bgMusic);
                PlaySound(deathSound);
            }

        EndDrawing();
    }

    // ---- Unload (legacy L376-391) ----
    UnloadTexture(backgroundTex);
    UnloadTexture(playerTex);
    UnloadTexture(revolverTex);
    UnloadTexture(shotgunTex);
    UnloadTexture(bulletTex);
    UnloadTexture(frogTex);
    UnloadTexture(blobTex);

    UnloadSound(bgMusic);
    UnloadSound(revolverSound);
    UnloadSound(shotgunSound);
    UnloadSound(deathSound);
    UnloadSound(enemyDeathSnd);
    UnloadSound(playerDeathSnd);
    CloseAudioDevice();

    CloseWindow();
    return 0;
}
