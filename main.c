#include "raylib.h"
#include "games.h"

// Screen states define kora hoyeche
typedef enum { NAME, MENU, SELECT } Screen;

int main() {
    // Window initialize kora
    InitWindow(900, 700, "Multi Game Pro");
    SetTargetFPS(60);

    Screen screen = NAME;
    char name[20] = "";
    int len = 0;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(DARKBLUE);

        if (screen == NAME) {
            DrawText("ENTER NAME", 300, 200, 30, WHITE);
            DrawRectangle(250, 260, 400, 50, GRAY);
            DrawText(name, 260, 270, 20, BLACK);

            // Name input logic
            int key = GetCharPressed();
            while (key > 0) {
                if (key >= 32 && key <= 125 && len < 19) {
                    name[len++] = (char)key;
                    name[len] = '\0';
                }
                key = GetCharPressed();
            }

            if (IsKeyPressed(KEY_BACKSPACE) && len > 0) {
                len--; name[len] = '\0';
            }

            // NAME theke MENU te jete Enter key-er release check
            // Eita korle sathe sathe MENU screen par hoye SELECT-e jabe na.
            if (IsKeyReleased(KEY_ENTER) && len > 0)
                screen = MENU;
        } 
        else if (screen == MENU) {
            DrawText("MULTI GAME", 280, 120, 50, WHITE);
            DrawText("PRESS ENTER TO PLAY", 320, 300, 20, YELLOW);

            // Menu logic update
            if (IsKeyReleased(KEY_ENTER))
                screen = SELECT;
        } 
        else if (screen == SELECT) {
            DrawText("1 Snake | 2 Flappy | 3 Runner", 200, 300, 20, WHITE);

            // Game selection
            if (IsKeyPressed(KEY_ONE)) RunSnake(name);
            if (IsKeyPressed(KEY_TWO)) RunFlappy(name);
            if (IsKeyPressed(KEY_THREE)) RunRunner(name);

            if (IsKeyPressed(KEY_ESCAPE)) screen = MENU;
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}