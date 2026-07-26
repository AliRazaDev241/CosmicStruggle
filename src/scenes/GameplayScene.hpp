#pragma once
#include "Scene.hpp"
#include "../entities/Player.hpp"
#include "../entities/Projectile.hpp"
#include "../data/WeaponDef.hpp"
#include "../data/ProjectileDef.hpp"
#include "../data/LevelDef.hpp"
#include "../gamemodes/StandardMode.hpp"
#include "PauseOverlay.hpp"
#include <vector>
#include <memory>
#include <raylib.h>

// Thin host scene for a gameplay session.
// Owns Player, Projectiles, audio, textures, and the active IGameMode.
// All enemy/spawn/objective logic lives in StandardMode; GameplayScene
// is only responsible for player input, player physics, rendering order,
// and scene transitions (pause, win, game-over).
class GameplayScene : public IScene {
public:
    GameplayScene();
    ~GameplayScene() override;

    void OnEnter() override;
    void OnExit()  override;
    SceneType Update(float dt, const IInputProvider& input) override;
    void Draw() override;

private:
    void ResetGame();

    // Level definition (loaded once, re-used on reset).
    LevelDef      levelDef;

    // Weapon / projectile defs — still needed for player recoil and projectile spawning.
    WeaponDef     pistolDef;
    WeaponDef     shotgunDef;
    ProjectileDef bulletDef;
    ProjectileDef shotgunPelletDef;

    // Entities owned by GameplayScene.
    std::unique_ptr<Player>    player;
    std::vector<Projectile>    projectiles;

    // Active gamemode (drives enemies, spawning, objectives, collisions).
    std::unique_ptr<StandardMode> gameMode;

    // Audio.
    Sound bgMusic;
    Sound deathSound;
    Sound shotgunSound;
    Sound revolverSound;
    Sound playerDeathSnd;
    Sound enemyDeathSnd;

    // Textures.
    Texture2D backgroundTex;
    Texture2D bulletTex;

    // Scene state.
    PauseOverlay pauseOverlay;
    bool  isBriefing       = true;  // true on start until dismissed
    bool  isPaused         = false;
    bool  isDead           = false; // true once game-over sound has been triggered
    bool  hasWon           = false; // true once win has been detected
    float alpha            = 0.0f; // death-fade alpha (0-255)
    float currentAngleToMouse = 0.0f;
};
