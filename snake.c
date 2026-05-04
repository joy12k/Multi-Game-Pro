#include "raylib.h"
#include "games.h"
#include<math.h>
#define SIZE 20

void RunSnake(const char *name) {
    Countdown();
    Vector2 snake[200];
    int len = 3;
    for (int i = 0; i < len; i++) snake[i] = (Vector2){200 - i * SIZE, 200};

    Vector2 dir = {SIZE, 0}, food = {400, 300};
    int score = 0, lives = 3, level = 1;
    bool paused = false, gameOver = false;
    float timer = 0;

    // Food timer variables
    float foodTimer = 0;
    bool foodTimerActive = false;

    // Big food variables
    bool bigFoodActive = false;
    Vector2 bigFood = {0, 0};
    float bigFoodTimer = 0;
    int lastBigFoodScore = 0;

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_P)) paused = !paused;

        if (!paused && !gameOver) {
            level = score / 5 + 1;
            float speed = 0.15f - level * 0.01f;
            if (speed < 0.05f) speed = 0.05f;

            // Determine food relocate interval based on score
            float foodRelocateTime = 0;
            if (score >= 50) foodRelocateTime = 1.0f;
            else if (score >= 30) foodRelocateTime = 1.5f;
            else if (score >= 15) foodRelocateTime = 2.5f;

            // Food auto-relocate timer
            if (foodRelocateTime > 0) {
                foodTimerActive = true;
                foodTimer += GetFrameTime();
                if (foodTimer >= foodRelocateTime) {
                    foodTimer = 0;
                    food = (Vector2){(float)GetRandomValue(1, 43) * SIZE, (float)GetRandomValue(1, 33) * SIZE};
                }
            } else {
                foodTimerActive = false;
                foodTimer = 0;
            }

            // Spawn big food every 10 score 
            if (score > 0 && score / 10 > lastBigFoodScore / 10 && !bigFoodActive) {
                bigFoodActive = true;
                bigFoodTimer = 0;
                lastBigFoodScore = score;
                bigFood = (Vector2){(float)GetRandomValue(1, 43) * SIZE, (float)GetRandomValue(1, 33) * SIZE};
            }

            // Big food timer countdown
            if (bigFoodActive) {
                bigFoodTimer += GetFrameTime();
                if (bigFoodTimer >= 2.0f) {
                    bigFoodActive = false;
                }
            }

            timer += GetFrameTime();
            if (timer >= speed) {
                timer = 0;
                for (int i = len; i > 0; i--) snake[i] = snake[i - 1];
                snake[0].x += dir.x; snake[0].y += dir.y;

                for (int i = 1; i < len; i++) {
                    if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) {
                        lives--;
                        len = 3;
                        for (int k = 0; k < len; k++) snake[k] = (Vector2){200 - k * SIZE, 200};
                        dir = (Vector2){SIZE, 0};
                        if (lives <= 0) gameOver = true;
                        break;
                    }
                }
            }

            if (IsKeyPressed(KEY_RIGHT) && dir.x == 0) dir = (Vector2){SIZE, 0};
            if (IsKeyPressed(KEY_LEFT) && dir.x == 0) dir = (Vector2){-SIZE, 0};
            if (IsKeyPressed(KEY_UP) && dir.y == 0) dir = (Vector2){0, -SIZE};
            if (IsKeyPressed(KEY_DOWN) && dir.y == 0) dir = (Vector2){0, SIZE};

            // Wall Collision
            if (snake[0].x < 0 || snake[0].x >= 900 || snake[0].y < 0 || snake[0].y >= 700) {
                lives--;
                snake[0] = (Vector2){200, 200};
                if (lives <= 0) gameOver = true;
            }

            // Food Collision
            if (snake[0].x == food.x && snake[0].y == food.y) {
                len++; score++;
                foodTimer = 0;
                food = (Vector2){(float)GetRandomValue(1, 43) * SIZE, (float)GetRandomValue(1, 33) * SIZE};
            }

            // Big Food Collision (+3 score, +2 length)
            if (bigFoodActive && snake[0].x == bigFood.x && snake[0].y == bigFood.y) {
                len += 2; score += 3;
                bigFoodActive = false;
            }
        }

        BeginDrawing();
        ClearBackground((Color){10, 30, 10, 255});

        for(int i=0; i<900; i+=SIZE) DrawLine(i, 0, i, 700, (Color){20, 50, 20, 255});
        for(int i=0; i<700; i+=SIZE) DrawLine(0, i, 900, i, (Color){20, 50, 20, 255});

        for (int i = 0; i < len; i++) {
            Color sCol = (i == 0) ? LIME : GREEN;
            DrawRectangleRounded((Rectangle){snake[i].x, snake[i].y, SIZE-2, SIZE-2}, 0.5f, 5, sCol);
            if(i == 0) DrawCircle(snake[0].x + 10, snake[0].y + 10, 3, BLACK);
        }

        // Normal food
        DrawCircleGradient(food.x + 10, food.y + 10, 12, RED, MAROON);

        // Food relocate timer bar (shown when active)
        if (foodTimerActive) {
            float foodRelocateTime = (score >= 50) ? 1.0f : (score >= 30) ? 1.5f : 2.5f;
            float ratio = 1.0f - (foodTimer / foodRelocateTime);
            DrawRectangle((int)food.x, (int)food.y - 6, SIZE, 4, DARKGRAY);
            DrawRectangle((int)food.x, (int)food.y - 6, (int)(SIZE * ratio), 4, YELLOW);
        }

        // Big food with pulsing effect and countdown bar
        if (bigFoodActive) {
            float pulse = 1.0f + 0.3f * sinf(GetTime() * 8.0f);
            float radius = 16.0f * pulse;
            DrawCircleGradient(bigFood.x + 10, bigFood.y + 10, radius, GOLD, ORANGE);
            DrawText("+3", (int)bigFood.x + 2, (int)bigFood.y - 14, 12, YELLOW);
            // Countdown bar
            float ratio = 1.0f - (bigFoodTimer / 2.0f);
            DrawRectangle((int)bigFood.x - 2, (int)bigFood.y - 6, SIZE + 4, 4, DARKGRAY);
            DrawRectangle((int)bigFood.x - 2, (int)bigFood.y - 6, (int)((SIZE + 4) * ratio), 4, GOLD);
        }

        DrawRectangle(0, 0, 900, 40, Fade(BLACK, 0.6f));
        DrawText(TextFormat("SCORE: %d | LEVEL: %d | LIVES: %d", score, level, lives), 20, 10, 20, RAYWHITE);
        if (level >= 10) DrawText("BOSS LEVEL: MAX SPEED!", 350, 60, 25, RED);

        DrawAchievements(score, level);
        if (paused) DrawPauseMenu();
        if (gameOver) { DrawGameOver(score); ShowLeaderboard("snake_lb.txt"); }
        EndDrawing();
        if (gameOver && IsKeyPressed(KEY_ENTER)) break;
    }
    SaveLeaderboard("snake_lb.txt", name, score);
}