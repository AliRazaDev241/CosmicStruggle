# legacy/

This is the original **Cosmic Struggle** submission for the C&P-105 (Computer & Programming) class assignment — the 5-file Raylib/C++ version this project is being rebuilt from.

**Status: reference only.**

- This code is **not** part of the build. It is not referenced in `CMakeLists.txt` and should never be compiled as part of the actual game.
- Do **not** edit, extend, or import from these files. If a change is needed here, something has gone wrong — the real game lives in `src/`.
- This exists so the exact recoil/movement/collision math and overall feel can be ported faithfully during **Phase 1** of `roadmap.md`, and so it isn't lost by being deleted or left behind in an old commit no one can find.

## Contents

- `main.cpp` — original game loop, all gameplay logic, window/audio setup.
- `bullet.hpp` / `bullet.cpp` — original `Bullet` class.
- `enemy.hpp` / `enemy.cpp` — original `Enemy` class.

## Context

Built for the "Graphic Games Component" task of the C&P-105 Complex Engineering Problem, by Ali Raza, Taha Mirza, Muhammad Umer, and Affaq Ali. Full asset credits and original project write-up are kept separately (assignment report), not duplicated here.

See `../prd.md`, `../architecture.md`, and `../roadmap.md` for the rebuild this legacy code is feeding into.
