#pragma once
// DataLoader — header-only namespace of free parsing functions.
// Shared by GameplayScene, SpawnSystem, and any future loader.
// No caching; each call opens and parses the file.
// A global DataRegistry with caching is a Phase 4+ concern.
#include "WeaponDef.hpp"
#include "ProjectileDef.hpp"
#include "EnemyDef.hpp"
#include "LevelDef.hpp"
#include "AnimationClip.hpp"
#include <nlohmann/json.hpp>
#include <fstream>
#include <string>
#include <unordered_map>

namespace DataLoader {

using json = nlohmann::json;

inline std::unordered_map<std::string, AnimationClip> ParseAnimations(const json& j) {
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

inline WeaponDef LoadWeaponDef(const std::string& path) {
    std::ifstream f(path);
    json j = json::parse(f);
    WeaponDef def;
    def.id           = j["id"].get<std::string>();
    def.recoilForce  = j["recoilForce"].get<float>();
    def.fireSpinKick = j["fireSpinKick"].get<float>();
    def.projectileId = j.value("projectileId", "");
    def.projectileCount = j.value("projectileCount", 1);
    def.spreadAngle = j.value("spreadAngle", 0.0f);
    def.soundFile    = j["soundFile"].get<std::string>();
    def.animations   = ParseAnimations(j);
    return def;
}

inline ProjectileDef LoadProjectileDef(const std::string& path) {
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

inline EnemyDef LoadEnemyDef(const std::string& path) {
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
    def.rotationSpeed    = j.value("rotationSpeed", 0.0f);
    def.movementBehavior = j["movementBehavior"].get<std::string>();
    
    if (j.contains("contactEffect")) {
        def.contactEffect.type = j["contactEffect"]["type"].get<std::string>();
        if (j["contactEffect"].contains("force")) {
            def.contactEffect.force = j["contactEffect"]["force"].get<float>();
        }
    } else {
        def.contactEffect.type = "kill"; // Default per PRD
    }

    if (j.contains("attack") && !j["attack"].is_null()) {
        AttackConfig ac;
        ac.type = j["attack"]["type"].get<std::string>();
        ac.projectile = j["attack"].value("projectile", "");
        ac.fireIntervalSeconds = j["attack"].value("fireIntervalSeconds", 1.0f);
        def.attack = ac;
    }

    def.animations       = ParseAnimations(j);
    return def;
}

inline LevelDef LoadLevelDef(const std::string& path) {
    std::ifstream f(path);
    json j = json::parse(f);
    LevelDef def;
    def.id              = j["id"].get<std::string>();
    def.gamemode        = j["gamemode"].get<std::string>();
    def.backgroundAsset = j["background"].get<std::string>();
    def.musicAsset      = j["music"].get<std::string>();
    def.telegraphSeconds = j.value("telegraphSeconds", 1.5f);

    for (auto& w : j["spawnWindows"]) {
        SpawnWindow win;
        win.startSeconds         = w["startSeconds"].get<float>();
        win.endSeconds           = w["endSeconds"].get<float>();
        win.maxConcurrent        = w["maxConcurrent"].get<int>();
        win.spawnIntervalSeconds = w["spawnIntervalSeconds"].get<float>();
        for (auto& et : w["enemyTypes"]) {
            win.enemyTypes.push_back(et.get<std::string>());
        }
        def.spawnWindows.push_back(std::move(win));
    }

    for (auto& o : j["objectives"]) {
        ObjectiveConfig oc;
        oc.type = o["type"].get<std::string>();
        if (o.contains("killTarget"))     oc.killTarget     = o["killTarget"].get<int>();
        if (o.contains("surviveSeconds")) oc.surviveSeconds = o["surviveSeconds"].get<float>();
        if (o.contains("maxKills"))       oc.maxKills       = o["maxKills"].get<int>();
        def.objectives.push_back(oc);
    }

    return def;
}

} // namespace DataLoader
