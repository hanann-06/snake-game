
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "snake.h"

void gameLoop() {

    int height = 20;
    int width = 15;

    while (gameRunning) {

        system("cls");
        for (int i = 0; i < height; i++) {

            for (int j = 0; j < width; j++) {

                if (i == 0 || i == height - 1 ||
                    j == 0 || j == width - 1) {

                    printf("#");
                }
                else {

                    int printed = 0;

                    for (int k = 0; k < snakeLength; k++) {

                        if (i == snakeY[k] && j == snakeX[k]) {
                            printf("O");
                            printed = 1;
                            break;
                        }
                    }

                    if (printed == 0) {
                        printf(" ");
                    }
                }
            }

            printf("\n");
        }
        controlSnake();

moveSnake();

Sleep(300);
    }
}
