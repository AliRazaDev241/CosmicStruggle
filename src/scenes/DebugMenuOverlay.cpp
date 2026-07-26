#include "DebugMenuOverlay.hpp"
#include "../core/Constants.hpp"
#include <raylib.h>

std::vector<DebugMenuItem> DebugMenuOverlay::registry;

void DebugMenuOverlay::RegisterItem(const std::string& keyBind, const std::string& name, 
                                    std::function<std::string()> getStateStr, std::function<void()> onUpdate) {
    registry.push_back({keyBind, name, getStateStr, onUpdate});
}

void DebugMenuOverlay::Clear() {
    registry.clear();
}

void DebugMenuOverlay::PollHotkeys() {
    for (auto& item : registry) {
        if (item.onUpdate) {
            item.onUpdate();
        }
    }
}

void DebugMenuOverlay::Draw() const {
    DrawRectangle(0, 0, GameConstants::SCREEN_WIDTH, GameConstants::SCREEN_HEIGHT, Fade(BLACK, 0.85f));
    DrawText("DEBUG MODE", 50, 50, 40, GREEN);
    
    int yPos = 120;
    for (const auto& item : registry) {
        std::string text = item.keyBind + ": " + item.name + " - [" + item.getStateStr() + "]";
        DrawText(text.c_str(), 50, yPos, 20, RAYWHITE);
        yPos += 30;
    }
}
