#include "raylib.h"
#include <stdbool.h>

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
    
    // is the pet being dragged
    bool dragging = false;
    // where inside the window you grabbed it
    Vector2 grabOffset = {0.0f, 0.0f};
    
    // Update: blinking
    while (!WindowShouldClose()) {
      timer += GetFrameTime();
      // eyes open for 3 seconds
      if (frame == 0 && timer > 3.0f) {
          frame = 1;
          timer = 0.0f;
      }
      else if (frame == 1 && timer > 0.15f) {
          // eyes closed for 0.15 seconds
          frame = 0;
          timer = 0.0f;
      }
      
      // Update: dragging
      if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        dragging = true;
        grabOffset = GetMousePosition();
      }
      
      if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
          dragging = false;
      }
      
      if (dragging) {
          // window's spot on the screen
          Vector2 windowPos = GetWindowPosition();
          // mouse spot inside the window
          Vector2 mouse = GetMousePosition();
          int newX = (int)(windowPos.x + mouse.x - grabOffset.x);
          int newY = (int)(windowPos.y + mouse.y - grabOffset.y);
          SetWindowPosition(newX, newY);
      }
      
      // Draw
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
