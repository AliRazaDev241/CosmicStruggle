#include "GameplayScene.hpp"
#include "../core/Constants.hpp"
#include "../core/DebugConfig.hpp"
#include "../systems/CollisionSystem.hpp"
#include "../audio/AudioManager.hpp"
#include "../platform/IInputProvider.hpp"

#include <nlohmann/json.hpp>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cmath>

using json = nlohmann::json;
using namespace GameConstants;

namespace {

std::unordered_map<std::string, AnimationClip> ParseAnimations(const json& j) {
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

WeaponDef LoadWeaponDef(const std::string& path) {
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

ProjectileDef LoadProjectileDef(const std::string& path) {
    std::ifstream f(path);
    json j = json::parse(f);
    ProjectileDef def;
    def.id           = j["id"].get<std::string>();
    def.speed        = j["speed"].get<float>();
    def.drawScale    = j["drawScale"].get<float>();
    def.hitRadius    = j["hitRadius"].get<float>();
    def.destructible = j["destructible"].get<bool>();
    def.damage       = j.value("damage", 1);
    return def;
}

EnemyDef LoadEnemyDef(const std::string& path) {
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

float AngleToPoint(Vector2 from, Vector2 to) {
    return atan2f(to.y - from.y, to.x - from.x) * (180.0f / PI);
}

Vector2 GenerateOffScreenPosition() {
    srand((unsigned int)time(0));
    int side = rand() % 3;
    switch (side) {
        case 0: return { -50.0f,                         (float)(rand() % SCREEN_HEIGHT) };
        case 1: return { (float)(SCREEN_WIDTH + 50),     (float)(rand() % SCREEN_HEIGHT) };
        case 2: return { (float)(rand() % SCREEN_WIDTH),  -50.0f                         };
    }
    return { -50.0f, 0.0f };
}

} // namespace

GameplayScene::GameplayScene() 
    : activeEnemy(nullptr), revolverShot(false), gameOver(false), isDead(false), 
      alpha(0.0f), enemyRotAngle(0.0f), killCount(0), isPaused(false) {
    
    // Sounds
    bgMusic        = LoadSound("assets/audio/music/bgMusic.wav");   SetSoundVolume(bgMusic,        0.45f);
    deathSound     = LoadSound("assets/audio/sfx/deathSound.wav");  SetSoundVolume(deathSound,     0.6f);
    shotgunSound   = LoadSound("assets/audio/sfx/shotgun.wav");     SetSoundVolume(shotgunSound,   0.25f);
    revolverSound  = LoadSound("assets/audio/sfx/revolver.wav");    SetSoundVolume(revolverSound,  0.35f);
    enemyDeathSnd  = LoadSound("assets/audio/sfx/enemyDeath.wav");  SetSoundVolume(enemyDeathSnd,  0.4f);
    playerDeathSnd = LoadSound("assets/audio/sfx/playerDeath.wav"); SetSoundVolume(playerDeathSnd, 0.8f);

    backgroundTex = LoadTexture("assets/art/background.png");
    bulletTex = LoadTexture("assets/art/projectiles/pistol_bullet.png");

    pistolDef   = LoadWeaponDef("data/weapons/pistol.json");
    shotgunDef  = LoadWeaponDef("data/weapons/shotgun_recoil.json");
    bulletDef   = LoadProjectileDef("data/projectiles/pistol_bullet.json");
    frogDef     = LoadEnemyDef("data/enemies/frog.json");
    blobDef     = LoadEnemyDef("data/enemies/blob.json");

    player = std::make_unique<Player>(Vector2{ (float)SCREEN_WIDTH / 2.0f, (float)SCREEN_HEIGHT / 2.0f - 120.0f }, pistolDef);
    frogEnemy = std::make_unique<Enemy>(frogDef, Vector2{ 50.0f, 50.0f }, &chaseBehavior);
    blobEnemy = std::make_unique<Enemy>(blobDef, Vector2{ 50.0f, 50.0f }, &chaseBehavior);


}

GameplayScene::~GameplayScene() {
    UnloadTexture(backgroundTex);
    UnloadTexture(bulletTex);
    UnloadSound(bgMusic);
    UnloadSound(revolverSound);
    UnloadSound(shotgunSound);
    UnloadSound(deathSound);
    UnloadSound(enemyDeathSnd);
    UnloadSound(playerDeathSnd);
}

void GameplayScene::OnEnter() {
    ResetGame();
    if (!IsSoundPlaying(bgMusic)) {
        PlaySound(bgMusic);
    }
}

void GameplayScene::OnExit() {
    StopSound(bgMusic);
}

void GameplayScene::ResetGame() {
    gameOver             = false;
    isDead               = false;
    killCount            = 0;
    player->position      = { (float)SCREEN_WIDTH / 2.0f, (float)SCREEN_HEIGHT / 2.0f - 120.0f };
    player->velocity      = { 0.0f, 0.0f };
    player->rotationAngle = 0.0f;
    alpha                = 0.0f;
    StopSound(deathSound);
    frogEnemy->isAlive = false;
    blobEnemy->isAlive = false;
    activeEnemy       = nullptr;
    player->weapon.Reset();
    projectiles.clear();
    revolverShot = false;
    isPaused = false;
}

SceneType GameplayScene::Update(float dt, const IInputProvider& input) {

#ifdef DEBUG_TOOLS_ENABLED
    float simDt = dt * DebugConfig::TICK_SPEED;
    float tickSpeed = DebugConfig::TICK_SPEED;
#else
    float simDt = dt;
    float tickSpeed = 1.0f;
#endif

    if (IsKeyPressed(KEY_ESCAPE)) {
        isPaused = !isPaused;
    }

    if (isPaused) {
        PauseOverlay::Result res = pauseOverlay.Update(input);
        if (res == PauseOverlay::Result::Resume) {
            isPaused = false;
        } else if (res == PauseOverlay::Result::Quit) {
            return SceneType::Menu;
        }
        return SceneType::None;
    }

    if (gameOver && IsKeyPressed(KEY_R)) {
        ResetGame();
    }

    if (activeEnemy == nullptr || !activeEnemy->isAlive) {
        activeEnemy = (rand() % 2 == 0) ? frogEnemy.get() : blobEnemy.get();
        activeEnemy->Respawn(GenerateOffScreenPosition());
    }

    if (!gameOver) {
        Vector2 aimPos = input.GetAimPosition();
        currentAngleToMouse = AngleToPoint(player->position, aimPos);

        if (input.IsPrimaryFirePressed()) {
            revolverShot = true;
            projectiles.emplace_back(
                Vector2{ player->position.x + 10.0f, player->position.y + 10.0f },
                currentAngleToMouse,
                bulletDef
            );
            player->ApplyRecoil(aimPos, pistolDef.recoilForce, pistolDef.fireSpinKick);
            AudioManager::PlayVariant(revolverSound);
        }

        if (input.IsSecondaryFirePressed()) {
            player->ApplyRecoil(aimPos, shotgunDef.recoilForce, shotgunDef.fireSpinKick);
            AudioManager::PlayVariant(shotgunSound);
        }
    }

    player->UpdateSpin(tickSpeed);

    if (activeEnemy && activeEnemy->isAlive) {
        activeEnemy->Update(player->position, simDt, tickSpeed);
    }

    if (!gameOver) {
        if (activeEnemy) {
            enemyRotAngle += activeEnemy->def.rotationSpeed * tickSpeed;
        } else {
            enemyRotAngle += frogDef.rotationSpeed * tickSpeed;
        }

        player->Update(simDt, tickSpeed, 1.0f);

        if (!IsSoundPlaying(bgMusic)) {
            PlaySound(bgMusic);
        }

        bool borderDeath = player->IsDead();
        bool enemyContact = activeEnemy && activeEnemy->isAlive &&
            CollisionSystem::CheckCircles(player->position, PLAYER_HIT_RADIUS,
                                          activeEnemy->position, activeEnemy->def.contactRadius);

        if (borderDeath || enemyContact) {
            if (enemyContact) {
                PlaySound(playerDeathSnd);
            }
            gameOver = true;
        }
    } else if (!isDead) {
        isDead = true;
        StopSound(bgMusic);
        PlaySound(deathSound);
    }

    for (int i = (int)projectiles.size() - 1; i >= 0; i--) {
        Projectile& proj = projectiles[i];
        if (proj.isAlive && !gameOver && revolverShot) {
            proj.Update(tickSpeed);

            if (activeEnemy && activeEnemy->isAlive &&
                CollisionSystem::CheckCircles(proj.position, bulletDef.hitRadius,
                                              activeEnemy->position, activeEnemy->def.hitRadius)) {
                projectiles.erase(projectiles.begin() + i);
                activeEnemy->currentHealth -= bulletDef.damage;
                if (activeEnemy->currentHealth <= 0) {
                    killCount++;
                    activeEnemy->isAlive = false;
                    activeEnemy = nullptr;
                    AudioManager::PlayVariant(enemyDeathSnd);
                }
                continue;
            }
        } else if (!proj.isAlive) {
            projectiles.erase(projectiles.begin() + i);
        }
    }

    return SceneType::None;
}

void GameplayScene::Draw() {
    ClearBackground(WHITE);
    DrawTexture(backgroundTex, 0, 0, WHITE);



    std::string killCountText = "Kills: " + std::to_string(killCount);
    DrawText(killCountText.c_str(), SCREEN_WIDTH - 200, 50, 35, WHITE);

    if (gameOver) {
        alpha += 3.0f;
        if (alpha > 255.0f) alpha = 255.0f;
        Color fadedBlack = Fade(BLACK, alpha / 255.0f);
        Color fadedRed   = Fade({ 149, 9, 9, 255 }, alpha / 255.0f);
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, fadedBlack);
        DrawText("You Died",          SCREEN_WIDTH / 2 - 200, SCREEN_HEIGHT / 2 - 80,  100, fadedRed);
        DrawText("Git Gud",           SCREEN_WIDTH / 2 - 60,  SCREEN_HEIGHT / 2 + 80,  35,  fadedRed);
        DrawText("Press R to Retry",  SCREEN_WIDTH / 2 - 105, SCREEN_HEIGHT / 2 + 180, 25,  fadedRed);
        DrawText(killCountText.c_str(), SCREEN_WIDTH - 200,   50,                       35,  fadedRed);
    }

    for (auto& proj : projectiles) {
        if (proj.isAlive && !gameOver && revolverShot) {
            proj.Draw(bulletTex);
        }
    }

    if (!gameOver) {
        if (activeEnemy && activeEnemy->isAlive) {
            activeEnemy->Draw(enemyRotAngle);
        }

        player->Draw(currentAngleToMouse);
    }

    if (isPaused) {
        pauseOverlay.Draw();
    }


}
