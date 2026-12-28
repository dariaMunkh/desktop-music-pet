#include "raylib.h"
#include <stdbool.h>

typedef enum {
  STATE_IDLE,
  STATE_BORED,
  STATE_SWAY,
  STATE_DANCE,
  STATE_SLEEP,
  STATE_HAPPY
} PetState;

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
    
    PetState state = STATE_IDLE;
    
    // boredom stat
    float boredomStat = 0;
    
    // Update: blinking
    while (!WindowShouldClose()) {
      timer += GetFrameTime();
      // increase the boredom stat
      boredomStat += 5 * GetFrameTime();
      if (boredomStat > 100) {
        boredomStat = 100;
      }
      
      // check for boredom stat
      if (boredomStat > 90) {
          state = STATE_SLEEP;
      }
      else if (boredomStat > 60) {
          state = STATE_BORED;
      }
      else {
          state = STATE_IDLE;
      }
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
      const char *stateName = "";
      switch (state) {
      case STATE_IDLE:  stateName = "IDLE";  break;
      case STATE_BORED: stateName = "BORED"; break;
      case STATE_DANCE: stateName = "DANCE"; break;
      case STATE_HAPPY: stateName = "HAPPY"; break;
      case STATE_SLEEP: stateName = "SLEEP"; break;
      case STATE_SWAY: stateName = "SWAY"; break;
    }
      BeginDrawing();
      ClearBackground(BLANK);
      DrawTexturePro(bear, source, dest, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
      DrawText(TextFormat("%.0f", boredomStat), 4, 4, 20, RED);
      DrawText(stateName, 4, 24, 20, RED);
      EndDrawing();
    }
    
    
    // free the graphics memory
    UnloadTexture(bear);
    CloseWindow();
    return 0;
}
