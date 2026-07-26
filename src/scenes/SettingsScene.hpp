#pragma once
#include "Scene.hpp"

class SettingsScene : public IScene {
public:
    SettingsScene();
    SceneType Update(float dt, const IInputProvider& input) override;
    void Draw() override;
    void OnEnter() override;
private:
    int masterVolume = 100;
};
