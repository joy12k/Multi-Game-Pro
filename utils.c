#include "raylib.h"
#include <stdio.h>
#include <string.h>

typedef struct {
    char name[20];
    int score;
} Player;

void DrawPauseMenu() {
    DrawRectangle(0, 0, 900, 700, Fade(BLACK, 0.6f));
    DrawRectangleRounded((Rectangle){250, 200, 400, 200}, 0.2f, 10, Fade(DARKGRAY, 0.9f));
    DrawRectangleRoundedLines((Rectangle){250, 200, 400, 200}, 0.2f, 10, RAYWHITE);
    DrawText("PAUSED", 360, 240, 40, GOLD);
    DrawText("Press 'P' to Resume", 335, 310, 20, LIGHTGRAY);
}

void DrawGameOver(int score) {
    DrawRectangle(0, 0, 900, 700, Fade(MAROON, 0.6f));
    DrawRectangleRounded((Rectangle){200, 150, 500, 400}, 0.1f, 10, Fade(BLACK, 0.8f));
    DrawRectangleRoundedLines((Rectangle){200, 150, 500, 400}, 0.1f, 10, RED);
    DrawText("GAME OVER", 310, 180, 45, RED);
    DrawText(TextFormat("FINAL SCORE: %d", score), 360, 250, 25, WHITE);
    DrawText("PRESS [ENTER] FOR MENU", 310, 500, 20, YELLOW);
}

void Countdown() {
    for (int i = 3; i > 0; i--) {
        BeginDrawing();
        ClearBackground(BLACK);
        DrawCircle(450, 350, 100, DARKGRAY);
        DrawCircleLines(450, 350, 100, GOLD);
        DrawText(TextFormat("%d", i), 430, 310, 80, GOLD);
        EndDrawing();
        WaitTime(1);
    }
}

void DrawAchievements(int score, int level) {
    if (score >= 10 || level >= 10) {
        DrawRectangleRounded((Rectangle){580, 80, 300, 120}, 0.2f, 10, Fade(BLACK, 0.4f));
        DrawRectangleRoundedLines((Rectangle){580, 80, 300, 120}, 0.2f, 10, GOLD);
        
        if (score >= 10) DrawText("Achievement: Beginner!", 600, 100, 20, GOLD);
        if (score >= 30) DrawText("Achievement: Pro Player!", 600, 130, 20, GOLD);
        if (level >= 10) DrawText("Achievement: Master!", 600, 160, 20, GOLD);
    }
}

void SaveLeaderboard(const char *file, const char *name, int score) {
    Player p[10];
    int count = 0;
    FILE *f = fopen(file, "r");
    if (f) {
        while (fscanf(f, "%s %d", p[count].name, &p[count].score) != EOF) count++;
        fclose(f);
    }
    strcpy(p[count].name, name);
    p[count].score = score;
    count++;
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            if (p[j].score > p[i].score) {
                Player t = p[i]; p[i] = p[j]; p[j] = t;
            }
        }
    }
    f = fopen(file, "w");
    for (int i = 0; i < count && i < 5; i++) fprintf(f, "%s %d\n", p[i].name, p[i].score);
    fclose(f);
}

void ShowLeaderboard(const char *file) {
    Player p[5];
    int count = 0;
    FILE *f = fopen(file, "r");
    if (f) {
        while (fscanf(f, "%s %d", p[count].name, &p[count].score) != EOF) count++;
        fclose(f);
    }
    DrawText("TOP SCORES", 320, 300, 30, YELLOW);
    for (int i = 0; i < count; i++)
        DrawText(TextFormat("%d. %s - %d", i + 1, p[i].name, p[i].score), 300, 350 + i * 30, 20, WHITE);
}