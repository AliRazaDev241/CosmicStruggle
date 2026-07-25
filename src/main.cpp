#include "raylib.h"

int main(void)
{
    // Initialization
    const int screenWidth = 1280;
    const int screenHeight = 800;

    InitWindow(screenWidth, screenHeight, "Cosmic Struggle - Phase 0");
    SetTargetFPS(60);

    // Main game loop
    while (!WindowShouldClose())
    {
        // Draw
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawText("Cosmic Struggle - Build Pipeline Works!", 400, 380, 20, DARKGRAY);
        EndDrawing();
    }

    // De-Initialization
    CloseWindow();

    return 0;
}
