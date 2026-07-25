# Cosmic Struggle

Lucy is an astronaut stranded in space with nothing but a gun. Every shot recoils her body — the same recoil that lets her fight is the only thing that lets her move. Aiming *is* movement.

A top-down, zero-gravity, recoil-propulsion shooter built with [Raylib](https://www.raylib.com/) in C++. This is a ground-up rebuild of a class assignment prototype into a modular, extensible codebase.

## Status

Early rebuild in progress. See `roadmap.md` for current phase.

## Docs

Read these in order before touching code:

- **[`prd.md`](./prd.md)** — what the game is: mechanics, screens, gamemodes, weapons, enemies, and the design decisions behind them.
- **[`architecture.md`](./architecture.md)** — how the code is structured: folder layout, module boundaries, data-driven content conventions.
- **[`roadmap.md`](./roadmap.md)** — the phased build order, with checkpoints. This is the day-to-day working doc.
- **[`legacy/README.md`](./legacy/README.md)** — about the original assignment code kept for reference. Not part of the build.

## Platforms

- **Windows** (primary) — mouse + keyboard, full feature set.
- **Android** — touch, reduced feature set (primary weapon only; see `prd.md` §10.4 for why).

## Building

_(Fill in once the CMake setup from `roadmap.md` Phase 0 is complete.)_

```
# placeholder — update once build system is in place
mkdir build && cd build
cmake ..
cmake --build .
```

## Adding content

New weapons, enemies, and levels should be data (`data/*.json`), not new C++ classes — see `architecture.md` §4–5 for schema examples. If adding a weapon/enemy/level requires editing engine code, something's off; check the architecture doc before writing new classes.

## Credits

Original art/audio asset credits from the class assignment are preserved in `legacy/README.md` and the original project report. Update this section as new assets are added or swapped during the rebuild.
