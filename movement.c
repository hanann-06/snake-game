#include "snake.h"

void moveSnake()
{
    for (int i = snakeLength - 1; i > 0; i--)
    {
        snakeX[i] = snakeX[i - 1];
        snakeY[i] = snakeY[i - 1];
    }

    if (direction == RIGHT)
    {
        snakeX[0]++;
    }

    else if (direction == LEFT)
    {
        snakeX[0]--;
    }

    else if (direction == UP)
    {
        snakeY[0]--;
    }

    else if (direction == DOWN)
    {
        snakeY[0]++;
    }
}