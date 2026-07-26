#pragma once
#include "IObjective.hpp"

// Complete when totalKills >= killTarget.
class KillCountObjective : public IObjective {
public:
    explicit KillCountObjective(int killTarget);
    void        Update(float dt, int killsDelta) override;
    bool        IsComplete() const override;
    std::string GetDescription() const override;
    std::string GetStatusText() const override;
    void        Reset() override;
private:
    int target;
    int kills = 0;
};
