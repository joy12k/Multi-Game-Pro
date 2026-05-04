#include "raylib.h"
#include "games.h"
#include <math.h>

void RunFlappy(const char *name) {
    Countdown();
    float y = 300, vel = 0;
    int pipeX = 800, gap = 180, pipeH = 150;
    int score = 0, lives = 3, level = 1;
    bool paused = false, gameOver = false;

    // Second pipe for score > 10
    int pipe2X = 1250, pipe2H = 200;
    bool dualPipes = false;

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_P)) paused = !paused;
        if (!paused && !gameOver) {
            level = score / 5 + 1;

            // Base speed and gap
            float speed = 5 + level * 0.8f;
            gap = 200 - level * 5;
            if (gap < 90) gap = 90;

            // dimanic defeculti after 10 score
            if (score >= 10) {
                // Extra speed scaling on top of level speed
                float extraSpeed = (score - 10) * 0.12f;
                if (extraSpeed > 4.5f) extraSpeed = 4.5f;
                speed += extraSpeed;

                // Gap shrinks faster beyond score 10
                int extraGapShrink = (score - 10) * 2;
                if (extraGapShrink > 40) extraGapShrink = 40;
                gap -= extraGapShrink;
                if (gap < 75) gap = 75;

                // Dual pipes kick in after score 20
                if (score >= 20) dualPipes = true;
            }

            if (IsKeyPressed(KEY_SPACE)) vel = -8;
            vel += 0.5f; y += vel;
            pipeX -= speed;

            if (pipeX < -60) {
                pipeX = 900;
                pipeH = GetRandomValue(100, 400);
                score++;
            }

            // Second pipe logic
            if (dualPipes) {
                pipe2X -= speed;
                if (pipe2X < -60) {
                    pipe2X = 900 + (int)(900 / 2); // offset so they don't overlap
                    pipe2H = GetRandomValue(100, 400);
                }
                // Keep pipe2 always offset from pipe1
                if (pipe2X > pipeX - 80 && pipe2X < pipeX + 80)
                    pipe2X = pipeX + 450;
            }

            if (level >= 10) pipeH += sin(GetTime() * 5) * 3;

            // Collision: bird vs pipe1
            bool hitPipe1 = (200 + 15 > pipeX && 200 - 15 < pipeX + 50 &&
                             (y - 15 < pipeH || y + 15 > pipeH + gap));

            // Collision: bird vs pipe2
            bool hitPipe2 = dualPipes &&
                            (200 + 15 > pipe2X && 200 - 15 < pipe2X + 50 &&
                             (y - 15 < pipe2H || y + 15 > pipe2H + gap));

            if (y < 0 || y > 700 || hitPipe1 || hitPipe2) {
                lives--; y = 300; vel = 0;
                if (lives <= 0) gameOver = true;
            }
        }

        BeginDrawing();
        ClearBackground(SKYBLUE);

        DrawCircle(800, 80, 40, YELLOW);

        // Pipe 1
        DrawRectangle(pipeX, 0, 50, pipeH, DARKGREEN);
        DrawRectangle(pipeX - 5, pipeH - 20, 60, 20, GREEN);
        DrawRectangle(pipeX, pipeH + gap, 50, 700, DARKGREEN);
        DrawRectangle(pipeX - 5, pipeH + gap, 60, 20, GREEN);

        // Pipe 2 
        if (dualPipes) {
            DrawRectangle(pipe2X, 0, 50, pipe2H, DARKGREEN);
            DrawRectangle(pipe2X - 5, pipe2H - 20, 60, 20, GREEN);
            DrawRectangle(pipe2X, pipe2H + gap, 50, 700, DARKGREEN);
            DrawRectangle(pipe2X - 5, pipe2H + gap, 60, 20, GREEN);
        }

        // Bird
        DrawCircle(200, y, 20, YELLOW);
        DrawCircle(210, y - 5, 3, BLACK);
        DrawTriangle((Vector2){215, y}, (Vector2){225, y+5}, (Vector2){215, y+10}, ORANGE);

        DrawText(TextFormat("Score: %d", score), 20, 20, 25, BLACK);
        DrawText(TextFormat("Lives: %d", lives), 20, 50, 25, MAROON);
        if (level >= 10) DrawText("BOSS LEVEL: MOVING PIPES!", 320, 100, 30, RED);

        // Difficulty warning
        if (score >= 20)
            DrawText("DUAL PIPES!", 350, 60, 22, MAROON);
        else if (score >= 10)
            DrawText("SPEED UP!", 370, 60, 22, ORANGE);

        DrawAchievements(score, level);
        if (paused) DrawPauseMenu();
        if (gameOver) { DrawGameOver(score); ShowLeaderboard("flappy_lb.txt"); }
        EndDrawing();
        if (gameOver && IsKeyPressed(KEY_ENTER)) break;
    }
    SaveLeaderboard("flappy_lb.txt", name, score);
}