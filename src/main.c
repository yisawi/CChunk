#include "raylib.h"

int main(void) {
    // Init the Window
    const int screenWidth = 800;
    const int screenHeight = 450; 

    InitWindow(screenWidth, screenHeight, "CChunks - Voxel Engine");

    SetTargetFPS(60);

    // setup Event loop
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WHITE);
        DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}