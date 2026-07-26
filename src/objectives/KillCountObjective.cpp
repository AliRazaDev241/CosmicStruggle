#include "KillCountObjective.hpp"
#include <string>

KillCountObjective::KillCountObjective(int killTarget)
    : target(killTarget), kills(0) {}

void KillCountObjective::Update(float /*dt*/, int killsDelta) {
    kills += killsDelta;
}

bool KillCountObjective::IsComplete() const {
    return kills >= target;
}

std::string KillCountObjective::GetDescription() const {
    return "Kill " + std::to_string(target) + " enemies.";
}

std::string KillCountObjective::GetStatusText() const {
    return "Kills: " + std::to_string(kills) + " / " + std::to_string(target);
}

void KillCountObjective::Reset() {
    kills = 0;
}
