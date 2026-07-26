#pragma once
#include "Scene.hpp"
#include "../entities/Player.hpp"
#include "../entities/Enemy.hpp"
#include "../entities/Projectile.hpp"
#include "../behaviors/ChaseBehavior.hpp"
#include "../data/WeaponDef.hpp"
#include "../data/ProjectileDef.hpp"
#include "../data/EnemyDef.hpp"
#include "PauseOverlay.hpp"
#include <vector>
#include <memory>
#include <raylib.h>

class GameplayScene : public IScene {
public:
    GameplayScene();
    ~GameplayScene() override;

    void OnEnter() override;
    void OnExit() override;
    SceneType Update(float dt, const IInputProvider& input) override;
    void Draw() override;

private:
    void ResetGame();
    
    WeaponDef pistolDef;
    WeaponDef shotgunDef;
    ProjectileDef bulletDef;
    EnemyDef frogDef;
    EnemyDef blobDef;

    std::unique_ptr<Player> player;
    ChaseBehavior chaseBehavior;
    std::unique_ptr<Enemy> frogEnemy;
    std::unique_ptr<Enemy> blobEnemy;
    Enemy* activeEnemy;

    std::vector<Projectile> projectiles;
    
    bool revolverShot;
    bool gameOver;
    bool isDead;
    float alpha;
    float enemyRotAngle;
    float currentAngleToMouse;
    int killCount;
    
    Texture2D backgroundTex;
    Texture2D bulletTex;
    Sound bgMusic;
    Sound deathSound;
    Sound shotgunSound;
    Sound revolverSound;
    Sound enemyDeathSnd;
    Sound playerDeathSnd;
    
    PauseOverlay pauseOverlay;
    bool isPaused;

};
