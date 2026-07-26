#pragma once
#include <raylib.h>

class CameraSystem {
public:
    CameraSystem();
    ~CameraSystem();

    void BeginDraw();
    void EndDraw();

private:
    RenderTexture2D renderTarget;
};
