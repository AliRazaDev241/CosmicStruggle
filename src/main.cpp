#include <raylib.h>
#include <nlohmann/json.hpp>

#include "core/Constants.hpp"
#include "core/DebugConfig.hpp"
#include "platform/MouseKeyboardInput.hpp"
#include "data/WeaponDef.hpp"
#include "data/ProjectileDef.hpp"
#include "data/EnemyDef.hpp"
#include "data/AnimationClip.hpp"
#include "entities/Player.hpp"
#include "entities/Projectile.hpp"
#include "entities/Enemy.hpp"
#include "behaviors/ChaseBehavior.hpp"
#include "systems/CollisionSystem.hpp"
#include "audio/AudioManager.hpp"

#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cmath>

using json = nlohmann::json;
using namespace GameConstants;

// ---- JSON helpers ----

// Parses an "animations" JSON object into a map of AnimationClips.
static std::unordered_map<std::string, AnimationClip> ParseAnimations(const json& j) {
    std::unordered_map<std::string, AnimationClip> clips;
    if (!j.contains("animations")) return clips;
    for (auto& [key, val] : j["animations"].items()) {
        AnimationClip clip;
        clip.folder               = val["folder"].get<std::string>();
        clip.frameCount           = val["frameCount"].get<int>();
        clip.frameDurationSeconds = val["frameDurationSeconds"].get<float>();
        clip.loop                 = val["loop"].get<bool>();
        clips[key]                = clip;
    }
    return clips;
}

static WeaponDef LoadWeaponDef(const std::string& path) {
    std::ifstream f(path);
    json j = json::parse(f);
    WeaponDef def;
    def.id            = j["id"].get<std::string>();
    def.recoilForce   = j["recoilForce"].get<float>();
    def.fireSpinKick  = j["fireSpinKick"].get<float>();
    def.projectileId  = j["projectileId"].get<std::string>();
    def.soundFile     = j["soundFile"].get<std::string>();
    def.animations    = ParseAnimations(j);
    return def;
}

static ProjectileDef LoadProjectileDef(const std::string& path) {
    std::ifstream f(path);
    json j = json::parse(f);
    ProjectileDef def;
    def.id           = j["id"].get<std::string>();
    def.speed        = j["speed"].get<float>();
    def.drawScale    = j["drawScale"].get<float>();
    def.hitRadius    = j["hitRadius"].get<float>();
    def.destructible = j["destructible"].get<bool>();
    def.damage       = j.value("damage", 1); // default 1 if field absent (safe fallback)
    return def;
}

static EnemyDef LoadEnemyDef(const std::string& path) {
    std::ifstream f(path);
    json j = json::parse(f);
    EnemyDef def;
    def.id               = j["id"].get<std::string>();
    def.health           = j["health"].get<int>();
    def.speed            = j["speed"].get<float>();
    def.drawSize         = j["drawSize"].get<float>();
    def.hitRadius        = j["hitRadius"].get<float>();
    def.contactRadius    = j["contactRadius"].get<float>();
    def.contactDamage    = j["contactDamage"].get<int>();
    def.rotationSpeed    = j["rotationSpeed"].get<float>();
    def.movementBehavior = j["movementBehavior"].get<std::string>();
    def.animations       = ParseAnimations(j);
    return def;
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
        case 0: return { -50.0f,                         (float)(rand() % SCREEN_HEIGHT) };
        case 1: return { (float)(SCREEN_WIDTH + 50),     (float)(rand() % SCREEN_HEIGHT) };
        case 2: return { (float)(rand() % SCREEN_WIDTH),  -50.0f                         };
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

    // Background texture (world/background asset loading deferred to Phase 3 — kept here
    // only because it's an existing unconditional load, not a new feature).
    Texture2D backgroundTex = LoadTexture("assets/art/background.png");

    // Bullet texture (Projectile still uses a direct texture — Animator is for entities only)
    Texture2D bulletTex = LoadTexture("assets/art/projectiles/pistol_bullet.png");

    // --- Load defs from JSON ---
    WeaponDef    pistolDef   = LoadWeaponDef("data/weapons/pistol.json");
    WeaponDef    shotgunDef  = LoadWeaponDef("data/weapons/shotgun_recoil.json");
    ProjectileDef bulletDef  = LoadProjectileDef("data/projectiles/pistol_bullet.json");
    EnemyDef      frogDef    = LoadEnemyDef("data/enemies/frog.json");
    EnemyDef      blobDef    = LoadEnemyDef("data/enemies/blob.json");

    // --- Game objects ---
    MouseKeyboardInput input;
    ChaseBehavior      chaseBehavior;

    Player player({ (float)SCREEN_WIDTH / 2.0f, (float)SCREEN_HEIGHT / 2.0f - 120.0f },
                  pistolDef);

    // Two enemy instances — each owns its own Animator seeded from its def.
    // Only one is active at a time (activeEnemy pointer); Respawn() is the only
    // valid path to re-enable an enemy — see Enemy.hpp for the rationale.
    Enemy  frogEnemy(frogDef, { 50.0f, 50.0f }, &chaseBehavior);
    Enemy  blobEnemy(blobDef, { 50.0f, 50.0f }, &chaseBehavior);
    Enemy* activeEnemy = nullptr;

    std::vector<Projectile> projectiles;
    bool  revolverShot    = false; // sticky after first left-click — matches legacy L55/L159/L194
    bool  gameOver        = false;
    bool  isDead          = false;
    float alpha           = 0.0f;
    const float fadeSpeed = 3.0f;  // matches legacy L97
    float enemyRotAngle   = 0.0f;
    int   killCount       = 0;

    Color darkRed = { 149,   9,   9, 255 };
    Color black   = {   0,   0,   0, 255 };

    // ---- Game loop ----
    while (!WindowShouldClose()) {

        float dt = GetFrameTime();

        // -- Restart (legacy L118-130) --
        // NOTE: projectiles, revolverShot intentionally NOT reset (matches legacy)
        if (gameOver && IsKeyPressed(KEY_R)) {
            gameOver             = false;
            isDead               = false;
            killCount            = 0;
            player.position      = { (float)SCREEN_WIDTH / 2.0f, (float)SCREEN_HEIGHT / 2.0f - 120.0f };
            player.velocity      = { 0.0f, 0.0f };
            player.rotationAngle = 0.0f;
            alpha                = 0.0f;
            StopSound(deathSound);
            // Kill both enemy instances cleanly (no Respawn — they're going dead, not alive)
            frogEnemy.isAlive = false;
            blobEnemy.isAlive = false;
            activeEnemy       = nullptr;
            // Reset weapon animator to idle so a mid-fire clip doesn't resume after restart
            player.weapon.Reset();
        }

        // -- Enemy spawn (legacy L133-152) --
        // Use Respawn() — never set isAlive directly — so the Animator always resets to idle.
        if (activeEnemy == nullptr || !activeEnemy->isAlive) {
            activeEnemy = (rand() % 2 == 0) ? &frogEnemy : &blobEnemy;
            activeEnemy->Respawn(GenerateOffScreenPosition());
        }

        // -- Input / fire (only when !gameOver — legacy L155-224) --
        if (!gameOver) {
            Vector2 aimPos       = input.GetAimPosition();
            float   angleToMouse = AngleToPoint(player.position, aimPos);

            if (input.IsPrimaryFirePressed()) {
                revolverShot = true;
                // Spawn bullet at player+10,+10 — matches legacy L162
                projectiles.emplace_back(
                    Vector2{ player.position.x + 10.0f, player.position.y + 10.0f },
                    angleToMouse,
                    bulletDef
                );
                // ApplyRecoil internally calls weapon.Fire() to trigger the fire animation
                player.ApplyRecoil(aimPos, pistolDef.recoilForce, pistolDef.fireSpinKick);
                AudioManager::PlayVariant(revolverSound);
            }

            if (input.IsSecondaryFirePressed()) {
                // Recoil + sound only — no projectile, no Weapon class yet for shotgun (Phase 1)
                player.ApplyRecoil(aimPos, shotgunDef.recoilForce, shotgunDef.fireSpinKick);
                AudioManager::PlayVariant(shotgunSound);
            }
        }

        // -- Idle spin ALWAYS runs (legacy L226-232) --
        player.UpdateSpin();

        // -- Enemy update ALWAYS runs if alive (legacy L237-239) --
        if (activeEnemy && activeEnemy->isAlive) {
            activeEnemy->Update(player.position, dt);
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

            // Death screen overlay (legacy L252-258)
            if (gameOver) {
                alpha += fadeSpeed;
                if (alpha > 255.0f) alpha = 255.0f;
                Color fadedBlack = Fade(black,   alpha / 255.0f);
                Color fadedRed   = Fade(darkRed, alpha / 255.0f);
                DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, fadedBlack);
                DrawText("You Died",          SCREEN_WIDTH / 2 - 200, SCREEN_HEIGHT / 2 - 80,  100, fadedRed);
                DrawText("Git Gud",           SCREEN_WIDTH / 2 - 60,  SCREEN_HEIGHT / 2 + 80,  35,  fadedRed);
                DrawText("Press R to Retry",  SCREEN_WIDTH / 2 - 105, SCREEN_HEIGHT / 2 + 180, 25,  fadedRed);
                DrawText(killCountText.c_str(), SCREEN_WIDTH - 200,   50,                       35,  fadedRed);
            }

            // Projectile loop (legacy L261-283)
            for (int i = (int)projectiles.size() - 1; i >= 0; i--) {
                Projectile& proj = projectiles[i];

                if (proj.isAlive && !gameOver && revolverShot) {
                    proj.Draw(bulletTex);
                    proj.Update();

                    if (activeEnemy && activeEnemy->isAlive &&
                        CollisionSystem::CheckCircles(proj.position, bulletDef.hitRadius,
                                                      activeEnemy->position, activeEnemy->def.hitRadius)) {
                        projectiles.erase(projectiles.begin() + i);
                        activeEnemy->currentHealth -= bulletDef.damage;
                        if (activeEnemy->currentHealth <= 0) {
                            killCount++;
                            activeEnemy->isAlive = false; // health depleted — kill
                            activeEnemy          = nullptr;
                            AudioManager::PlayVariant(enemyDeathSnd);
                        }
                        continue;
                    }
                } else if (!proj.isAlive) {
                    projectiles.erase(projectiles.begin() + i);
                }
            }

            // -- Player, enemy, physics, death check (legacy L285-364, only when !gameOver) --
            if (!gameOver) {
                if (activeEnemy && activeEnemy->isAlive) {
                    activeEnemy->Draw(enemyRotAngle);
                }
                // Rotation increments even if enemy dead — matches legacy L321
                if (activeEnemy) {
                    enemyRotAngle += activeEnemy->def.rotationSpeed;
                } else {
                    // Fallback: keep ticking so rotation isn't frozen when switching enemies
                    enemyRotAngle += frogDef.rotationSpeed;
                }

                Vector2 aimPos       = input.GetAimPosition();
                float   angleToMouse = AngleToPoint(player.position, aimPos);

                player.Draw(angleToMouse);
                player.Update(dt, 1.0f);

                // Music loop via poll — matches legacy L304-306
                if (!IsSoundPlaying(bgMusic)) {
                    PlaySound(bgMusic);
                }

                // Death checks (legacy L353-362)
                bool borderDeath = player.IsDead();
                bool enemyContact = activeEnemy && activeEnemy->isAlive &&
                    CollisionSystem::CheckCircles(player.position, PLAYER_HIT_RADIUS,
                                                  activeEnemy->position, activeEnemy->def.contactRadius);

                if (borderDeath || enemyContact) {
                    if (enemyContact) {
                        PlaySound(playerDeathSnd);
                    }
                    gameOver = true;
                } else {
                    gameOver = false;
                }

            } else if (!isDead) {
                // First frame of death (legacy L310-313)
                isDead = true;
                StopSound(bgMusic);
                PlaySound(deathSound);
            }

        EndDrawing();
    }

    // ---- Unload ----
    UnloadTexture(backgroundTex);
    UnloadTexture(bulletTex);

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
