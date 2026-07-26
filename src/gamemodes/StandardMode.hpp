#pragma once
#include "IGameMode.hpp"
#include "../data/LevelDef.hpp"
#include "../data/ProjectileDef.hpp"
#include "../objectives/IObjective.hpp"
#include "../systems/SpawnSystem.hpp"
#include <raylib.h>
#include <vector>
#include <memory>

// StandardMode — Phase 3 gamemode.
// Reads a LevelDef, drives spawn windows via SpawnSystem, checks objectives.
// Owns the enemy pool (via SpawnSystem), objectives, and the enemy-death sound.
//
// Player-vs-border death is checked here so GameplayScene stays thin.
// All collision logic (projectile-vs-enemy, player-vs-enemy) lives here.
class StandardMode : public IGameMode {
public:
    // levelDef must outlive StandardMode (non-owning ref — owned by GameplayScene).
    // enemyDeathSnd is copied by value; GameplayScene owns the actual unload.
    StandardMode(const LevelDef& levelDef, const ProjectileDef& bulletDef, Sound enemyDeathSnd);

    void OnEnter() override;
    void OnExit()  override;
    void Update(float simDt, Player& player, std::vector<Projectile>& projectiles) override;
    void Draw() const override;
    bool IsGameOver() const override;
    bool IsWon()      const override;
    void Reset() override;

    std::vector<std::string> GetObjectiveDescriptions() const override;
    std::vector<std::string> GetObjectiveStatuses() const override;

    // How many enemies have been killed total this run (for the kill-count HUD).
    int GetKillCount() const { return killCount; }

private:
    const LevelDef&   levelDef;
    ProjectileDef     bulletDef;
    Sound             enemyDeathSnd;

    SpawnSystem       spawnSystem;
    std::vector<std::unique_ptr<IObjective>> objectives;

    bool gameOver = false;
    bool won      = false;
    int  killCount = 0;

    void BuildObjectives();
};
