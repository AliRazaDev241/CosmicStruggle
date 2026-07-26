#pragma once
#include "Scene.hpp"

class LoadingScene : public IScene {
public:
    void OnEnter() override;
    SceneType Update(float dt, const IInputProvider& input) override;
    void Draw() override;

private:
    float timer = 0.0f;
};
