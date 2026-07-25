# AGENTS.md — Cosmic Struggle

Standing instructions for any agent working in this repository. Read this in full before any task, every session — context does not persist between sessions on its own.

## Read first, always

Before starting any task, read:
1. `prd.md` — what the game is and why.
2. `architecture.md` — how the code is structured.
3. `roadmap.md` — the current phase and its checkpoint.

Do not propose or implement anything that contradicts these without flagging the conflict first.

## Scope discipline

- Work strictly within the **current roadmap phase** unless explicitly told otherwise. Do not start the next phase's items "while you're in there," even if related.
- If a task seems to require work outside the current phase, **stop and ask** rather than expanding scope silently.
- If you think a roadmap phase should be reordered, split, or changed, say so and explain why — don't just do it.

## Architecture rules (non-negotiable)

- New weapons, enemies, projectiles, and levels are **data** (`data/*.json`), never new C++ classes. If a request would require editing engine code (`src/`) to add a piece of content, stop and flag it — that means the data schema is missing something, not that a new class is needed.
- New *behaviors* (a genuinely novel movement/attack pattern with no existing equivalent) are the one legitimate exception — even then, add one small class to the appropriate registry (`behaviors/`), don't modify unrelated existing classes to shoehorn it in.
- Respect the dependency direction in `architecture.md` §3: entities/behaviors never reach upward into scenes/gamemodes; they only receive data as arguments.
- Constants belong in `core/Constants.hpp` only if they're global/system-level. Per-weapon/enemy/level tuning belongs in `data/`, not in code.

## `legacy/` folder

- Never edit, extend, or build anything in `legacy/`. It is reference-only for porting original gameplay feel during Phase 1.
- Never import from `legacy/` into `src/`. Port logic by rewriting it into the new architecture, not by including the old files.

## No cloud, no accounts

- No Firebase, no login/auth, no cloud save, no ads, no achievements, no cross-platform sync. Windows and Android are both fully local. Do not add dependencies or scaffolding for any of this unless `prd.md` is explicitly updated first to reverse this decision.

## Platform rules

- Secondary weapons and abilities (right-click / keyboard / middle-click) are **Windows-only** by design, not a temporary limitation. Gate them through `PlatformCapabilities`, not scattered `#ifdef`s.
- All gameplay/UI code should go through `IInputProvider`, never call raylib input functions (`IsMouseButtonPressed`, `GetTouchPosition`, etc.) directly outside the platform layer.

## Process

- Stop at the end of each roadmap checkpoint and report what was done, rather than continuing into the next checkpoint unprompted.
- When a plan/task list is generated before coding, wait for explicit approval before implementing — don't treat plan generation as implicit permission to proceed.
- Flag any point where you had to make an assumption instead of following something explicit in `prd.md`/`architecture.md`/`roadmap.md`. Don't silently fill gaps in a way that would be hard to notice later.

## Naming & style

- Follow `architecture.md` §13 exactly: `snake_case` JSON ids matching filenames, `PascalCase` C++ classes, `I`-prefixed interfaces, one definition per JSON file.
