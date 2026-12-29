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

    Texture2D bear = LoadTexture("assets/bear_idle.png");

    const int FRAME_SIZE = 32;
    const float SCALE = 4.0f;
    int frame = 0;            // 0 = eyes open, 1 = eyes closed
    float timer = 0.0f;       // blink timer

    bool dragging = false;                 // is the pet being dragged?
    Vector2 grabOffset = { 0.0f, 0.0f };   // where inside the window you grabbed it

    PetState state = STATE_IDLE;
    float boredomStat = 0.0f;              // 0 = happy, 100 = very bored

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();         // seconds since last frame

        // ---------- UPDATE: boredom ----------
        // Temporary: D or S held = pretend music is playing
        bool musicPlaying = IsKeyDown(KEY_D) || IsKeyDown(KEY_S);

        if (musicPlaying) {
            boredomStat -= 20.0f * dt;     // music cheers it up
        } else {
            boredomStat += 5.0f * dt;      // gets bored without music
        }
        if (boredomStat > 100.0f) boredomStat = 100.0f;
        if (boredomStat < 0.0f)   boredomStat = 0.0f;

        // ---------- UPDATE: pick the mood (highest priority first) ----------
        if (IsKeyDown(KEY_D)) {
            state = STATE_DANCE;
        } else if (IsKeyDown(KEY_S)) {
            state = STATE_SWAY;
        } else if (boredomStat > 90.0f) {
            state = STATE_SLEEP;
        } else if (boredomStat > 60.0f) {
            state = STATE_BORED;
        } else {
            state = STATE_IDLE;
        }

        // ---------- UPDATE: blinking ----------
        timer += dt;
        if (frame == 0 && timer > 3.0f) {          // eyes open for 3 seconds
            frame = 1;
            timer = 0.0f;
        } else if (frame == 1 && timer > 0.15f) {  // eyes closed for 0.15 seconds
            frame = 0;
            timer = 0.0f;
        }

        // ---------- UPDATE: dragging ----------
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            dragging = true;
            grabOffset = GetMousePosition();
        }
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            dragging = false;
        }
        if (dragging) {
            Vector2 windowPos = GetWindowPosition();   // window's spot on the screen
            Vector2 mouse = GetMousePosition();        // mouse spot inside the window
            int newX = (int)(windowPos.x + mouse.x - grabOffset.x);
            int newY = (int)(windowPos.y + mouse.y - grabOffset.y);
            SetWindowPosition(newX, newY);
        }

        // ---------- DRAW ----------
        Rectangle source = { (float)(frame * FRAME_SIZE), 0.0f, (float)FRAME_SIZE, (float)FRAME_SIZE };
        Rectangle dest   = { 0.0f, 0.0f, FRAME_SIZE * SCALE, FRAME_SIZE * SCALE };

        const char *stateName = "";
        switch (state) {
            case STATE_IDLE:  stateName = "IDLE";  break;
            case STATE_BORED: stateName = "BORED"; break;
            case STATE_SWAY:  stateName = "SWAY";  break;
            case STATE_DANCE: stateName = "DANCE"; break;
            case STATE_SLEEP: stateName = "SLEEP"; break;
            case STATE_HAPPY: stateName = "HAPPY"; break;
        }

        BeginDrawing();
        ClearBackground(BLANK);
        DrawTexturePro(bear, source, dest, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
        DrawText(TextFormat("%.0f", boredomStat), 4, 4, 20, RED);
        DrawText(stateName, 4, 24, 20, RED);
        EndDrawing();
    }

    UnloadTexture(bear);   // free the graphics memory
    CloseWindow();
    return 0;
}
