
#include "snake.h"

int snakeLength;
int snakeX[100];
int snakeY[100];
int direction = RIGHT;
int gameRunning = 1;

void initializeSnake() {

    snakeLength = 3;

    snakeX[0] = 10;
    snakeX[1] = 9;
    snakeX[2] = 8;

    snakeY[0] = 5;
    snakeY[1] = 5;
    snakeY[2] = 5;
}


