#include "SpawnSystem.hpp"
#include "../data/DataLoader.hpp"
#include "../core/Constants.hpp"
#include <raylib.h>
#include <cstdlib>
#include <cmath>
#include <unordered_set>
#include <algorithm>

using namespace GameConstants;

// ---- Construction ----

SpawnSystem::SpawnSystem() = default;

void SpawnSystem::LoadLevel(const LevelDef& level, float diffMult) {
    levelDef            = &level;
    difficultyMultiplier = diffMult;
    Reset();
}

void SpawnSystem::Reset() {
    levelTime       = 0.0f;
    spawnCooldown   = 0.0f;
    prevWindowIdx   = -2; // force a "transition" on the very first frame
    nextSpawnPlanned = false;
    nextSpawnEnemyId = "";
    telegraphPulse  = 0.0f;
    pool.clear();
    telegraphs.clear();
}

// ---- Window resolution ----

int SpawnSystem::GetActiveWindowIdx() const {
    if (!levelDef) return -1;
    for (int i = 0; i < (int)levelDef->spawnWindows.size(); ++i) {
        const auto& w = levelDef->spawnWindows[i];
        if (levelTime >= w.startSeconds && levelTime < w.endSeconds) {
            return i;
        }
    }
    return -1; // between windows or past all windows
}

int SpawnSystem::AliveCount() const {
    int n = 0;
    for (const auto& e : pool) {
        if (e.isAlive) ++n;
    }
    return n;
}

// ---- Pool management ----

const EnemyDef& SpawnSystem::GetOrLoadEnemyDef(const std::string& id) {
    auto it = enemyDefCache.find(id);
    if (it == enemyDefCache.end()) {
        enemyDefCache[id] = DataLoader::LoadEnemyDef("data/enemies/" + id + ".json");
    }
    return enemyDefCache.at(id);
}

void SpawnSystem::TrimPool(int newWindowIdx) {
    // Build the set of enemy types the new window cares about.
    std::unordered_set<std::string> newTypes;
    if (newWindowIdx >= 0 && levelDef) {
        for (const auto& t : levelDef->spawnWindows[newWindowIdx].enemyTypes) {
            newTypes.insert(t);
        }
    }

    // First pass: erase dead instances whose type is NOT in the new window at all.
    pool.erase(std::remove_if(pool.begin(), pool.end(),
        [&](const Enemy& e) {
            return !e.isAlive && newTypes.find(e.def.id) == newTypes.end();
        }), pool.end());

    // Second pass: for types that ARE in the new window, keep at most 2 dead instances.
    std::unordered_map<std::string, int> deadKept;
    pool.erase(std::remove_if(pool.begin(), pool.end(),
        [&](const Enemy& e) -> bool {
            if (e.isAlive) return false;
            deadKept[e.def.id]++;
            return deadKept[e.def.id] > 2; // erase the 3rd, 4th, ... dead instance
        }), pool.end());
}

// ---- Spawn position helpers ----

Vector2 SpawnSystem::RandomOffscreenPos() const {
    const float MARGIN = 60.0f;
    int edge = rand() % 4;
    switch (edge) {
        case 0: return { -MARGIN,                         (float)(rand() % SCREEN_HEIGHT) };
        case 1: return { (float)(SCREEN_WIDTH) + MARGIN,  (float)(rand() % SCREEN_HEIGHT) };
        case 2: return { (float)(rand() % SCREEN_WIDTH),   -MARGIN                         };
        default: return { (float)(rand() % SCREEN_WIDTH),   (float)(SCREEN_HEIGHT) + MARGIN };
    }
}

Vector2 SpawnSystem::OnScreenEdgeOf(Vector2 offscreen) const {
    // Clamp the off-screen position back to the nearest visible screen edge.
    float x = offscreen.x;
    float y = offscreen.y;
    if (x < 0)             x = 0;
    if (x > SCREEN_WIDTH)  x = (float)SCREEN_WIDTH;
    if (y < 0)             y = 0;
    if (y > SCREEN_HEIGHT) y = (float)SCREEN_HEIGHT;
    return {x, y};
}

// ---- Spawn planning and execution ----

void SpawnSystem::PlanNextSpawn(const SpawnWindow& window) {
    if (window.enemyTypes.empty()) return;
    int idx = rand() % (int)window.enemyTypes.size();
    nextSpawnEnemyId  = window.enemyTypes[idx];
    nextSpawnPos      = RandomOffscreenPos();
    nextTelegraphPos  = OnScreenEdgeOf(nextSpawnPos);
    nextSpawnPlanned  = true;
    telegraphPulse    = 0.0f;
}

void SpawnSystem::DoSpawn() {
    if (!nextSpawnPlanned) return;
    const EnemyDef& def = GetOrLoadEnemyDef(nextSpawnEnemyId);

    // Find a dead instance with the matching id to reuse.
    for (auto& e : pool) {
        if (!e.isAlive && e.def.id == nextSpawnEnemyId) {
            e.Respawn(nextSpawnPos);
            nextSpawnPlanned = false;
            return;
        }
    }
    
    // Resolve behaviors
    IMovementBehavior* mb = nullptr;
    if (def.movementBehavior == "keep_distance") mb = &keepDistanceBehavior;
    else if (def.movementBehavior == "bounce") mb = &bounceBehavior;
    else if (def.movementBehavior == "straight_cardinal") mb = &straightCardinalBehavior;
    else if (def.movementBehavior == "locked_trajectory") mb = &lockedTrajectoryBehavior;
    else mb = &chaseBehavior;

    IAttackBehavior* ab = nullptr;
    if (def.attack.has_value()) {
        if (def.attack->type == "straight_shot") ab = &straightShotAttack;
        else if (def.attack->type == "proximity_explode") ab = &proximityExplodeAttack;
    }

    // No dead instance available — allocate a new one.
    pool.emplace_back(def, nextSpawnPos, mb, ab);
    pool.back().Respawn(nextSpawnPos); // sets isAlive + resets animator
    nextSpawnPlanned = false;
}

// ---- Main update ----

void SpawnSystem::Update(float dt, Vector2 playerPos, std::vector<Projectile>& projectiles) {
    if (!levelDef) return;

    levelTime += dt;

    const int currentWindowIdx = GetActiveWindowIdx();

    // Detect window transition (including the very first frame, where prevWindowIdx == -2).
    if (currentWindowIdx != prevWindowIdx) {
        // Cancel any pre-planned spawn / telegraph from the old window.
        nextSpawnPlanned = false;
        telegraphPulse   = 0.0f;

        TrimPool(currentWindowIdx);

        // Reset cooldown so the first spawn in the new window fires promptly.
        spawnCooldown = 0.0f;

        prevWindowIdx = currentWindowIdx;
    }

    // Update alive enemies.
    for (auto& e : pool) {
        if (e.isAlive) {
            e.rotationAngle += e.def.rotationSpeed;
            e.Update(playerPos, dt, 1.0f, projectiles); // simDt already applied by caller
        }
    }

    // Spawn logic — only if there's an active window.
    if (currentWindowIdx < 0) {
        telegraphs.clear();
        return;
    }

    const SpawnWindow& window      = levelDef->spawnWindows[currentWindowIdx];
    const int effectiveMax         = std::max(1, (int)(window.maxConcurrent * difficultyMultiplier));
    const int alive                = AliveCount();
    const bool capacityAvailable   = (alive < effectiveMax);

    spawnCooldown -= dt;

    // Enter telegraph window: pre-plan the next spawn so we know where to draw the marker.
    if (capacityAvailable && !nextSpawnPlanned && spawnCooldown <= levelDef->telegraphSeconds) {
        PlanNextSpawn(window);
    }

    // Advance the pulse animation for any active telegraph.
    if (nextSpawnPlanned && capacityAvailable) {
        telegraphPulse += dt * 6.0f; // ~1 pulse per second at default
    }

    // Fire the spawn when cooldown expires.
    if (spawnCooldown <= 0.0f) {
        if (capacityAvailable && nextSpawnPlanned) {
            DoSpawn();
        } else if (!capacityAvailable) {
            // At capacity: still reset cooldown so we don't pile up "missed" slots.
            nextSpawnPlanned = false;
        }
        spawnCooldown = window.spawnIntervalSeconds;
    }

    // Rebuild telegraph snapshot for this frame.
    telegraphs.clear();
    if (nextSpawnPlanned && capacityAvailable) {
        telegraphs.push_back({ nextTelegraphPos, telegraphPulse });
    }
}

// ---- Accessors ----

std::vector<Enemy>& SpawnSystem::GetEnemies() {
    return pool;
}

const std::vector<Enemy>& SpawnSystem::GetEnemies() const {
    return pool;
}

const std::vector<TelegraphEvent>& SpawnSystem::GetTelegraphs() const {
    return telegraphs;
}
