#include <conio.h>
#include "snake.h"

void controlSnake() {

    if (_kbhit()) {

        int key = _getch();
        if (key == 27) {
    gameRunning = 0;
}

        if (key == 0 || key == 224) {

            key = _getch();

            if (key == 72) {
                direction = UP;
            }
            else if (key == 80) {
                direction = DOWN;
            }
            else if (key == 75) {
                direction = LEFT;
            }
            else if (key == 77) {
                direction = RIGHT;
            }
        }
    }
}