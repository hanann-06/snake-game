#include "snake.h"
#include "platform.h"

void controlSnake() {

    if (keyPressed()) {

        int key = readKey();

        if (key == 27) {                 /* ESC = quit */
            gameRunning = 0;
        }
        else if (key == KEY_UP && direction != DOWN) {
            direction = UP;
        }
        else if (key == KEY_DOWN && direction != UP) {
            direction = DOWN;
        }
        else if (key == KEY_LEFT && direction != RIGHT) {
            direction = LEFT;
        }
        else if (key == KEY_RIGHT && direction != LEFT) {
            direction = RIGHT;
        }
    }
}