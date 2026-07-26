#pragma once
#include "IObjective.hpp"

// Complete when elapsed simDt >= surviveSeconds.
// Uses simDt so TICK_SPEED in debug mode correctly fast-forwards survival.
class SurviveTimeObjective : public IObjective {
public:
    explicit SurviveTimeObjective(float surviveSeconds);
    void        Update(float dt, int killsDelta) override;
    bool        IsComplete() const override;
    std::string GetDescription() const override;
    std::string GetStatusText() const override;
    void        Reset() override;
private:
    float targetSeconds;
    float elapsed = 0.0f;
};
