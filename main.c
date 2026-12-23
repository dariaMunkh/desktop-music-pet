#include "raylib.h"

int main(void) {
    SetConfigFlags(FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_TRANSPARENT | FLAG_WINDOW_TOPMOST);
    InitWindow(128, 128, "pet");
    SetTargetFPS(60);
    
    // load the texture into a variable 
    // create frame variable (int) and timer variable (float)
    Texture2D bear = LoadTexture("assets/bear_idle.png");
    
    const int FRAME_SIZE = 32;
    const float SCALE = 4.0f;
    int frame = 0;
    float timer = 0.0f;
    
    while (!WindowShouldClose()) {
      timer += GetFrameTime();
      // eyes open for 3 seconds
      if (frame == 0 && timer > 3.0f) {
          frame = 1;
          timer = 0.0f;
      }
      else if (frame == 1 && timer > 0.15f) {
          // eyes closed for 1 second
          frame = 0;
          timer = 0.0f;
      }
      
      // Which part of the mage to draw, and where/how big on the screen
      Rectangle source = {(float)(frame * FRAME_SIZE), 0.0f, (float)FRAME_SIZE, (float)FRAME_SIZE};
      Rectangle dest = {0.0f, 0.0f, FRAME_SIZE * SCALE, FRAME_SIZE * SCALE };
      
      // Draw
      BeginDrawing();
      ClearBackground(BLANK);
      DrawTexturePro(bear, source, dest, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
      EndDrawing();
    }
    
    // free the graphics memory
    UnloadTexture(bear);
    CloseWindow();
    return 0;
}
