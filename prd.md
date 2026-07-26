# Cosmic Struggle — Product Requirements Document

Status: Draft v1
Origin: Reboot of a C&P-105 class assignment (Raylib/C++, 5 files) into a real, shippable, extensible game.
Author: Ali Raza (+ agent-assisted development)

---

## 1. Vision

Lucy, an astronaut, is stranded in space with nothing but a gun. Every shot she fires recoils her body — the same recoil that lets her fight is the only thing that lets her move. Combat and movement are the same action. The game is a top-down, zero-gravity, recoil-propulsion shooter: you don't move toward danger, you shoot yourself away from it.

**Core pillar:** aiming = movement. Every system (weapons, difficulty, gravity, hitboxes, objectives) should reinforce that tension, not dilute it.

---

## 2. Platforms

| Platform | Input | Feature tier |
|---|---|---|
| Windows (primary) | Mouse + keyboard | Full — secondary weapons (right-click), abilities (keyboard/middle-click), resolution & FPS settings |
| Android | Touch | Reduced — primary weapon only. Secondary weapons/abilities are cut, not adapted, because click *position* is core to the recoil mechanic and virtual buttons would compete with the same screen real estate the player needs to aim with. |

This is an explicit, intentional platform asymmetry — see Section 10 for the argument against trying to port everything 1:1.

---

## 3. Screen Flow

```
Loading Screen ──▶ Main Menu
                       │
        ┌──────────────┼───────────────┬───────────────┐
        ▼              ▼               ▼               ▼
   Play (World      Endless Mode   Report a Bug     Settings
    Selector)                                          │
        │                                    Master / Music / UI /
        ▼                                    Weapons / Notifications
  Level Selector
  (per world, side-scroll, 20 levels)
        │        ┌── Shop (weapons, skins, secondary weapons*, abilities*)
        ├────────┤   *Windows-only
        │        └── Settings (same as above)
        │        └── Difficulty Selector
        ▼
  Loading Screen ──▶ Gameplay ──▶ Pause (Resume / Options / Quit)
                         │
                         ▼
                   Win / Lose ──▶ back to Level Selector
```

- **Loading screen** is reusable — triggered on app launch and on any level launch, for a consistent transition.

**Menu background (design note, not yet implemented — target Phase 4+ polish, after MVP core loop is confirmed):** the player character spawns at a random position inside an invisible zone near the center of the menu screen (excluding button areas), drifting freely — no gravity, invincible, and colliding solidly against the screen boundary (bounces/stays inside) rather than triggering death like in real gameplay. Clicking anywhere outside the buttons fires the currently equipped weapon for visual flavor, with no score/enemies involved. Requires: `Player` gains `invincible` and `gravityEnabled` toggles (reusable later for real gameplay i-frames or other invincibility needs, not menu-only), and a "soft boundary" collision mode distinct from the kill-border logic used in real levels.
- **World Selector**: horizontally scrollable, one planet per world. Planet 1 unlocked by default; each subsequent planet unlocks when the previous is cleared (definition of "cleared" = TBD, see Open Questions).
- **Level Selector**: horizontally scrollable per world, ~20 levels per world. Each level has its own gamemode + objective(s) + enemy roster.
- Both World Selector and Level Selector show: currency (top right), Shop button, Settings button, Difficulty Selector.
- **Difficulty Selector**: higher difficulty = higher recoil force, higher gravity, higher rewards. Replaying an already-cleared level pays out significantly reduced rewards regardless of difficulty (prevents grinding a low-difficulty clear for full reward).

---

## 4. Core Mechanics

- **Recoil-propulsion movement**: clicking/tapping fires a bullet toward the cursor/tap point and pushes the player in the opposite direction. No separate WASD movement — recoil *is* movement.
- **Constant gravity**: the player is always falling and must fire to counteract it, even defensively.
- **Kill box**: a bordered play area; touching the border while not in a safe state ends the run.
- **Safe box (edge-assist)**: a margin band along the screen edges. A click registered inside this band is treated as if it landed further out along the same direction, so a player pinned against the wall can still generate outward recoil instead of being forced to click "into" themselves. Without this, being near the edge is an unavoidable death — this is a fairness/control fix, not a difficulty feature.
- **Forgiving hitboxes**: hitboxes are square and slightly larger than the visual sprite bounds, even for round enemies/bullets, and scale automatically with any per-enemy size multiplier.

---

## 5. Weapons

Data-driven; every weapon is defined by the same attribute set so new ones can be added without new code:

| Attribute | Description |
|---|---|
| `projectileSpeed` | bullet travel speed |
| `recoilForce` | push applied to player on fire |
| `bulletScale` | visual + hitbox size of the projectile |
| `range` / `lifespan` | how far/long the bullet travels before despawning |
| `fireRate` / `reloadTime` | cadence and downtime |
| `pelletCount` / `spreadAngle` | for multi-projectile weapons |
| `damage` | per-pellet or per-hit damage |

Launch weapons:
- **Pistol** — single bullet, moderate recoil, no gimmick. The baseline.
- **Uzi** — low recoil per shot, small bullets, fires in bursts. Rewards spam but with weaker individual pushes.
- **Shotgun** — high recoil, short range, high damage, multiple pellets in a spread.

Windows-only: **secondary weapons** (right-click) and **abilities** (keyboard/middle-click) sold in the shop.

---

## 6. Enemies

Enemies are composed, not subclassed — a data-defined combination of:

- **Stats**: health, size/scale, contact damage, speed.
- **Movement behavior**: chase player, bounce randomly off boundaries, keep-distance-and-shoot, chase-a-target (for Defend mode, target is the crystal, not the player).
- **Attack behavior** (if armed): projectile pattern — straight line (asteroid-style), radial burst (e.g. 6 spikes in a circle), homing, timed proximity explosion (bomb enemies). Each projectile also independently defines whether it's player-destructible.
- **Warning telegraph**: a skull marker appears briefly at the enemy's/obstacle's spawn edge before it enters, in a fixed position that indicates entry point.

This composition should support, without new code: tanks (high HP, high size, slow), glass cannons (low HP, high damage), swarmers (small, fast, low HP), and bosses (large, multi-phase, multiple attack patterns active at once).

---

## 7. Gamemodes

1. **Standard** — fixed arena, enemies spawn from screen edges, objectives must be completed.
2. **Dodge** (Flappy-Bird-style) — asteroids/obstacles enter in straight lines from a screen edge (any of the 4), survive for N seconds.
3. **Boss Fight** — one large enemy per level slot with multiple attack patterns and phases; regular enemies only ever have one.
4. **Runner** (Jetpack Joyride-style) — forced forward progress while killing/dodging, reach an exit.
5. **Defend** — enemies target a crystal instead of the player; crystal's position/exposure is level-designed to be controllable by the player.
6. **Survivors** (Endless Mode only) — large, non-fixed map with hard boundary, escalating enemy waves, pick 1-of-3 power-ups between waves (Brotato-style).

## 8. Objectives

Composable, not exclusive to one gamemode:
- Kill N enemies
- Survive N seconds
- Win without killing more than N enemies
- Reach the end within a time limit

A level can require one objective or a combination (AND logic). Which objectives are valid depends on gamemode (e.g. "reach the end" only makes sense in Runner).

---

## 9. Meta Systems

- **Currency**: earned per level clear, shown top-right on World/Level Selector.
- **Shop**: weapons, player skins, secondary weapons (Windows), abilities (Windows).
- **Settings**: master volume, music volume, UI/system sound, weapon sound (per-channel), notifications toggle; Windows additionally gets resolution and frame rate controls with proper scaling at any resolution/aspect ratio.
- **Accounts / cloud**: **none.** Decided: no Firebase, no login, no cloud save, no cross-platform sync. Windows and Android are both fully local — download, launch, play. Progress does **not** carry over between a PC install and an Android install; they are independent saves. If ads/achievements are added to the Android build later, they'll use standalone Google products (Google Mobile Ads SDK / Play Games Services) rather than Firebase, since neither of those actually requires Firebase as a dependency — but this is explicitly out of scope for now (see Section 11).
- **Asset convention**: fixed 64×64 base resolution for weapons, enemies, and player skins so animation/scaling stays standard across all art, regardless of who supplies the art or when it's swapped.

---

## 10. Open Questions, Risks & Pushback

You asked to be challenged, so here it is, directly:

1. **Scope vs. team size.** This spec describes a mid-size mobile/PC live-service-style game (6 gamemodes, meta-progression, shop, ads, cloud saves, achievements) built from what is currently a 5-file class assignment. That's not a criticism of the vision — it's a real, good idea — but if you try to build all of it before playing any of it, you risk never finishing. **Recommendation:** treat this PRD as the north star, but build to a much smaller MVP first (see Section 11) and prove the core loop is fun before investing in shop/currency/ads/auth at all.

2. **Resolved: no Firebase, no accounts, no cross-platform sync.** This was flagged as a risk in an earlier draft (Firebase's desktop C++ support is officially beta/dev-only, which made it a poor fit for a shipped Windows build anyway) — now moot, since the decision is local-only saves on both platforms with no cloud layer at all. Worth revisiting only if a genuine need for cross-device progress emerges later; not a v1 or v2 concern.

3. **Ads on PC remain unnecessary and out of scope**, consistent with the local-only decision above. If Android monetization is added down the line, it doesn't need Firebase — the Google Mobile Ads SDK and Play Games Services are both usable standalone — but this is deferred, not planned.

4. **Windows-only secondary weapons/abilities is a reasonable call**, but be aware it means Android is a permanently smaller game, not just a control-adapted version — that's a legitimate design decision, just worth being explicit that it's a scope decision, not a temporary limitation to "fix later."

5. **World unlock condition is undefined** — is a world "cleared" when all 20 levels are beaten, or some subset (e.g. beat any N, or beat specific "boss" levels)? This affects pacing a lot and should be pinned down before level content is built.

6. **Difficulty + reduced-repeat-reward interaction** — worth deciding early whether difficulty is selected *before* a run (current spec) or could later support a mid-run scaling mechanic; retrofitting this after gameplay code exists is more expensive than deciding now.

7. **Suggestions you didn't ask for but are worth considering:**
   - A weapon-specific "recoil skill ceiling" (e.g. shotgun rewards precise close-range plays despite being punishing) gives weapon variety actual strategic identity beyond stat differences.
   - Environmental hazards (not just enemies) — space debris fields, gravity wells that pull bullets/enemies — would fit the space setting and give level designers a tool besides enemy composition.
   - Consider a short in-fiction reason Lucy can't just leave (e.g. broken ship, or she's *looking* for something) — gives Endless/world progression narrative texture without needing much extra content.

---

## 11. Suggested MVP (Phase 1) — not in original spec, added for feasibility

To validate the core loop before building meta-systems:
- 1 world, 5 levels, Standard gamemode only.
- 2 weapons (Pistol, Shotgun).
- 3 enemy types (1 chaser, 1 shooter/keep-distance, 1 bouncer).
- Objectives: kill N, survive N seconds.
- No shop, no currency — local settings/progress only. (Auth/ads/cloud saves are not just deferred for MVP — they are cut entirely per Section 10.2; only local save applies at any phase.)
- Windows only; Android build validated for input/build pipeline but not content-complete.

Everything else in this PRD becomes Phase 2+.

---

## 12. Non-Goals (for now)

- Multiplayer/co-op.
- Level editor exposed to players.
- Mod support.
- Full localization (structure for it is fine, translated content is not a v1 goal).
