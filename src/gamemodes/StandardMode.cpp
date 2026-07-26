#include "StandardMode.hpp"
#include "../objectives/KillCountObjective.hpp"
#include "../objectives/SurviveTimeObjective.hpp"
#include "../objectives/MaxKillsObjective.hpp"
#include "../systems/CollisionSystem.hpp"
#include "../audio/AudioManager.hpp"
#include "../core/Constants.hpp"
#include <raylib.h>
#include <cmath>
#include <string>

using namespace GameConstants;

// ---- Construction ----

StandardMode::StandardMode(const LevelDef& level, const ProjectileDef& bullet, Sound deathSnd)
    : levelDef(level), bulletDef(bullet), enemyDeathSnd(deathSnd) {
    BuildObjectives();
    spawnSystem.LoadLevel(levelDef);
}

void StandardMode::BuildObjectives() {
    objectives.clear();
    for (const auto& cfg : levelDef.objectives) {
        if (cfg.type == "kill_count") {
            objectives.push_back(std::make_unique<KillCountObjective>(cfg.killTarget));
        } else if (cfg.type == "survive_time") {
            objectives.push_back(std::make_unique<SurviveTimeObjective>(cfg.surviveSeconds));
        } else if (cfg.type == "max_kills") {
            objectives.push_back(std::make_unique<MaxKillsObjective>(cfg.maxKills));
        }
        // Future objective types registered here — zero changes elsewhere.
    }
}

// ---- Lifecycle ----

void StandardMode::OnEnter() {
    Reset();
}

void StandardMode::OnExit() {
    // Nothing to clean up; sounds owned by GameplayScene.
}

void StandardMode::Reset() {
    gameOver  = false;
    won       = false;
    killCount = 0;
    spawnSystem.Reset();
    for (auto& obj : objectives) obj->Reset();
}

// ---- Update ----

void StandardMode::Update(float simDt, Player& player, std::vector<Projectile>& projectiles) {
    if (gameOver || won) return;

    // Advance spawn system (moves enemies, fires new spawns, updates telegraphs).
    spawnSystem.Update(simDt, player.position, projectiles);

    auto& enemies = spawnSystem.GetEnemies();
    int killsDelta = 0;

    // Projectile vs enemy collision.
    for (int pi = (int)projectiles.size() - 1; pi >= 0; --pi) {
        Projectile& proj = projectiles[pi];
        if (!proj.isAlive) {
            projectiles.erase(projectiles.begin() + pi);
            continue;
        }
        bool hitSomething = false;
        
        if (proj.isEnemy) {
            if (CollisionSystem::CheckCircles(proj.position, proj.def.hitRadius, player.position, PLAYER_HIT_RADIUS)) {
                gameOver = true;
                return;
            }
        } else {
            for (auto& enemy : enemies) {
                if (!enemy.isAlive) continue;
                if (CollisionSystem::CheckCircles(proj.position, proj.def.hitRadius,
                                                  enemy.position, enemy.def.hitRadius)) {
                    projectiles.erase(projectiles.begin() + pi);
                    enemy.currentHealth -= proj.def.damage;
                    if (enemy.currentHealth <= 0) {
                        enemy.isAlive = false;
                        ++killsDelta;
                        ++killCount;
                        AudioManager::PlayVariant(enemyDeathSnd);
                    }
                    hitSomething = true;
                    break;
                }
            }
        }
        if (hitSomething) continue;
    }

    // Player vs enemy contact collision.
    for (const auto& enemy : enemies) {
        if (!enemy.isAlive) continue;
        if (CollisionSystem::CheckCircles(player.position, PLAYER_HIT_RADIUS,
                                          enemy.position, enemy.def.contactRadius)) {
            if (enemy.def.contactEffect.type == "knockback") {
                Vector2 dir = { player.position.x - enemy.position.x, player.position.y - enemy.position.y };
                player.ApplyImpulse(dir, enemy.def.contactEffect.force);
            } else {
                gameOver = true;
                return;
            }
        }
    }

    // Player border death.
    if (player.IsDead()) {
        gameOver = true;
        return;
    }

    // Update objectives.
    for (auto& obj : objectives) {
        obj->Update(simDt, killsDelta);
    }

    // Failure check: any objective failed.
    for (const auto& obj : objectives) {
        if (obj->IsFailed()) {
            gameOver = true;
            return;
        }
    }

    // Win check: all objectives complete.
    if (!objectives.empty()) {
        bool allDone = true;
        for (const auto& obj : objectives) {
            if (!obj->IsComplete()) { allDone = false; break; }
        }
        if (allDone) won = true;
    }
}

// ---- Draw ----

void StandardMode::Draw() const {
    // Telegraph markers — pulsing circles at spawn-edge positions.
    for (const auto& t : spawnSystem.GetTelegraphs()) {
        float pulse  = sinf(t.pulse);                       // -1 to 1
        float radius = 18.0f + 7.0f * pulse;               // 11 to 25 px
        float alpha  = 0.55f + 0.35f * pulse;              // 0.2 to 0.9
        DrawCircle((int)t.position.x, (int)t.position.y, radius,
                   Fade({ 220, 50, 50, 255 }, alpha));
        DrawCircleLines((int)t.position.x, (int)t.position.y, radius,
                        Fade(WHITE, alpha * 0.8f));
    }

    // Enemies.
    for (const auto& enemy : spawnSystem.GetEnemies()) {
        if (enemy.isAlive) {
            enemy.Draw(enemy.rotationAngle);
        }
    }
}

// ---- Accessors ----

std::vector<std::string> StandardMode::GetObjectiveDescriptions() const {
    std::vector<std::string> result;
    for (const auto& obj : objectives) {
        result.push_back(obj->GetDescription());
    }
    return result;
}

std::vector<std::string> StandardMode::GetObjectiveStatuses() const {
    std::vector<std::string> result;
    for (const auto& obj : objectives) {
        result.push_back(obj->GetStatusText());
    }
    return result;
}

bool StandardMode::IsGameOver() const { return gameOver; }
bool StandardMode::IsWon()      const { return won; }
