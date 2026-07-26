#pragma once
#include "../entities/Player.hpp"
#include "../entities/Projectile.hpp"
#include <vector>

// Interface for a gameplay mode (Standard, Dodge, Boss, ...).
// Dependency direction: IGameMode → entities, behaviors, objectives, SpawnSystem.
// IGameMode never reaches upward into scenes.
//
// GameplayScene owns the Player and Projectile list; it passes them by reference
// into Update so gamemodes can act on them without owning them.
class IGameMode {
public:
    virtual ~IGameMode() = default;

    virtual void OnEnter() = 0;
    virtual void OnExit()  = 0;

    // simDt: tick-speed-scaled delta time for gameplay simulation.
    // Player position/velocity/health are mutated here (enemy contact kills player, etc.).
    // Projectile list is mutated here (erase on hit).
    virtual void Update(float simDt, Player& player, std::vector<Projectile>& projectiles) = 0;

    // Draw enemies, telegraphs, and HUD overlays (not the player or background —
    // those stay in GameplayScene::Draw so draw order is controlled by the scene).
    virtual void Draw() const = 0;

    virtual bool IsGameOver() const = 0;
    virtual bool IsWon()      const = 0;

    // Objectives access for UI
    virtual std::vector<std::string> GetObjectiveDescriptions() const = 0;
    virtual std::vector<std::string> GetObjectiveStatuses() const = 0;

    // Reset to initial state. Called when the player presses R to retry.
    virtual void Reset() = 0;
};
