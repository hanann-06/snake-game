#ifndef PLATFORM_H
#define PLATFORM_H

int  initTerminal(void);
void restoreTerminal(void);
void clearScreen(void);
void sleepMs(int ms);
int  keyPressed(void);
int  readKey(void);

#define KEY_UP    1001
#define KEY_DOWN  1002
#define KEY_LEFT  1003
#define KEY_RIGHT 1004
#define KEY_NONE  0

#endif