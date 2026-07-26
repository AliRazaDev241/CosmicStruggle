#include <raylib.h>
#include "core/App.hpp"
#include "core/Constants.hpp"

int main(void) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitAudioDevice();
    InitWindow(GameConstants::SCREEN_WIDTH, GameConstants::SCREEN_HEIGHT, "Cosmic Struggle");
    SetExitKey(KEY_NULL);

    Image icon = LoadImage("assets/art/icon.png");
    SetWindowIcon(icon);
    UnloadImage(icon);

    SetTargetFPS(60);

    {
        App app;
        app.RunLoop();
    }

    CloseAudioDevice();
    CloseWindow();
    return 0;
}
