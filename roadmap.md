# Cosmic Struggle — Roadmap

Ordered, checkable build phases. This is the doc you and the agent work through day to day; `prd.md` and `architecture.md` shouldn't need to change as you check things off here.

Rule: don't start a phase until the previous one is genuinely done and the game still runs. Each phase should leave you with something playable, not something half-wired.

---

## Phase 0 — Foundation (no gameplay changes yet)

- [ ] Set up new folder structure per `architecture.md` §2.
- [ ] Replace Makefile/manual VSCode config with CMake (desktop target only for now).
- [ ] Vendor `nlohmann/json`.
- [ ] Confirm empty window + raylib init builds and runs on Windows.

## Phase 1 — Port existing gameplay 1:1 (regression target, not new features)

- [ ] `Player` entity: port movement/recoil math from current `main.cpp`, values pulled from `GameConstants` instead of local hardcoded floats.
- [ ] `Projectile` (generalized `Bullet`) + one `ProjectileDef` JSON reproducing current bullet behavior exactly.
- [ ] `Enemy` (generalized) + `ChaseBehavior` + one `EnemyDef` JSON reproducing current frog/blob behavior.
- [ ] `Weapon` class + one `WeaponDef` JSON (pistol) reproducing current recoil/fire behavior.
- [ ] `CollisionSystem` using raylib's built-in `CheckCollisionCircles`/`CheckCollisionRecs`, replacing the from-scratch math.
- [ ] Safe box (edge-assist) implemented per PRD §4 — this is new relative to the original assignment, add it here since it's foundational to feel, not a later polish item.
- [ ] **Checkpoint: game feels identical to (or better than, with the safe box) the original assignment build.** Don't proceed until this is true.

## Phase 2 — Scene structure

- [ ] `Scene` interface + `App` state machine.
- [ ] `LoadingScene`, `MenuScene` (Play button only for now — stub Endless/Report Bug/Settings), `GameplayScene`, `PauseOverlay`.
- [ ] Virtual-resolution rendering (`CameraSystem`) wired in now, even though only one resolution is used yet — cheaper to add before more screens exist than after.
- [ ] **Checkpoint: Menu → Play → Gameplay → Pause → Resume/Quit all work.**

## Phase 3 — Data-driven single level (prove the pipeline before scaling content)

- [ ] `LevelDef` JSON schema + `SpawnSystem` reading a spawn timeline with warning telegraphs.
- [ ] `IObjective` + `KillCountObjective`, `SurviveTimeObjective`.
- [ ] `StandardMode` gamemode wired to read a `LevelDef`.
- [ ] One real level defined entirely in JSON — no hardcoded gameplay values left in `GameplayScene`.
- [ ] **Checkpoint: adding a second level requires only a new JSON file, zero C++ changes.** If this isn't true, fix the pipeline before adding content.

## Phase 4 — MVP content pass (per PRD §11)

- [ ] Second weapon: Shotgun (`WeaponDef` only).
- [ ] Two more enemy types: keep-distance/shooter (`KeepDistanceBehavior` + `StraightShotAttack`), bouncer (`BounceBehavior`).
- [ ] `MaxKillsObjective`, `ReachEndObjective` if used by MVP levels.
- [ ] 5 levels, 1 world, Standard gamemode only.
- [ ] Settings scene: audio channels only (resolution/fps can wait for Phase 7).
- [ ] **Not this phase, backlog note:** interactive menu background (player drifting behind menu buttons, invincible, no gravity, soft boundary collision) — design documented in `prd.md` §3. Pick this up as a polish item once the MVP checkpoint below is confirmed fun, not before. Requires `Player` `invincible`/`gravityEnabled` flags and a soft-boundary collision mode, neither of which exist yet.
- [ ] **Checkpoint: this is the MVP from PRD §11. Playtest it — with yourself and at least one other person — before continuing. If the core loop isn't fun here, fix that before adding scope, not after.**

## Phase 5 — World/Level selectors + progression shell

- [ ] `SaveData` (local JSON): unlocked worlds/levels, per-level best-clear flag for reduced-repeat-reward logic.
- [ ] `WorldSelectScene`, `LevelSelectScene` (scrollable rows).
- [ ] Difficulty selector (recoil/gravity/reward multipliers).
- [ ] World unlock rule implemented (decide the open question from PRD §10.5 before this phase, not during).

## Phase 6 — Remaining gamemodes (one at a time, each with its own checkpoint)

- [ ] Dodge mode.
- [ ] Boss mode (start with one boss, one phase, before attempting multi-phase).
- [ ] Runner mode.
- [ ] Defend mode.
- [ ] Survivors/Endless mode (largest scope item — do last, after the others have proven the pattern).
  - **Pre-requisite:** re-verify `SpawnSystem` pool trim behaviour at 20+ minute session length before implementing. Phase 3 trim logic removes dead instances on window transition (keeps ≤ 2 buffer per type); confirm this is sufficient for Survivors' unbounded wave escalation, or replace with an explicit pool-size cap before this mode is built.

## Phase 7 — Meta systems

- [ ] Currency, Shop scene, weapon/skin purchases.
- [ ] Secondary weapons + abilities (Windows-only, gated via `PlatformCapabilities`).
- [ ] Resolution + FPS settings (Windows) — extends the Phase 4 audio-only Settings scene with resolution, FPS cap, and VSync controls. Requires `economy/Settings.hpp/.cpp` persistence (built in Phase 5) to already be in place.
- [ ] Mobile settings content — undecided until Android work is closer; resolution/FPS concepts don't apply on a fixed device screen, so this needs its own design pass rather than reusing the Windows settings screen as-is.
- [ ] Report-a-bug flow (even if it's just "open a form URL" or writes a local log to send manually).

## Phase 8 — Android

- [ ] `TouchInput` implementation of `IInputProvider`.
- [ ] Android CMake/NDK build producing a runnable APK.
- [ ] Content parity pass for whichever levels/worlds are ready by this point (Android doesn't need to lag behind Windows content-wise, just feature-wise per PRD §3).
- [ ] Play Store packaging (AAB, 64-bit, target API level) per earlier discussion in this chat.

---

## Explicitly not scheduled

Auth, cloud save, ads, achievements, cross-platform progress sync — cut per PRD §10.2. Don't add a phase for these unless that decision is revisited in the PRD first.
