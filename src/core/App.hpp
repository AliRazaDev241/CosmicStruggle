#pragma once
#include <memory>
#include <string>
#include <vector>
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
    void PushScene(SceneType type);
    void PopScene();

    std::vector<std::unique_ptr<IScene>> sceneStack;
    CameraSystem cameraSystem;
    MouseKeyboardInput inputProvider;

#ifdef DEBUG_TOOLS_ENABLED
    bool isDebugMenuOpen = false;
    std::string debugToastMsg;
    float debugToastTimer = 0.0f;
#endif
};
