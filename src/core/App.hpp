#pragma once
#include <memory>
#include <string>
#include "../scenes/Scene.hpp"
#include "../systems/CameraSystem.hpp"
#include "../platform/MouseKeyboardInput.hpp"
#ifdef DEBUG_TOOLS_ENABLED
#include "../scenes/DebugMenuOverlay.hpp"
#endif

class App {
public:
    App();
    ~App();

    void RunLoop();

private:
    void ChangeScene(SceneType type);

    std::unique_ptr<IScene> currentScene;
    CameraSystem cameraSystem;
    MouseKeyboardInput inputProvider;

#ifdef DEBUG_TOOLS_ENABLED
    bool isDebugMenuOpen = false;
    std::string debugToastMsg;
    float debugToastTimer = 0.0f;
#endif
};
