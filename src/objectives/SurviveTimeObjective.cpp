#include "SurviveTimeObjective.hpp"
#include <cstdio>
#include <string>

SurviveTimeObjective::SurviveTimeObjective(float surviveSeconds)
    : targetSeconds(surviveSeconds), elapsed(0.0f) {}

void SurviveTimeObjective::Update(float dt, int /*killsDelta*/) {
    elapsed += dt;
}

bool SurviveTimeObjective::IsComplete() const {
    return elapsed >= targetSeconds;
}

std::string SurviveTimeObjective::GetDescription() const {
    char buf[64];
    snprintf(buf, sizeof(buf), "Survive for %.0f seconds.", targetSeconds);
    return std::string(buf);
}

std::string SurviveTimeObjective::GetStatusText() const {
    float remaining = targetSeconds - elapsed;
    if (remaining < 0.0f) remaining = 0.0f;
    char buf[64];
    snprintf(buf, sizeof(buf), "Survive: %.1fs", remaining);
    return std::string(buf);
}

void SurviveTimeObjective::Reset() {
    elapsed = 0.0f;
}
