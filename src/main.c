#include "raylib.h"
#include <stdint.h>

typedef uint8_t u8;

enum Block {
    BLOCK_AIR = 0,
    BLOCK_DIRT = 1,
    BLOCK_STONE = 2
};
typedef struct {
    u8 blocks[4096];
} Chunk;

int get_block_index(int x , int y, int z) {
    return (x + (z * 16) + (y * 256));
}

void init_chunk(Chunk* chunk) {
    for(int y = 0; y < 16; y++) {
        for(int z = 0; z < 16; z++) {
            for(int x = 0; x < 16; x++) {
                int index = get_block_index(x, y, z);
                if (y < 4) {
                    chunk->blocks[index] = BLOCK_STONE;
                }
                else if (y == 4)
                {
                    chunk->blocks[index] = BLOCK_DIRT;
                }
                else {
                    chunk->blocks[index] = BLOCK_AIR;
                }
                
            }
        }
    }
}

void render_chunk(Chunk* chunk) {
    for (int y = 0; y < 16; y++) {
        for (int z = 0; z < 16; z++) {
            for (int x = 0; x < 16; x++) {
               int index = get_block_index(x, y, z);
               u8 block = chunk->blocks[index];
                
               if (block == BLOCK_AIR) {
                continue;
               }
               if (block == BLOCK_STONE) {
                    DrawCube((Vector3){ x, y, z }, 1.0f, 1.0f, 1.0f, GRAY);
                    DrawCubeWires((Vector3){x, y, z}, 1.0f, 1.0f, 1.0f, BLACK);
               }
               else if (block == BLOCK_DIRT)
               {
                    DrawCube((Vector3){ x, y, z }, 1.0f, 1.0f, 1.0f, BROWN);
                    DrawCubeWires((Vector3){x, y, z}, 1.0f, 1.0f, 1.0f, GREEN);
               }
            }
            
        }
        
    }
    
}

int main(void) {
    // Init the Window
    const int screenWidth = 800;
    const int screenHeight = 450; 
    
    Chunk worldChunk;
    init_chunk(&worldChunk);

    InitWindow(screenWidth, screenHeight, "CChunks - Voxel Engine");
    ToggleFullscreen();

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

                render_chunk(&worldChunk);
                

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