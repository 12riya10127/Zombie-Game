#ifndef PLAYER_H
#define PLAYER_H

#include "game.h"

void MovePlayer(Player *p, int up, int down,
                int left, int right)
{
    if (IsKeyDown(up)) {
        p->y -= p->speed;
        p->direction = (Vector2){0, -1};
    }

    if (IsKeyDown(down)) {
        p->y += p->speed;
        p->direction = (Vector2){0, 1};
    }

    if (IsKeyDown(left)) {
        p->x -= p->speed;
        p->direction = (Vector2){-1, 0};
    }

    if (IsKeyDown(right)) {
        p->x += p->speed;
        p->direction = (Vector2){1, 0};
    }

    if (p->x < 0) p->x = 0;
    if (p->y < 0) p->y = 0;

    if (p->x > SCREEN_WIDTH - 30)
        p->x = SCREEN_WIDTH - 30;

    if (p->y > SCREEN_HEIGHT - 30)
        p->y = SCREEN_HEIGHT - 30;
}

void DrawPlayer(Player p)
{
    DrawRectangle((int)p.x, (int)p.y, 30, 30, p.color);
}

#endif