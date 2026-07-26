#pragma once
#include "../data/LevelDef.hpp"
#include "../data/EnemyDef.hpp"
#include "../entities/Enemy.hpp"
#include "../behaviors/ChaseBehavior.hpp"
#include "../behaviors/KeepDistanceBehavior.hpp"
#include "../behaviors/BounceBehavior.hpp"
#include "../behaviors/StraightCardinalBehavior.hpp"
#include "../behaviors/LockedTrajectoryBehavior.hpp"
#include "../behaviors/StraightShotAttack.hpp"
#include "../behaviors/ProximityExplodeAttack.hpp"
#include <raylib.h>
#include <vector>
#include <string>
#include <unordered_map>

// A pulsing marker drawn at the screen edge before an enemy enters.
// Position is on-screen (edge of the play area, visible to the player).
struct TelegraphEvent {
    Vector2 position;
    float   pulse; // advances each Update; use sinf(pulse) for animation
};

// Reads a LevelDef spawn timeline, manages the dynamic enemy pool,
// fires telegraphs and spawns, and owns all Enemy instances for the level.
//
// Dependency direction: SpawnSystem → Enemy, EnemyDef, ChaseBehavior.
// SpawnSystem does NOT know about scenes, gamemodes, or objectives.
//
// Pool shrink policy: on window transition, dead instances whose type is absent
// from the new window are erased (keeping ≤ 2 per type as a reuse buffer).
// This is sufficient for short-to-medium levels; revisit for Survivors mode
// (Phase 6) — see roadmap.md Phase 6 note.
class SpawnSystem {
public:
    SpawnSystem();

    // levelDef must remain valid for the lifetime of SpawnSystem (non-owning ref).
    // difficultyMultiplier scales maxConcurrent per window (default 1.0 — full system
    // wired in Phase 5, hook present now so SpawnSystem doesn't need touching later).
    void LoadLevel(const LevelDef& levelDef, float difficultyMultiplier = 1.0f);

    // Resets levelTime, cooldown, pool, and telegraphs. Call on level restart.
    void Reset();

    // Advances simulation by dt (simDt — tick-speed-scaled).
    // playerPos needed so alive enemies can chase the player.
    void Update(float dt, Vector2 playerPos, std::vector<Projectile>& projectiles);

    // Direct access to the live pool for collision checks and drawing.
    std::vector<Enemy>& GetEnemies();
    const std::vector<Enemy>& GetEnemies() const;

    // Current telegraph markers for StandardMode to draw.
    const std::vector<TelegraphEvent>& GetTelegraphs() const;

private:
    const LevelDef*   levelDef           = nullptr;
    float             difficultyMultiplier = 1.0f;

    float levelTime     = 0.0f;
    float spawnCooldown = 0.0f;
    int   prevWindowIdx = -2; // -2 = uninitialised (distinct from -1 = no active window)

    // Pre-planned next spawn (determined when entering the telegraph window).
    bool        nextSpawnPlanned    = false;
    std::string nextSpawnEnemyId;
    Vector2     nextSpawnPos;    // slightly off-screen
    Vector2     nextTelegraphPos; // on screen edge, visible
    float       telegraphPulse  = 0.0f;

    std::vector<Enemy>         pool;
    // Stateless behavior instances
    ChaseBehavior              chaseBehavior;
    KeepDistanceBehavior       keepDistanceBehavior;
    BounceBehavior             bounceBehavior;
    StraightCardinalBehavior   straightCardinalBehavior;
    LockedTrajectoryBehavior   lockedTrajectoryBehavior;
    
    StraightShotAttack         straightShotAttack;
    ProximityExplodeAttack     proximityExplodeAttack;
    std::unordered_map<std::string, EnemyDef> enemyDefCache;

    std::vector<TelegraphEvent> telegraphs; // snapshot rebuilt each frame

    // --- Helpers ---
    int  GetActiveWindowIdx() const;
    int  AliveCount() const;
    void PlanNextSpawn(const SpawnWindow& window);
    void DoSpawn();
    // Trim dead pool entries on window transition (keep ≤ 2 dead buffer per type in newWindow).
    void TrimPool(int newWindowIdx);
    // Returns a random position slightly off the screen edge.
    Vector2 RandomOffscreenPos() const;
    // Returns the on-screen edge projection of an off-screen position.
    Vector2 OnScreenEdgeOf(Vector2 offscreen) const;
    // Load EnemyDef from disk (cached by id).
    const EnemyDef& GetOrLoadEnemyDef(const std::string& id);
};
