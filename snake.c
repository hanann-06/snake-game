#include <stdlib.h>
#include <time.h>
#include "snake.h"

int snakeLength;
int snakeX[100];
int snakeY[100];
int foodX;
int foodY;
int direction = RIGHT;
int gameRunning = 1;
#define BOARD_W 15
#define BOARD_H 20

void initializeSnake() {

    snakeLength = 3;

    snakeX[0] = 10;
    snakeX[1] = 9;
    snakeX[2] = 8;

    snakeY[0] = 5;
    snakeY[1] = 5;
    snakeY[2] = 5;
        srand((unsigned)time(NULL));
    spawnFood();
}

void spawnFood() {
    int valid = 0;
    while (!valid) {
        foodX = 1 + rand() % (BOARD_W - 2);   /* 1 .. 13 */
        foodY = 1 + rand() % (BOARD_H - 2);   /* 1 .. 18 */
        valid = 1;
        for (int k = 0; k < snakeLength; k++) {
            if (snakeX[k] == foodX && snakeY[k] == foodY) {
                valid = 0;
                break;
            }
        }
    }
}