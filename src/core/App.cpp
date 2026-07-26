#include "App.hpp"
#include "../scenes/LoadingScene.hpp"
#include "../scenes/MenuScene.hpp"
#include "../scenes/GameplayScene.hpp"
#include "../scenes/SettingsScene.hpp"
#include <raylib.h>
#include "../core/DebugConfig.hpp"

App::App() {
#ifdef DEBUG_TOOLS_ENABLED
    DebugMenuOverlay::Clear();
    
    DebugMenuOverlay::RegisterItem("H", "Show Hitboxes", 
        []() { return DebugConfig::SHOW_HITBOXES ? "ON" : "OFF"; },
        []() { if (IsKeyPressed(KEY_H) && !IsKeyDown(KEY_LEFT_CONTROL)) DebugConfig::SHOW_HITBOXES = !DebugConfig::SHOW_HITBOXES; });
        
    DebugMenuOverlay::RegisterItem("B", "Show Safe Box", 
        []() { return DebugConfig::SHOW_SAFE_BOX ? "ON" : "OFF"; },
        []() { if (IsKeyPressed(KEY_B) && !IsKeyDown(KEY_LEFT_CONTROL)) DebugConfig::SHOW_SAFE_BOX = !DebugConfig::SHOW_SAFE_BOX; });
        
    DebugMenuOverlay::RegisterItem("F", "Show FPS", 
        []() { return DebugConfig::SHOW_FPS ? "ON" : "OFF"; },
        []() { if (IsKeyPressed(KEY_F) && !IsKeyDown(KEY_LEFT_CONTROL)) DebugConfig::SHOW_FPS = !DebugConfig::SHOW_FPS; });
        
    DebugMenuOverlay::RegisterItem("[ / ]", "Tick Speed", 
        []() { 
            char buf[32];
            snprintf(buf, sizeof(buf), "%.1fx", DebugConfig::TICK_SPEED);
            return std::string(buf);
        },
        []() { 
            if (IsKeyPressed(KEY_RIGHT_BRACKET)) DebugConfig::TICK_SPEED += 0.1f;
            if (IsKeyPressed(KEY_LEFT_BRACKET)) {
                DebugConfig::TICK_SPEED -= 0.1f;
                if (DebugConfig::TICK_SPEED < 0.0f) DebugConfig::TICK_SPEED = 0.0f;
            }
        });
#endif

    ChangeScene(SceneType::Loading);
}

App::~App() {
    while (!sceneStack.empty()) {
        sceneStack.back()->OnExit();
        sceneStack.pop_back();
    }
}

void App::RunLoop() {
    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        bool skipUpdate = false;

#ifdef DEBUG_TOOLS_ENABLED
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyDown(KEY_LEFT_SHIFT) && IsKeyPressed(KEY_D)) {
            DebugConfig::DEBUG_MODE_ENABLED = !DebugConfig::DEBUG_MODE_ENABLED;
            debugToastMsg = DebugConfig::DEBUG_MODE_ENABLED ? "DEBUG MODE ENABLED" : "DEBUG MODE DISABLED";
            debugToastTimer = 2.0f;

            if (DebugConfig::DEBUG_MODE_ENABLED) {
                DebugConfig::SHOW_HITBOXES = true;
                DebugConfig::SHOW_SAFE_BOX = true;
                DebugConfig::SHOW_FPS      = true;
            } else {
                DebugConfig::SHOW_HITBOXES = false;
                DebugConfig::SHOW_SAFE_BOX = false;
                DebugConfig::SHOW_FPS      = false;
                DebugConfig::TICK_SPEED    = 1.0f;
                isDebugMenuOpen            = false;
            }
        }

        if (debugToastTimer > 0.0f) {
            debugToastTimer -= dt;
        }

        if (DebugConfig::DEBUG_MODE_ENABLED) {
            if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_H)) {
                isDebugMenuOpen = !isDebugMenuOpen;
            }

            DebugMenuOverlay::PollHotkeys();

            if (isDebugMenuOpen) {
                skipUpdate = true;
            }
        } else {
            isDebugMenuOpen = false;
        }
#endif

        if (!skipUpdate && !sceneStack.empty()) {
            SceneType next = sceneStack.back()->Update(dt, inputProvider);
            if (next == SceneType::Quit) {
                break;
            }
            if (next == SceneType::Pop) {
                PopScene();
            } else if (next == SceneType::PushSettings) {
                PushScene(SceneType::Settings);
            } else if (next != SceneType::None) {
                ChangeScene(next);
            }
        }

        cameraSystem.BeginDraw();
        if (!sceneStack.empty()) {
            sceneStack.back()->Draw();
        }

#ifdef DEBUG_TOOLS_ENABLED
        if (DebugConfig::SHOW_FPS) {
            DrawFPS(15, 15);
        }

        if (DebugConfig::TICK_SPEED != 1.0f) {
            char buf[32];
            snprintf(buf, sizeof(buf), "TICK_SPEED: %.1fx", DebugConfig::TICK_SPEED);
            DrawText(buf, 10, GetScreenHeight() - 30, 20, RED);
        }

        if (isDebugMenuOpen) {
            DebugMenuOverlay debugMenu; // Temporary local to call draw, or could be static
            debugMenu.Draw();
        }

        if (debugToastTimer > 0.0f) {
            DrawText(debugToastMsg.c_str(), 10, 40, 20, GREEN);
        }
#endif

        cameraSystem.EndDraw();
    }
}

void App::ChangeScene(SceneType type) {
    while (!sceneStack.empty()) {
        sceneStack.back()->OnExit();
        sceneStack.pop_back();
    }
    PushScene(type);
}

void App::PushScene(SceneType type) {
    std::unique_ptr<IScene> newScene;
    switch (type) {
        case SceneType::Loading:
            newScene = std::make_unique<LoadingScene>();
            break;
        case SceneType::Menu:
            newScene = std::make_unique<MenuScene>();
            break;
        case SceneType::Gameplay:
            newScene = std::make_unique<GameplayScene>();
            break;
        case SceneType::Settings:
            newScene = std::make_unique<SettingsScene>();
            break;
        default:
            break;
    }

    if (newScene) {
        newScene->OnEnter();
        sceneStack.push_back(std::move(newScene));
    }
}

void App::PopScene() {
    if (!sceneStack.empty()) {
        sceneStack.back()->OnExit();
        sceneStack.pop_back();
    }
}
