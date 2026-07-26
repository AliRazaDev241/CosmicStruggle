#pragma once
#include "Scene.hpp"

class MenuScene : public IScene {
public:
    SceneType Update(float dt, const IInputProvider& input) override;
    void Draw() override;
};
