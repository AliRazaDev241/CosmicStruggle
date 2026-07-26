#pragma once

// Dev-only visualization toggles — not gameplay tuning, never shipped.
namespace DebugConfig {
#ifdef DEBUG_TOOLS_ENABLED
    inline bool DEBUG_MODE_ENABLED = false; // Overall runtime gate for debug keys
    inline bool SHOW_HITBOXES = false;  // circle outlines around player, enemies, projectiles
    inline bool SHOW_SAFE_BOX = false;  // shaded band along all four screen edges
    inline bool SHOW_FPS      = false;  // DrawFPS overlay (replaces legacy's always-on DrawFPS)
    inline float TICK_SPEED   = 1.0f;  // Gameplay sim speed multiplier
#else
    constexpr bool SHOW_HITBOXES = false;
    constexpr bool SHOW_SAFE_BOX = false;
    constexpr bool SHOW_FPS      = false;
    constexpr float TICK_SPEED   = 1.0f;
    constexpr bool DEBUG_MODE_ENABLED = false;
#endif
}
