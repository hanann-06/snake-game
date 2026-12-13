#ifndef GAME_H
#define GAME_H

#include "snake.h"

#define COLS 25
#define ROWS 20

enum { UP, DOWN, LEFT, RIGHT };

typedef struct {
    Snake snake;
    int dir, nextDir;
    int foodX, foodY;
    int score;
    int gameOver;
} Game;

void game_reset(Game *g);
void game_step(Game *g);
void game_set_dir(Game *g, int newDir);

#endif