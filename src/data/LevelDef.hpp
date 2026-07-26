#pragma once
#include <string>
#include <vector>

// Describes one time-windowed spawn phase within a level.
// Each window is independent — enemyTypes is not cumulative with prior windows.
struct SpawnWindow {
    float startSeconds;
    float endSeconds;
    std::vector<std::string> enemyTypes;   // ids matching data/enemies/*.json
    int   maxConcurrent;                   // base; scaled by difficulty at runtime
    float spawnIntervalSeconds;
};

// Raw objective config parsed from JSON. StandardMode converts this to IObjective instances.
struct ObjectiveConfig {
    std::string type;            // "kill_count" | "survive_time"
    int   killTarget     = 0;    // for kill_count
    float surviveSeconds = 0.0f; // for survive_time
    int   maxKills       = 0;    // for max_kills
};

// Mirrors data/levels/<world_id>/<level_id>.json schema.
// No raylib dependency.
struct LevelDef {
    std::string id;
    std::string gamemode;           // "standard" for Phase 3
    std::string backgroundAsset;    // path relative to working directory
    std::string musicAsset;         // path relative to working directory
    float       telegraphSeconds = 1.5f; // how far ahead to show spawn warning

    std::vector<SpawnWindow>     spawnWindows;
    std::vector<ObjectiveConfig> objectives;
};
