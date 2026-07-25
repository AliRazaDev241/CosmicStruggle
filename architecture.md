# Cosmic Struggle — Architecture Document

Companion to `prd.md`. This document defines *how* the game is built: module boundaries, data flow, folder structure, and the conventions an agent (or you) should follow so the codebase stays modular as features are added.

Guiding rule: **if adding a new weapon, enemy, or level ever requires editing C++ code, the architecture has failed.** New content should be new data files. New *behaviors* (a genuinely new movement/attack pattern) are the only thing that legitimately requires new code, and even that should be a new small class registered into an existing system, not a change to existing classes.

---

## 1. Tech Stack

| Concern | Choice | Why |
|---|---|---|
| Language | C++17 | already the codebase's language |
| Rendering/Input/Audio | Raylib | already in use; supports Windows and Android from one codebase |
| Build system | **CMake** (replacing the current raw Makefile + hand-set VSCode `launch.json`) | raylib's own CMake setup supports both desktop and Android NDK targets; far easier for an agent to reason about and extend than hand-maintained Makefiles |
| Data format | JSON (`nlohmann/json`, header-only) | human-editable, agent-editable, no custom parser to maintain |
| Collision | **Raylib's built-in functions** (`CheckCollisionCircles`, `CheckCollisionRecs`, `CheckCollisionPointRec`, etc.) | you rebuilt these from scratch last time not knowing they existed — don't reinvent them again. Custom code is only needed for hitbox *shape/scale rules* (Section 6), not the intersection math itself |

---

## 2. Folder Structure

```
CosmicStruggle/
├── legacy/                       ← original assignment code, reference only
│   ├── README.md                 (explains: not built, not extended — see below)
│   ├── main.cpp
│   ├── bullet.hpp / bullet.cpp
│   └── enemy.hpp / enemy.cpp
├── CMakeLists.txt
├── assets/
│   ├── art/
│   │   ├── player/            (Lucy_idle.png, Lucy_skin_<name>.png ...)
│   │   ├── enemies/           (one folder per enemy id)
│   │   ├── weapons/           (one folder per weapon id)
│   │   ├── projectiles/
│   │   ├── ui/
│   │   └── worlds/            (planet/background art per world id)
│   └── audio/
│       ├── sfx/
│       └── music/
├── data/                       ← this is where new content gets added, not src/
│   ├── weapons/*.json
│   ├── enemies/*.json
│   ├── worlds.json
│   └── levels/<world_id>/<level_id>.json
├── src/
│   ├── main.cpp                 (thin: init window, own the App, run loop)
│   ├── core/
│   │   ├── App.hpp/.cpp         (top-level state machine: owns current Scene)
│   │   ├── Constants.hpp        (all tunable constants, namespaced — see §7)
│   │   └── Time.hpp             (delta time helpers)
│   ├── platform/
│   │   ├── InputProvider.hpp    (interface: GetAimPosition, IsPrimaryFire, IsSecondaryFire, IsAbility)
│   │   ├── MouseKeyboardInput.cpp
│   │   ├── TouchInput.cpp
│   │   └── PlatformCapabilities.hpp (SupportsSecondaryWeapons(), SupportsAbilities(), ...)
│   ├── scenes/
│   │   ├── Scene.hpp            (interface: Update, Draw, OnEnter, OnExit)
│   │   ├── LoadingScene.cpp
│   │   ├── MenuScene.cpp
│   │   ├── WorldSelectScene.cpp
│   │   ├── LevelSelectScene.cpp
│   │   ├── ShopScene.cpp
│   │   ├── SettingsScene.cpp
│   │   ├── GameplayScene.cpp    (hosts the active GameMode)
│   │   └── PauseOverlay.cpp     (overlay, not a full scene swap)
│   ├── entities/
│   │   ├── Entity.hpp           (position, rotation, alive flag, sprite ref)
│   │   ├── Player.hpp/.cpp
│   │   ├── Enemy.hpp/.cpp       (generic — driven entirely by EnemyDef)
│   │   └── Projectile.hpp/.cpp  (generic — driven entirely by ProjectileDef)
│   ├── behaviors/
│   │   ├── IMovementBehavior.hpp
│   │   ├── ChaseBehavior.cpp
│   │   ├── BounceBehavior.cpp
│   │   ├── KeepDistanceBehavior.cpp
│   │   ├── IAttackBehavior.hpp
│   │   ├── StraightShotAttack.cpp
│   │   ├── RadialBurstAttack.cpp
│   │   └── ProximityExplodeAttack.cpp
│   ├── gamemodes/
│   │   ├── IGameMode.hpp        (Update, Draw, CheckObjectives, spawn loop hook)
│   │   ├── StandardMode.cpp
│   │   ├── DodgeMode.cpp
│   │   ├── BossMode.cpp
│   │   ├── RunnerMode.cpp
│   │   ├── DefendMode.cpp
│   │   └── SurvivorsMode.cpp
│   ├── objectives/
│   │   ├── IObjective.hpp
│   │   ├── KillCountObjective.cpp
│   │   ├── SurviveTimeObjective.cpp
│   │   ├── MaxKillsObjective.cpp
│   │   └── ReachEndObjective.cpp
│   ├── data/
│   │   ├── WeaponDef.hpp        (struct, mirrors weapon JSON schema)
│   │   ├── EnemyDef.hpp
│   │   ├── LevelDef.hpp
│   │   ├── WorldDef.hpp
│   │   └── DataRegistry.hpp/.cpp (loads all JSON at startup, exposes lookups by id)
│   ├── systems/
│   │   ├── CollisionSystem.cpp  (thin wrapper choosing circle/rect per hitbox rule)
│   │   ├── SpawnSystem.cpp      (reads level's spawn timeline, telegraphs, instantiates)
│   │   └── CameraSystem.cpp     (virtual-resolution scaling, see §8)
│   ├── economy/
│   │   ├── SaveData.hpp/.cpp    (currency, unlocked worlds/levels, owned items — local JSON)
│   │   └── Settings.hpp/.cpp    (audio levels, resolution, fps cap — local JSON)
│   ├── ui/
│   │   ├── Button.cpp, Panel.cpp, ScrollRow.cpp (world/level selector strip), HUD.cpp
│   └── audio/
│       └── AudioManager.hpp/.cpp (per-channel volume, respects Settings)
├── lib/                          (raylib binaries, as before)
└── build/                        (gitignored)
```

Migration note: your current `bullet.hpp/.cpp` → `Projectile` (generalized, data-driven instead of hardcoded speed/size). Your current `enemy.hpp/.cpp` → `Enemy` (generalized, behavior-composed instead of one hardcoded chase). Your current `main.cpp` gets gutted down to window init + `App` ownership; everything else moves into scenes/systems.

---

## 3. Dependency Direction (keep this one-way)

```
main.cpp → App → Scene → GameMode → (Entities, Behaviors, Objectives, SpawnSystem)
                                          ↓
                                     DataRegistry (read-only lookups)
                                          ↓
                                   Data structs (WeaponDef, EnemyDef, ...)
```

Rules an agent should follow:
- `entities/` and `behaviors/` never know about `scenes/` or `gamemodes/` — they only receive data (a `Vector2 playerPosition`, a `WeaponDef`) as function arguments, never reach upward to query global scene state.
- `data/` structs have zero raylib dependency beyond `Vector2`/`Color` where unavoidable — they're plain data, loadable/testable without a window open.
- Only `systems/` and `scenes/` are allowed to know about multiple modules at once; everything else stays narrow.

This is what "loosely coupled" means concretely here: a new enemy type should never require touching `GameplayScene.cpp`, only a new JSON file (and, rarely, a new behavior class if the pattern is genuinely new).

---

## 4. Entity Composition (replaces per-type subclassing)

Instead of one `Enemy` class per enemy type, one generic `Enemy` is configured by an `EnemyDef`:

```jsonc
// data/enemies/frog.json
{
  "id": "frog",
  "health": 30,
  "scale": 1.0,
  "speed": 2.0,
  "contactDamage": 10,
  "movement": "chase",              // maps to a registered IMovementBehavior
  "attack": null,                    // unarmed melee-only enemy
  "spriteSheet": "assets/art/enemies/frog/frog_idle.png",
  "hitboxShape": "square",
  "hitboxScaleMultiplier": 1.15      // slightly larger than sprite bounds, per PRD §4
}
```

```jsonc
// data/enemies/turret_drone.json
{
  "id": "turret_drone",
  "health": 15,
  "scale": 0.8,
  "speed": 1.2,
  "movement": "keep_distance",
  "attack": {
    "type": "straight_shot",
    "projectile": "enemy_bolt",
    "fireIntervalSeconds": 1.5
  },
  "spriteSheet": "assets/art/enemies/turret_drone/idle.png"
}
```

A tank is just a `frog.json`-shaped file with high `health`, large `scale`, low `speed`. A glass cannon flips that. No new code for either.

`movement` and `attack` string keys are resolved through a small registry (`std::unordered_map<std::string, IMovementBehavior*>`), so adding a genuinely new pattern means writing one behavior class and adding one registry line — not touching `Enemy` itself.

---

## 5. Weapons & Projectiles

```jsonc
// data/weapons/shotgun.json
{
  "id": "shotgun",
  "projectile": "shotgun_pellet",
  "projectileSpeed": 14,
  "recoilForce": 6.0,
  "fireRateSeconds": 0.9,
  "reloadTimeSeconds": 1.2,
  "pelletCount": 5,
  "spreadAngleDegrees": 25,
  "range": 400
}
```

```jsonc
// data/projectiles/shotgun_pellet.json
{
  "id": "shotgun_pellet",
  "scale": 0.6,
  "damage": 8,
  "destructible": false,
  "hitboxShape": "square",
  "hitboxScaleMultiplier": 1.2
}
```

`Weapon` is one class that reads a `WeaponDef` and spawns N `Projectile`s (each configured by a `ProjectileDef`) on fire, applying `recoilForce` to the player. Uzi's burst-fire and pistol's single-shot are the *same* class with different `fireRateSeconds`/`pelletCount` — no per-weapon subclass.

---

## 6. Hitboxes

Central rule, implemented once in `CollisionSystem`, used everywhere:

```
effectiveHitbox = baseSpriteBounds * entity.hitboxScaleMultiplier
shape = entity.hitboxShape   // "square" for everything per PRD, kept configurable regardless
```

Because scale lives on the `EnemyDef`/`ProjectileDef`, resizing an enemy (e.g. a boss phase that grows) automatically resizes its hitbox — no separate hitbox-sync code path to forget.

---

## 7. Constants & Config

Two tiers, deliberately kept separate:

- **`core/Constants.hpp`** — compile-time tuning values that aren't meant to be player- or save-adjustable (base gravity, default recoil damping, screen margin size for the safe box, UI layout constants). Namespaced, e.g. `namespace GameConstants { constexpr float BASE_GRAVITY = 0.005f; constexpr float SAFE_BOX_MARGIN = 40.0f; }`. This directly satisfies "store values separately in constants so changing things doesn't require digging into code."
- **`economy/Settings.hpp`** — runtime, player-adjustable, persisted to a local JSON save (volume levels, resolution, fps cap, keybinds later if added).

Gameplay tuning that's *per-weapon/enemy/level* lives in `data/`, not in `Constants.hpp` — constants are for global/system values only, to avoid the file becoming a dumping ground.

---

## 8. Resolution & Scaling (Windows settings requirement)

Render the game to a fixed **virtual resolution** `RenderTexture2D` (e.g. 1280×800, matching your current base), then blit that texture to the actual window size at runtime, scaled to fit while preserving aspect ratio (letterbox/pillarbox as needed). This is the standard raylib pattern and means every gameplay/UI coordinate in the codebase is written once, against the virtual resolution, regardless of the player's actual monitor/resolution setting — avoids "weird behavior on different resolutions" by construction rather than by per-screen special-casing.

---

## 9. Input Abstraction

```cpp
class IInputProvider {
public:
  virtual Vector2 GetAimPosition() const = 0;
  virtual bool IsPrimaryFirePressed() const = 0;
  virtual bool IsSecondaryFirePressed() const = 0;   // no-op on Android
  virtual bool IsAbilityPressed() const = 0;          // no-op on Android
};
```

`GameplayScene` and `Weapon` code only ever talk to `IInputProvider` — never to `IsMouseButtonPressed`/`GetTouchPosition` directly. `PlatformCapabilities::SupportsSecondaryWeapons()` gates whether the Shop even offers secondary weapons/abilities for purchase on the current platform, keeping the PC-only feature decision (PRD §10.4) enforced in one place instead of scattered `#ifdef`s.

---

## 10. Save System (local-only, no accounts)

Per PRD §10.2: no Firebase, no accounts, no cloud, no cross-platform sync. Windows and Android each keep an entirely independent local save. Still worth defining behind a small interface — not because a cloud backend is planned, but because it keeps `SaveData` reads/writes in one place instead of scattered file I/O:

```cpp
class ISaveBackend {
public:
  virtual SaveData Load() = 0;
  virtual void Save(const SaveData&) = 0;
};
class LocalJsonSaveBackend : public ISaveBackend { /* the only implementation — both platforms */ };
```

Everything else in the game talks to `ISaveBackend`, never touches the filesystem directly. If cloud/accounts are ever reconsidered far down the line, it's a second class implementing the same interface — but nothing in the current plan should be built anticipating that.

---

## 11. Build System

- `CMakeLists.txt` at root, with raylib as a fetched/vendored dependency.
- Desktop target: standard CMake build (Windows/Linux/macOS).
- Android target: CMake + Android NDK/Gradle wrapper (raylib's own Android CMake support, or the community `raymob` template if you want AdMob/Play Games hooks pre-wired later).
- One `data/` and `assets/` tree shared by both targets; Android build packages them into the APK/AAB, desktop reads them from disk relative to the executable.

---

## 11a. `legacy/` Folder

The original C&P-105 assignment code (`main.cpp`, `bullet.hpp/.cpp`, `enemy.hpp/.cpp`) lives in `legacy/` at the repo root, versioned in git but **excluded from `CMakeLists.txt`** — it never compiles as part of the actual game. It exists purely as a reference for Phase 1 of the roadmap (porting existing recoil/movement/collision math faithfully before adding anything new). `legacy/README.md` should state plainly: reference only, not built, not extended, not imported from — so an agent doesn't mistake it for live code or start editing it.

## 12. Migration Plan (from current 5 files)

1. Stand up the new folder skeleton + CMake build producing an empty window.
2. Port `Player` movement/recoil math into `entities/Player.cpp`, reading `GameConstants` instead of local hardcoded floats.
3. Port `Bullet` → generic `Projectile` + one `ProjectileDef` JSON matching current behavior exactly (regression check: game should feel identical).
4. Port `Enemy` → generic `Enemy` + `ChaseBehavior` + one `EnemyDef` JSON (the current frog/blob become two JSON files, not two classes).
5. Wrap existing `main.cpp` loop logic into `GameplayScene` + `StandardMode`, with a single hardcoded `LevelDef` matching current gameplay.
6. Only after 1-5 behave identically to the current build: add scenes (Menu, Loading, Pause), then the second gamemode, then data-driven level loading from `data/levels/`.

Do not build Shop/Currency/Auth/Ads until step 6's loop is confirmed fun and stable — see PRD §11 (MVP).

---

## 13. Naming Conventions

- JSON `id` fields: `snake_case`, must match the folder/file name they live in (`enemies/turret_drone.json` → `"id": "turret_drone"`).
- C++ classes: `PascalCase`; interfaces prefixed `I` (`IMovementBehavior`).
- Asset files: `<entity_id>_<state>.png` (e.g. `frog_idle.png`, `frog_hit.png`), all at 64×64 base per PRD §9.
- One weapon/enemy/projectile per JSON file, one file per id — never multiple definitions in one file — so an agent (or you) can locate and edit exactly one thing without scanning a large shared file.
