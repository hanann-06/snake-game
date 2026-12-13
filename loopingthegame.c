#include <stdlib.h>
#include "loopingthegame.h"

static void spawn_food(Game *g) {
    if (g->snake.length >= COLS * ROWS) { g->gameOver = 1; return; }  /* board full */
    do {
        g->foodX = rand() % COLS;
        g->foodY = rand() % ROWS;
    } while (snake_contains(&g->snake, g->foodX, g->foodY));
}

void game_reset(Game *g) {
    snake_clear(&g->snake);
    snake_init(&g->snake);
    /* push tail-first so the last one pushed (x=10) is the head */
    snake_push_head(&g->snake, 8, 8);
    snake_push_head(&g->snake, 9, 8);
    snake_push_head(&g->snake, 10, 8);
    g->dir = g->nextDir = RIGHT;
    g->score = 0;
    g->gameOver = 0;
    spawn_food(g);
}

void game_set_dir(Game *g, int d) {
    /* can't reverse into yourself */
    if ((d == UP    && g->dir == DOWN)  || (d == DOWN  && g->dir == UP) ||
        (d == LEFT  && g->dir == RIGHT) || (d == RIGHT && g->dir == LEFT))
        return;
    g->nextDir = d;
}

void game_step(Game *g) {
    if (g->gameOver) return;
    g->dir = g->nextDir;

    int nx = g->snake.head->x;
    int ny = g->snake.head->y;
    if      (g->dir == UP)    ny--;
    else if (g->dir == DOWN)  ny++;
    else if (g->dir == LEFT)  nx--;
    else                      nx++;

    if (nx < 0 || nx >= COLS || ny < 0 || ny >= ROWS) { g->gameOver = 1; return; }

    int eating = (nx == g->foodX && ny == g->foodY);
    if (!eating) snake_pop_tail(&g->snake);   /* tail moves away unless we grow */

    if (snake_contains(&g->snake, nx, ny)) { g->gameOver = 1; return; }

    snake_push_head(&g->snake, nx, ny);
    if (eating) {
        g->score++;
        spawn_food(g);
    }
}
