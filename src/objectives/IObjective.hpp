#pragma once
#include <string>

// Interface for a single win condition. Objectives are composable — a level may require
// one or multiple to all complete (AND logic). See architecture.md §8 Objectives.
class IObjective {
public:
    virtual ~IObjective() = default;

    // Called every gameplay frame.
    // dt: simDt (tick-speed-scaled). killsDelta: enemies killed this frame (usually 0 or 1).
    virtual void Update(float dt, int killsDelta) = 0;

    virtual bool IsComplete() const = 0;

    // Optional failure state (e.g. "kill fewer than N"). Default: never fails.
    virtual bool IsFailed() const { return false; }

    // Full description for the briefing screen (e.g. "Kill 10 enemies").
    virtual std::string GetDescription() const = 0;

    // Short display string shown on HUD (e.g. "Kills: 3 / 10" or "Survive: 12.5s").
    virtual std::string GetStatusText() const = 0;

    // Reset to initial state (called on level restart).
    virtual void Reset() = 0;
};
