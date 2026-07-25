#pragma once

namespace GameConstants {
    constexpr int   SCREEN_WIDTH      = 1280;
    constexpr int   SCREEN_HEIGHT     = 800;
    constexpr float BASE_GRAVITY      = 0.05f;   // per-frame; multiplied by difficultyMultiplier at call site
    constexpr int   PLAYER_SIZE       = 20;       // bounding-box half-width used by isDeadChecker
    constexpr float PLAYER_HIT_RADIUS = 15.0f;   // radius for player-enemy contact collision
    constexpr int   BORDER_THICKNESS  = 8;        // decorative kill-box border width (px)
    constexpr float IDLE_SPIN_SPEED   = 0.35f;   // degrees/frame; always active, no game-state guard
    constexpr float SAFE_BOX_MARGIN   = 40.0f;   // px; edge band within which aim is pushed outward
}
