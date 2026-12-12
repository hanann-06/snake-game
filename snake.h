#ifndef SNAKE_H
#define SNAKE_H

extern int snakeLength;
extern int snakeX[100];
extern int snakeY[100];

void initializeSnake();
void moveSnake();
void gameLoop();
void controlSnake();
#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4

extern int direction;
extern int gameRunning;
extern int foodX;
extern int foodY;
void spawnFood();
#endif