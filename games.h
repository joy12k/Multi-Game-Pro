#ifndef GAMES_H
#define GAMES_H

void RunSnake(const char *name);
void RunFlappy(const char *name);
void RunRunner(const char *name);

void DrawPauseMenu();
void DrawGameOver(int score);
void SaveLeaderboard(const char *file, const char *name, int score);
void ShowLeaderboard(const char *file);
void Countdown();
void DrawAchievements(int score, int level);

#endif