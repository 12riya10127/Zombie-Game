#ifndef GAME_H
#define GAME_H

#include "raylib.h"

#define SCREEN_WIDTH 900
#define SCREEN_HEIGHT 600

#define MAX_ZOMBIES 4
#define MAX_BULLETS 50

typedef struct {
    float x, y;
    float speed;
    int health;
    Color color;
    Vector2 direction;
} Player;

typedef struct {
    float x, y;
    float speed;
} Zombie;

typedef struct {
    float x, y;
    float speed;
    Vector2 direction;
    int owner;
    bool active;
} Bullet;

#endif