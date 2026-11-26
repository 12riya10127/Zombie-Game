
#include "game.h"
#include "player.h"
#include "zombie.h"
#include <math.h>

int main()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Zombie Game");
    SetTargetFPS(60);

    Player p1 = {
        100, 250, 4, 5, BLUE, {1, 0}
    };

    Player p2 = {
        750, 250, 4, 5, YELLOW, {-1, 0}
    };

    Zombie zombies[MAX_ZOMBIES] = {
        {250, 100, 1.5},
        {400, 100, 1.5},
        {500, 450, 1.5},
        {700, 450, 1.5}
    };

    Bullet bullets[MAX_BULLETS] = {0};

    int score = 0;
    bool gameOver = false;

    // Restart button position
    Rectangle restartButton = {
        SCREEN_WIDTH / 2 - 100,
        360,
        200,
        60
    };

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        if (!gameOver)
        {
            // Player 1 movement
            if (p1.health > 0) {
                MovePlayer(&p1, KEY_W, KEY_S, KEY_A, KEY_D);
            }

            if (p2.health > 0) {
                MovePlayer(&p2, KEY_UP, KEY_DOWN,
                           KEY_LEFT, KEY_RIGHT);
            }

            // Player 1 shooting
            if (p1.health > 0 && IsKeyPressed(KEY_SPACE)) {
                for (int i = 0; i < MAX_BULLETS; i++) {
                    if (!bullets[i].active) {
                        bullets[i] = (Bullet){
                            p1.x + 15,
                            p1.y + 15,
                            450,
                            p1.direction,
                            1,
                            true
                        };
                        break;
                    }
                }
            }

            // Player 2 shooting
            if (p2.health > 0 && IsKeyPressed(KEY_ENTER)) {
                for (int i = 0; i < MAX_BULLETS; i++) {
                    if (!bullets[i].active) {
                        bullets[i] = (Bullet){
                            p2.x + 15,
                            p2.y + 15,
                            450,
                            p2.direction,
                            2,
                            true
                        };
                        break;
                    }
                }
            }

            // Move zombies and check player collision
            for (int i = 0; i < MAX_ZOMBIES; i++) {

                MoveZombie(&zombies[i], p1, p2);

                if (p1.health > 0 &&
                    CheckCollisionCircleRec(
                        (Vector2){zombies[i].x, zombies[i].y},
                        18,
                        (Rectangle){p1.x, p1.y, 30, 30}))
                {
                    p1.health--;
                    zombies[i].x = GetRandomValue(100, 800);
                    zombies[i].y = GetRandomValue(80, 520);
                }

                if (p2.health > 0 &&
                    CheckCollisionCircleRec(
                        (Vector2){zombies[i].x, zombies[i].y},
                        18,
                        (Rectangle){p2.x, p2.y, 30, 30}))
                {
                    p2.health--;
                    zombies[i].x = GetRandomValue(100, 800);
                    zombies[i].y = GetRandomValue(80, 520);
                }
            }

            // Move bullets and check zombie collision
            for (int i = 0; i < MAX_BULLETS; i++) {

                if (!bullets[i].active)
                    continue;

                bullets[i].x += bullets[i].direction.x *
                                bullets[i].speed * dt;

                bullets[i].y += bullets[i].direction.y *
                                bullets[i].speed * dt;

                if (bullets[i].x < 0 ||
                    bullets[i].x > SCREEN_WIDTH ||
                    bullets[i].y < 0 ||
                    bullets[i].y > SCREEN_HEIGHT)
                {
                    bullets[i].active = false;
                }

                for (int j = 0; j < MAX_ZOMBIES; j++) {

                    if (bullets[i].active &&
                        CheckCollisionCircles(
                            (Vector2){bullets[i].x, bullets[i].y},
                            5,
                            (Vector2){zombies[j].x, zombies[j].y},
                            18))
                    {
                        bullets[i].active = false;
                        score += 10;

                        zombies[j].x = GetRandomValue(100, 800);
                        zombies[j].y = GetRandomValue(80, 520);
                    }
                }
            }

            if (p1.health <= 0 && p2.health <= 0)
                gameOver = true;
        }

        // RESTART BUTTON CLICK
        if (gameOver &&
            CheckCollisionPointRec(GetMousePosition(), restartButton) &&
            IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            // Reset Player 1
            p1 = (Player){
                100, 250, 4, 5, BLUE, {1, 0}
            };

            // Reset Player 2
            p2 = (Player){
                750, 250, 4, 5, YELLOW, {-1, 0}
            };

            // Reset Zombies
            zombies[0] = (Zombie){250, 100, 1.5};
            zombies[1] = (Zombie){400, 100, 1.5};
            zombies[2] = (Zombie){500, 450, 1.5};
            zombies[3] = (Zombie){700, 450, 1.5};

            // Clear all bullets
            for (int i = 0; i < MAX_BULLETS; i++) {
                bullets[i] = (Bullet){0};
            }

            // Reset score and game status
            score = 0;
            gameOver = false;
        }

        BeginDrawing();

        ClearBackground((Color){30, 30, 30, 255});

        // Players
        if (p1.health > 0)
            DrawPlayer(p1);

        if (p2.health > 0)
            DrawPlayer(p2);

        // Zombies
        for (int i = 0; i < MAX_ZOMBIES; i++) {
            DrawZombie(zombies[i]);
        }

        // Bullets
        for (int i = 0; i < MAX_BULLETS; i++) {
            if (bullets[i].active) {
                DrawCircle(
                    (int)bullets[i].x,
                    (int)bullets[i].y,
                    5,
                    WHITE
                );
            }
        }

        // Game information
        DrawText(TextFormat("Player 1 Health: %d", p1.health),
                 20, 20, 20, BLUE);

        DrawText(TextFormat("Player 2 Health: %d", p2.health),
                 20, 50, 20, YELLOW);

        DrawText(TextFormat("Score: %d", score),
                 700, 20, 25, WHITE);

        DrawText("P1: WASD + SPACE",
                 20, 550, 18, BLUE);

        DrawText("P2: ARROWS + ENTER",
                 650, 550, 18, YELLOW);

        // GAME OVER SCREEN
        if (gameOver) {

            DrawRectangle(
                0, 0,
                SCREEN_WIDTH,
                SCREEN_HEIGHT,
                (Color){0, 0, 0, 180}
            );

            DrawText("GAME OVER",
                     SCREEN_WIDTH / 2 - 140,
                     230, 40, RED);

            DrawText(TextFormat("Final Score: %d", score),
                     SCREEN_WIDTH / 2 - 100,
                     300, 25, WHITE);

            // Restart button hover effect
            Color buttonColor = CheckCollisionPointRec(
                GetMousePosition(), restartButton
            ) ? DARKGREEN : GREEN;

            DrawRectangleRec(restartButton, buttonColor);

            DrawRectangleLinesEx(restartButton, 2, WHITE);

            DrawText("RESTART",
                     SCREEN_WIDTH / 2 - 60,
                     378, 25, WHITE);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}