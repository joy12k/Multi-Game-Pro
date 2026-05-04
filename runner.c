#include "raylib.h"
#include "games.h"
#include <math.h>
#include <stdlib.h>

#define MAX_BULLETS   20
#define MAX_ENE_BULLETS 10

typedef struct {
    float x, y;
    bool active;
} Bullet;

// Draw player spaceship centered at (cx, cy)
static void DrawPlayerShip(float cx, float cy, float alpha) {
    Color body  = Fade((Color){80, 200, 255, 255}, alpha);
    Color glow  = Fade((Color){0, 240, 255, 255},  alpha);
    Color engine= Fade((Color){255, 140, 0, 255},  alpha);

    // Engine flame flicker
    float flicker = 4.0f + sinf(GetTime() * 20) * 3.0f;
    DrawTriangle(
        (Vector2){cx - 10, cy + 20},
        (Vector2){cx + 10, cy + 20},
        (Vector2){cx,      cy + 20 + flicker},
        engine
    );

    // Main hull
    DrawTriangle(
        (Vector2){cx,      cy - 28},
        (Vector2){cx - 18, cy + 20},
        (Vector2){cx + 18, cy + 20},
        body
    );
    // Cockpit
    DrawCircle((int)cx, (int)(cy - 6), 7, glow);
    // Wings
    DrawTriangle(
        (Vector2){cx - 18, cy + 5},
        (Vector2){cx - 32, cy + 22},
        (Vector2){cx - 10, cy + 22},
        body
    );
    DrawTriangle(
        (Vector2){cx + 18, cy + 5},
        (Vector2){cx + 32, cy + 22},
        (Vector2){cx + 10, cy + 22},
        body
    );
}

// Draw enemy spaceship (invader style) centered at (cx, cy)
static void DrawEnemyShip(float cx, float cy, int hp, int maxHp) {
    float t = (float)hp / maxHp;
    Color body  = (Color){(unsigned char)(255*(1-t)), (unsigned char)(80*t), (unsigned char)(60*t+40), 255};
    Color accent= RED;

    // Body
    DrawTriangle(
        (Vector2){cx,      cy + 28},
        (Vector2){cx - 18, cy - 16},
        (Vector2){cx + 18, cy - 16},
        body
    );
    // Cockpit dome
    DrawCircle((int)cx, (int)(cy + 8), 8, accent);
    // Side cannons
    DrawRectangle((int)(cx - 26), (int)(cy - 6), 10, 6, body);
    DrawRectangle((int)(cx + 16), (int)(cy - 6), 10, 6, body);

    // HP bar above enemy
    int barW = 40;
    DrawRectangle((int)(cx - barW/2), (int)(cy - 30), barW, 5, DARKGRAY);
    DrawRectangle((int)(cx - barW/2), (int)(cy - 30), (int)(barW * t), 5,
                  t > 0.5f ? GREEN : (t > 0.25f ? ORANGE : RED));
}

void RunRunner(const char *name) {
    Countdown();

    int   lane    = 1;
    int   obsLane = GetRandomValue(0, 2);
    float obsY    = 0;
    float playerY = 480;
    float vel     = 0;
    bool  jumping = false;

    int score = 0, lives = 3, level = 1;
    bool paused = false, gameOver = false;

    // Enemy health scales with score
    int enemyMaxHp = 1, enemyHp = 1;

    // Bullets
    Bullet pBullets[MAX_BULLETS]   = {0};
    Bullet eBullets[MAX_ENE_BULLETS] = {0};
    float  shootCooldown = 0;
    float  enemyShootTimer = 0;

    // Stars background
    float starX[80], starY[80], starSpeed[80];
    for (int i = 0; i < 80; i++) {
        starX[i]    = (float)GetRandomValue(0, 900);
        starY[i]    = (float)GetRandomValue(0, 700);
        starSpeed[i]= (float)GetRandomValue(1, 4);
    }

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_P)) paused = !paused;

        if (!paused && !gameOver) {
            level = score / 5 + 1;
            float speed = 5 + level * 0.7f;

            // Lane switching
            if (IsKeyPressed(KEY_LEFT))  lane = 0;
            if (IsKeyPressed(KEY_UP))    lane = 1;
            if (IsKeyPressed(KEY_RIGHT)) lane = 2;

            // Jump
            if (IsKeyPressed(KEY_SPACE) && !jumping) { vel = -13; jumping = true; }
            vel += 0.5f;
            playerY += vel;
            if (playerY >= 480) { playerY = 480; jumping = false; vel = 0; }

            // Player shoot (Z key)
            shootCooldown -= GetFrameTime();
            if (IsKeyPressed(KEY_Z) && shootCooldown <= 0) {
                shootCooldown = 0.25f;
                float px = 200 + lane * 200 + 25;
                for (int i = 0; i < MAX_BULLETS; i++) {
                    if (!pBullets[i].active) {
                        pBullets[i] = (Bullet){px, playerY - 28, true};
                        break;
                    }
                }
            }

            // Move player bullets
            for (int i = 0; i < MAX_BULLETS; i++) {
                if (!pBullets[i].active) continue;
                pBullets[i].y -= 12;
                if (pBullets[i].y < 0) { pBullets[i].active = false; continue; }

                // Hit enemy
                float ex = 200 + obsLane * 200 + 25;
                if (pBullets[i].active &&
                    fabsf(pBullets[i].x - ex)  < 30 &&
                    fabsf(pBullets[i].y - obsY) < 40) {
                    pBullets[i].active = false;
                    enemyHp--;
                    if (enemyHp <= 0) {
                        // Killed enemy — respawn harder
                        score++;
                        obsY    = 0;
                        obsLane = GetRandomValue(0, 2);
                        enemyMaxHp = 1 + score / 4;
                        enemyHp    = enemyMaxHp;
                    }
                }
            }

            // Move obstacle / enemy downward
            obsY += speed;
            if (obsY > 750) {
                obsY    = 0;
                obsLane = GetRandomValue(0, 2);
                enemyMaxHp = 1 + score / 4;
                enemyHp    = enemyMaxHp;
                score++;
            }

            // Enemy shoots periodically — harder as score grows
            float enemyFireRate = fmaxf(0.5f, 2.5f - score * 0.04f);
            enemyShootTimer += GetFrameTime();
            if (enemyShootTimer >= enemyFireRate) {
                enemyShootTimer = 0;
                float ex = 200 + obsLane * 200 + 25;
                for (int i = 0; i < MAX_ENE_BULLETS; i++) {
                    if (!eBullets[i].active) {
                        eBullets[i] = (Bullet){ex, obsY + 30, true};
                        break;
                    }
                }
            }

            // Move enemy bullets
            for (int i = 0; i < MAX_ENE_BULLETS; i++) {
                if (!eBullets[i].active) continue;
                eBullets[i].y += 7 + score * 0.05f;
                if (eBullets[i].y > 750) { eBullets[i].active = false; continue; }

                float px = 200 + lane * 200 + 25;
                if (fabsf(eBullets[i].x - px)   < 22 &&
                    fabsf(eBullets[i].y - playerY) < 30) {
                    eBullets[i].active = false;
                    lives--;
                    if (lives <= 0) gameOver = true;
                }
            }

            // Physical collision: enemy ship body hits player (only when on ground)
            float px = 200 + lane * 200 + 25;
            float ex = 200 + obsLane * 200 + 25;
            bool  playerOnGround = (playerY >= 478);
            if (lane == obsLane &&
                obsY + 28 > playerY - 28 && obsY - 28 < playerY + 28 &&
                playerOnGround) {
                lives--;
                obsY    = 0;
                obsLane = GetRandomValue(0, 2);
                enemyMaxHp = 1 + score / 4;
                enemyHp    = enemyMaxHp;
                if (lives <= 0) gameOver = true;
            }

            // Scroll stars
            for (int i = 0; i < 80; i++) {
                starY[i] += starSpeed[i] * 0.5f;
                if (starY[i] > 700) { starY[i] = 0; starX[i] = (float)GetRandomValue(0, 900); }
            }
        }

        // ---- DRAW ----
        BeginDrawing();

        // Deep space background
        ClearBackground((Color){5, 5, 20, 255});

        // Stars
        for (int i = 0; i < 80; i++) {
            int sz = (int)starSpeed[i];
            Color sc = (sz >= 4) ? (Color){255,220,180,220} :
                       (sz >= 3) ? (Color){200,200,255,180} :
                                   (Color){150,150,200,120};
            DrawCircle((int)starX[i], (int)starY[i], sz == 4 ? 2 : 1, sc);
        }

        // Lane guide lines (runway lights)
        for (int l = 0; l < 3; l++) {
            int lx = 200 + l * 200;
            for (int seg = 0; seg < 700; seg += 60)
                DrawRectangle(lx + 22, seg, 6, 30,
                              (Color){40, 80, 120, 80});
        }

        // Ground glow strip
        DrawRectangleGradientV(0, 520, 900, 30,
                               Fade((Color){0,120,255,0}, 0),
                               Fade((Color){0,120,255,60}, 1));

        // Player ship
        float px = 200 + lane * 200 + 25;
        DrawPlayerShip(px, playerY, 1.0f);

        // Player HP bar (top-left)
        for (int i = 0; i < 3; i++) {
            Color hc = (i < lives) ? (Color){0,220,255,255} : (Color){40,40,60,255};
            DrawRectangleRounded((Rectangle){10 + i*30, 12, 24, 10}, 0.5f, 4, hc);
        }

        // Enemy ship
        DrawEnemyShip(200 + obsLane * 200 + 25, obsY, enemyHp, enemyMaxHp);

        // Player bullets — cyan laser
        for (int i = 0; i < MAX_BULLETS; i++) {
            if (!pBullets[i].active) continue;
            DrawRectangle((int)pBullets[i].x - 2, (int)pBullets[i].y, 4, 14,
                          (Color){0, 255, 220, 255});
            DrawRectangle((int)pBullets[i].x - 1, (int)pBullets[i].y, 2, 14,
                          WHITE);
        }

        // Enemy bullets — red plasma
        for (int i = 0; i < MAX_ENE_BULLETS; i++) {
            if (!eBullets[i].active) continue;
            DrawCircle((int)eBullets[i].x, (int)eBullets[i].y, 5,
                       (Color){255, 60, 60, 255});
            DrawCircle((int)eBullets[i].x, (int)eBullets[i].y, 3, ORANGE);
        }

        // HUD
        DrawText(TextFormat("SCORE: %d   LEVEL: %d", score, level),
                 300, 12, 20, (Color){0, 220, 255, 255});
        DrawText("[Z] FIRE  [SPACE] JUMP  [</>] LANE",
                 260, 675, 16, (Color){80, 130, 180, 200});
        if (level >= 10)
            DrawText("BOSS LEVEL: MAX SPEED!", 280, 40, 25, RED);

        DrawAchievements(score, level);
        if (paused) DrawPauseMenu();
        if (gameOver) { DrawGameOver(score); ShowLeaderboard("runner_lb.txt"); }
        EndDrawing();

        if (gameOver && IsKeyPressed(KEY_ENTER)) break;
    }
    SaveLeaderboard("runner_lb.txt", name, score);
}