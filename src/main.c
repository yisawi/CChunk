#include "raylib.h"

int main(void) {
    // Init the Window
    const int screenWidth = 800;
    const int screenHeight = 450; 

    InitWindow(screenWidth, screenHeight, "CChunks - Voxel Engine");

    Camera3D camera = {
        .position = {0.0, 10.0, 10.0},
        .target = {0.0, 0.0 , 0.0},
        .up = {0.0, 1.0, 0.0},
        .fovy = 45.0f,
        .projection = CAMERA_PERSPECTIVE
    };

    SetTargetFPS(60);

    // setup Event loop
    while (!WindowShouldClose())
    {

        //update
        //-----------------------------------------
        UpdateCamera(&camera, CAMERA_FREE);
        if (IsKeyPressed(KEY_Z)) camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
        //-----------------------------------------
        BeginDrawing();

            ClearBackground(RAYWHITE);

            BeginMode3D(camera);

                DrawCube((Vector3){0.0f, 0.0f, 0.0f}, 2.0f, 2.0f, 2.0f, RED);

            EndMode3D();

            DrawRectangle( 10, 10, 320, 93, Fade(GREEN, 0.5f));
            DrawRectangleLines( 10, 10, 320, 93, BLUE);

            DrawText("Free camera default controls:", 20, 20, 10, BLACK);
            DrawText("- Mouse Wheel to Zoom in-out", 40, 40, 10, DARKGRAY);
            DrawText("- Mouse Wheel Pressed to Pan", 40, 60, 10, DARKGRAY);
            DrawText("- Z to reset camera (0, 0, 0)", 40, 80, 10, DARKGRAY);
        
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}