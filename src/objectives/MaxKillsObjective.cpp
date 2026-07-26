#include "MaxKillsObjective.hpp"
#include <sstream>

MaxKillsObjective::MaxKillsObjective(int maxKills) : target(maxKills) {}

void MaxKillsObjective::Update(float /*dt*/, int killsDelta) {
    kills += killsDelta;
}

bool MaxKillsObjective::IsComplete() const {
    // Constraint-only objective: always returns true for completion.
    // Relies on another objective to actually complete the level.
    return true; 
}

bool MaxKillsObjective::IsFailed() const {
    return kills > target;
}

std::string MaxKillsObjective::GetDescription() const {
    std::ostringstream ss;
    ss << "Max Kills Allowed: " << target;
    return ss.str();
}

std::string MaxKillsObjective::GetStatusText() const {
    std::ostringstream ss;
    ss << "Kills: " << kills << " / " << target;
    return ss.str();
}

void MaxKillsObjective::Reset() {
    kills = 0;
}
