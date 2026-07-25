#pragma once

// Dev-only visualization toggles — not gameplay tuning, never shipped.
// All constexpr bool: dead branches compile away at any optimisation level.
namespace DebugConfig {
    constexpr bool SHOW_HITBOXES = true;  // circle outlines around player, enemies, projectiles
    constexpr bool SHOW_SAFE_BOX = true;  // shaded band along all four screen edges
    constexpr bool SHOW_FPS      = true;  // DrawFPS overlay (replaces legacy's always-on DrawFPS)
}
