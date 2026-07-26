#pragma once

class IInputProvider;

enum class SceneType {
    None,
    Loading,
    Menu,
    Settings,
    Gameplay,
    Quit,
    PushSettings,
    Pop
};

class IScene {
public:
    virtual ~IScene() = default;

    virtual void OnEnter() {}
    virtual void OnExit() {}

    // Returns the next SceneType if a transition is requested, or SceneType::None to stay
    virtual SceneType Update(float dt, const IInputProvider& input) = 0;
    virtual void Draw() = 0;
};
