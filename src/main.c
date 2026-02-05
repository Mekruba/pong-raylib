#include "raylib.h"

int main(void)
{
    InitWindow(800, 450, "pong-raylib");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("pong-raylib", 280, 200, 40, RAYWHITE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
