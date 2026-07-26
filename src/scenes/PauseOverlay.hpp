#pragma once
#include "Scene.hpp"

class PauseOverlay {
public:
    enum class Result {
        None,
        Resume,
        Settings,
        Quit
    };

    Result Update(const IInputProvider& input);
    void Draw();
};
