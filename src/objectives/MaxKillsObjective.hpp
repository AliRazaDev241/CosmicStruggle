#pragma once
#include "IObjective.hpp"

// Fails if totalKills > maxKills. Never "completes" on its own, always acts as a constraint.
class MaxKillsObjective : public IObjective {
public:
    explicit MaxKillsObjective(int maxKills);
    void        Update(float dt, int killsDelta) override;
    bool        IsComplete() const override;
    bool        IsFailed() const override;
    std::string GetDescription() const override;
    std::string GetStatusText() const override;
    void        Reset() override;
private:
    int target;
    int kills = 0;
};
