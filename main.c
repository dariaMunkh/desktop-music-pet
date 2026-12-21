#include "raylib.h"

int main(void) {
    SetConfigFlags(FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_TRANSPARENT | FLAG_WINDOW_TOPMOST);
    InitWindow(200, 200, "pet");
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLANK);
        DrawCircle(100, 100, 40, PINK);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
