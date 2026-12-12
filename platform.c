#include "platform.h"

#ifdef _WIN32
#include <windows.h>
#include <conio.h>

static HANDLE hStdin;
static DWORD  oldMode;

int initTerminal(void) {
    hStdin = GetStdHandle(STD_INPUT_HANDLE);
    if (hStdin == INVALID_HANDLE_VALUE) return -1;
    GetConsoleMode(hStdin, &oldMode);
    DWORD newMode = oldMode & ~(ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT);
    SetConsoleMode(hStdin, newMode);
    return 0;
}

void restoreTerminal(void) {
    SetConsoleMode(hStdin, oldMode);
}

void clearScreen(void) {
    system("cls");
}

void sleepMs(int ms) {
    Sleep((DWORD)ms);
}

int keyPressed(void) {
    return _kbhit();
}

int readKey(void) {
    int c = _getch();
    if (c == 0 || c == 224) {              /* Windows arrow-key prefix */
        int c2 = _getch();
        switch (c2) {
            case 72: return KEY_UP;
            case 80: return KEY_DOWN;
            case 75: return KEY_LEFT;
            case 77: return KEY_RIGHT;
        }
        return KEY_NONE;
    }
    return c;                              /* ESC = 27, letters, etc. */
}

#else
/* ================= LINUX / macOS (POSIX) ================= */
#include <unistd.h>
#include <termios.h>
#include <sys/select.h>

static struct termios oldTerm;

int initTerminal(void) {
    if (!isatty(STDIN_FILENO)) return -1;
    tcgetattr(STDIN_FILENO, &oldTerm);
    struct termios raw = oldTerm;
    raw.c_lflag &= ~(ICANON | ECHO);      /* no line buffering, no echo */
    raw.c_cc[VMIN]  = 0;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    return 0;
}

void restoreTerminal(void) {
    tcsetattr(STDIN_FILENO, TCSANOW, &oldTerm);
}

void clearScreen(void) {
    /* ANSI: clear screen + home cursor (no flicker) */
    write(STDOUT_FILENO, "\033[2J\033[H", 7);
}

void sleepMs(int ms) {
    usleep((useconds_t)ms * 1000);
}

int keyPressed(void) {
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    struct timeval tv = {0, 0};           /* don't wait */
    return select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv) > 0;
}

int readKey(void) {
    unsigned char c;
    if (read(STDIN_FILENO, &c, 1) != 1) return KEY_NONE;

    if (c == 27) {                         /* ESC, or arrow prefix ESC [ A/B/C/D */
        struct timeval tv = {0, 10000};    /* wait 10 ms for the rest */
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(STDIN_FILENO, &fds);
        if (select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv) > 0) {
            unsigned char seq[2];
            if (read(STDIN_FILENO, &seq[0], 1) == 1 &&
                read(STDIN_FILENO, &seq[1], 1) == 1 &&
                seq[0] == '[') {
                switch (seq[1]) {
                    case 'A': return KEY_UP;
                    case 'B': return KEY_DOWN;
                    case 'C': return KEY_RIGHT;
                    case 'D': return KEY_LEFT;
                }
            }
            return KEY_NONE;
        }
        return 27;                         /* plain ESC pressed */
    }
    return c;
}

#endif