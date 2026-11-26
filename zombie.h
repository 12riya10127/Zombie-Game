#ifndef ZOMBIE_H
#define ZOMBIE_H

#include "game.h"
#include <math.h>

void MoveZombie(Zombie *z, Player p1, Player p2)
{
    float d1 = 999999;
    float d2 = 999999;

    if (p1.health > 0)
        d1 = sqrtf(powf(p1.x - z->x, 2) +
                   powf(p1.y - z->y, 2));

    if (p2.health > 0)
        d2 = sqrtf(powf(p2.x - z->x, 2) +
                   powf(p2.y - z->y, 2));

    Player target = (d1 <= d2) ? p1 : p2;

    float dx = target.x - z->x;
    float dy = target.y - z->y;
    float distance = sqrtf(dx * dx + dy * dy);

    if (distance > 0) {
        z->x += (dx / distance) * z->speed;
        z->y += (dy / distance) * z->speed;
    }
}

void DrawZombie(Zombie z)
{
    DrawCircle((int)z.x, (int)z.y, 18, GREEN);
    DrawCircle((int)z.x - 6, (int)z.y - 4, 3, BLACK);
    DrawCircle((int)z.x + 6, (int)z.y - 4, 3, BLACK);
}

#endif