#pragma once
#include <string>
#include <vector>
#include <functional>

struct DebugMenuItem {
    std::string keyBind;
    std::string name;
    std::function<std::string()> getStateStr;
    std::function<void()> onUpdate;
};

class DebugMenuOverlay {
public:
    static void RegisterItem(const std::string& keyBind, const std::string& name, 
                             std::function<std::string()> getStateStr, std::function<void()> onUpdate);

    static void Clear();

    // Iterates through all registered hotkeys and calls their onUpdate. 
    // This allows hotkeys to be active even when the menu is closed.
    static void PollHotkeys();

    void Draw() const;

private:
    static std::vector<DebugMenuItem> registry;
};
