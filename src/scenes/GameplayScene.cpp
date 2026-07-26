#include "GameplayScene.hpp"
#include "../core/Constants.hpp"
#include "../core/DebugConfig.hpp"
#include "../audio/AudioManager.hpp"
#include "../platform/IInputProvider.hpp"
#include "../data/DataLoader.hpp"

#include <raylib.h>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <string>

using namespace GameConstants;

// ---- Helpers (file-local) ----

namespace {

float AngleToPoint(Vector2 from, Vector2 to) {
    return atan2f(to.y - from.y, to.x - from.x) * (180.0f / PI);
}

} // namespace

// ---- Construction / destruction ----

GameplayScene::GameplayScene() {
    srand((unsigned int)time(0));

    // Sounds.
    bgMusic        = LoadSound("assets/audio/music/bgMusic.wav");   SetSoundVolume(bgMusic,        0.45f);
    deathSound     = LoadSound("assets/audio/sfx/deathSound.wav");  SetSoundVolume(deathSound,     0.6f);
    shotgunSound   = LoadSound("assets/audio/sfx/shotgun.wav");     SetSoundVolume(shotgunSound,   0.25f);
    revolverSound  = LoadSound("assets/audio/sfx/revolver.wav");    SetSoundVolume(revolverSound,  0.35f);
    enemyDeathSnd  = LoadSound("assets/audio/sfx/enemyDeath.wav");  SetSoundVolume(enemyDeathSnd,  0.4f);
    playerDeathSnd = LoadSound("assets/audio/sfx/playerDeath.wav"); SetSoundVolume(playerDeathSnd, 0.8f);

    // Textures.
    backgroundTex = LoadTexture("assets/art/background.png");
    bulletTex     = LoadTexture("assets/art/projectiles/pistol_bullet.png");

    // Defs — weapons/projectile still needed for player recoil + projectile spawning.
    pistolDef  = DataLoader::LoadWeaponDef("data/weapons/pistol.json");
    shotgunDef = DataLoader::LoadWeaponDef("data/weapons/shotgun.json");
    bulletDef  = DataLoader::LoadProjectileDef("data/projectiles/pistol_bullet.json");
    shotgunPelletDef = DataLoader::LoadProjectileDef("data/projectiles/shotgun_pellet.json");

    // Level (Phase 3: hardcoded to level_01 — level-select is Phase 5).
    levelDef = DataLoader::LoadLevelDef("data/levels/world_01/level_05.json");

    // Player (spawned at centre of screen).
    player = std::make_unique<Player>(
        Vector2{ (float)SCREEN_WIDTH / 2.0f, (float)SCREEN_HEIGHT / 2.0f - 120.0f },
        pistolDef);

    // StandardMode receives a non-owning ref to levelDef and a copy of enemyDeathSnd.
    gameMode = std::make_unique<StandardMode>(levelDef, bulletDef, enemyDeathSnd);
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

// ---- Lifecycle ----

void GameplayScene::OnEnter() {
    ResetGame();
}

void GameplayScene::OnExit() {
    StopSound(bgMusic);
}

void GameplayScene::ResetGame() {
    player->position     = { (float)SCREEN_WIDTH / 2.0f, (float)SCREEN_HEIGHT / 2.0f - 120.0f };
    player->velocity     = { 0.0f, 0.0f };
    player->rotationAngle = 0.0f;
    alpha      = 0.0f;
    isBriefing = true;
    isDead     = false;
    hasWon     = false;
    isPaused   = false;
    projectiles.clear();
    player->weapon.Reset();
    StopSound(deathSound);

    gameMode->Reset();

    if (!IsSoundPlaying(bgMusic)) PlaySound(bgMusic);
}

// ---- Update ----

SceneType GameplayScene::Update(float dt, const IInputProvider& input) {
#ifdef DEBUG_TOOLS_ENABLED
    float simDt    = dt * DebugConfig::TICK_SPEED;
    float tickSpeed = DebugConfig::TICK_SPEED;
#else
    float simDt    = dt;
    float tickSpeed = 1.0f;
#endif

    // Briefing window overlay intercepts all gameplay updates
    if (isBriefing) {
        if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            isBriefing = false;
        }
        return SceneType::None; // pause simulation while briefing is open
    }

    // Pause.
    if (IsKeyPressed(KEY_ESCAPE)) {
        isPaused = !isPaused;
    }
    if (isPaused) {
        PauseOverlay::Result res = pauseOverlay.Update(input);
        if (res == PauseOverlay::Result::Resume) {
            isPaused = false;
        } else if (res == PauseOverlay::Result::Settings) {
            return SceneType::PushSettings;
        } else if (res == PauseOverlay::Result::Quit) {
            return SceneType::Menu;
        }
        return SceneType::None;
    }

    // Retry after game over or win.
    if ((gameMode->IsGameOver() || gameMode->IsWon()) && IsKeyPressed(KEY_R)) {
        ResetGame();
        return SceneType::None;
    }

    // Player input — only when gameplay is running.
    const bool gameActive = !gameMode->IsGameOver() && !gameMode->IsWon();
    if (gameActive) {
        Vector2 aimPos = input.GetAimPosition();
        currentAngleToMouse = AngleToPoint(player->position, aimPos);

        if (input.IsPrimaryFirePressed()) {
            projectiles.emplace_back(
                Vector2{ player->position.x + 10.0f, player->position.y + 10.0f },
                currentAngleToMouse,
                bulletDef);
            player->ApplyRecoil(aimPos, pistolDef.recoilForce, pistolDef.fireSpinKick);
            AudioManager::PlayVariant(revolverSound);
        }

        if (input.IsSecondaryFirePressed()) {
            if (!shotgunDef.projectileId.empty()) {
                int count = shotgunDef.projectileCount;
                float startAngle = currentAngleToMouse - (shotgunDef.spreadAngle / 2.0f);
                float stepAngle = count > 1 ? shotgunDef.spreadAngle / (count - 1) : 0.0f;
                
                for (int i = 0; i < count; ++i) {
                    float angle = startAngle + (i * stepAngle);
                    projectiles.emplace_back(
                        Vector2{ player->position.x + 10.0f, player->position.y + 10.0f },
                        angle,
                        shotgunPelletDef);
                }
            }
            player->ApplyRecoil(aimPos, shotgunDef.recoilForce, shotgunDef.fireSpinKick);
            AudioManager::PlayVariant(shotgunSound);
        }
    }

    // Player physics (spin always runs; movement only when alive).
    player->UpdateSpin(tickSpeed);
    if (gameActive) {
        player->Update(simDt, tickSpeed, 1.0f);

        if (!IsSoundPlaying(bgMusic)) PlaySound(bgMusic);
    }

    // Update projectile positions.
    for (int i = (int)projectiles.size() - 1; i >= 0; --i) {
        Projectile& proj = projectiles[i];
        if (proj.isAlive) {
            proj.Update(tickSpeed);
        } else {
            projectiles.erase(projectiles.begin() + i);
        }
    }

    // Gamemode update (spawning, collisions, objectives).
    if (gameActive) {
        gameMode->Update(simDt, *player, projectiles);
    }

    // React to game-over / win on the first frame they become true.
    if (gameMode->IsGameOver() && !isDead) {
        isDead = true;
        StopSound(bgMusic);
        PlaySound(deathSound);
    }

    if (gameMode->IsWon() && !hasWon) {
        hasWon = true;
        StopSound(bgMusic);
        // Win sound could be added here in Phase 4 as a data-driven audio asset.
    }

    return SceneType::None;
}

// ---- Draw ----

void GameplayScene::Draw() {
    ClearBackground(BLACK);
    DrawTexture(backgroundTex, 0, 0, WHITE);

    // Projectiles.
    for (const auto& proj : projectiles) {
        if (proj.isAlive) proj.Draw(bulletTex);
    }

    // Enemies, telegraphs, and HUD (objective status) — delegated to StandardMode.
    gameMode->Draw();

    // Player.
    player->Draw(currentAngleToMouse);

    // Win overlay.
    if (gameMode->IsWon()) {
        Color fadedGreen = { 30, 180, 60, 230 };
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.65f));
        DrawText("Level Clear!",     SCREEN_WIDTH / 2 - 190, SCREEN_HEIGHT / 2 - 60, 80, fadedGreen);
        DrawText(("Kills: " + std::to_string(gameMode->GetKillCount())).c_str(),
                 SCREEN_WIDTH / 2 - 60, SCREEN_HEIGHT / 2 + 50, 30, WHITE);
        DrawText("Press R to Play Again",
                 SCREEN_WIDTH / 2 - 155, SCREEN_HEIGHT / 2 + 120, 25, LIGHTGRAY);
        DrawText("Press ESC to Pause / Quit",
                 SCREEN_WIDTH / 2 - 175, SCREEN_HEIGHT / 2 + 155, 25, LIGHTGRAY);
    }

    // Game-over overlay.
    if (gameMode->IsGameOver()) {
        alpha += 3.0f;
        if (alpha > 255.0f) alpha = 255.0f;
        Color fadedBlack = Fade(BLACK,           alpha / 255.0f);
        Color fadedRed   = Fade({149, 9, 9, 255}, alpha / 255.0f);
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, fadedBlack);
        DrawText("You Died",         SCREEN_WIDTH / 2 - 200, SCREEN_HEIGHT / 2 - 80,  100, fadedRed);
        DrawText("Git Gud",          SCREEN_WIDTH / 2 - 60,  SCREEN_HEIGHT / 2 + 80,  35,  fadedRed);
        DrawText("Press R to Retry", SCREEN_WIDTH / 2 - 105, SCREEN_HEIGHT / 2 + 180, 25,  fadedRed);
    }

    // Mission Briefing overlay (on top of gameplay, but below pause).
    if (isBriefing) {
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.85f));
        DrawText("MISSION BRIEFING", SCREEN_WIDTH / 2 - 180, SCREEN_HEIGHT / 2 - 120, 40, LIGHTGRAY);
        
        int yPos = SCREEN_HEIGHT / 2 - 30;
        for (const auto& desc : gameMode->GetObjectiveDescriptions()) {
            DrawText(desc.c_str(), SCREEN_WIDTH / 2 - MeasureText(desc.c_str(), 30) / 2, yPos, 30, WHITE);
            yPos += 40;
        }

        DrawText("Press SPACE to begin", SCREEN_WIDTH / 2 - 145, SCREEN_HEIGHT / 2 + 100, 25, Fade(LIGHTGRAY, 0.7f));
    } else if (!gameMode->IsWon() && !gameMode->IsGameOver()) {
        // Live objective tracker (shown only when playing).
        int yPos = 20;
        for (const auto& status : gameMode->GetObjectiveStatuses()) {
            int textWidth = MeasureText(status.c_str(), 24);
            DrawText(status.c_str(), SCREEN_WIDTH - textWidth - 20, yPos, 24, Fade(WHITE, 0.6f));
            yPos += 30;
        }
    }

    // Pause overlay (on top of everything).
    if (isPaused) {
        pauseOverlay.Draw();
    }
}
