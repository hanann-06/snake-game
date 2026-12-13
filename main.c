#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "loopingthegame.h"

#define CELL 24
#define TIMER_ID 1

static Game game;
static int lastScore = -1;

static void fillCell(HDC dc, int x, int y, COLORREF c) {
    HBRUSH b = CreateSolidBrush(c);
    RECT r = { x * CELL + 1, y * CELL + 1, (x + 1) * CELL - 1, (y + 1) * CELL - 1 };
    FillRect(dc, &r, b);
    DeleteObject(b);
}

static void paint(HWND hwnd) {
    PAINTSTRUCT ps;
    HDC dc = BeginPaint(hwnd, &ps);
    int w = COLS * CELL, h = ROWS * CELL;

    HDC mem = CreateCompatibleDC(dc);
    HBITMAP bmp = CreateCompatibleBitmap(dc, w, h);
    HBITMAP old = SelectObject(mem, bmp);

    HBRUSH bg = CreateSolidBrush(RGB(20, 20, 30));
    RECT all = { 0, 0, w, h };
    FillRect(mem, &all, bg);
    DeleteObject(bg);

    fillCell(mem, game.foodX, game.foodY, RGB(230, 60, 60));

    /* walk the linked list from head to tail */
    for (Node *n = game.snake.head; n; n = n->next)
        fillCell(mem, n->x, n->y,
                 n == game.snake.head ? RGB(120, 255, 120) : RGB(50, 180, 80));

    if (game.gameOver) {
        SetBkMode(mem, TRANSPARENT);
        SetTextColor(mem, RGB(255, 255, 255));
        char msg[96];
        sprintf(msg, "GAME OVER - score %d\nPress ENTER to restart", game.score);
        RECT mid = { 0, h / 2 - 20, w, h / 2 + 20 };
        DrawText(mem, msg, -1, &mid, DT_CENTER);
    }

    BitBlt(dc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
    SelectObject(mem, old);
    DeleteObject(bmp);
    DeleteDC(mem);
    EndPaint(hwnd, &ps);
}

static void updateTitle(HWND hwnd) {
    if (game.score == lastScore) return;
    lastScore = game.score;
    char t[64];
    sprintf(t, "Snake - Score: %d", game.score);
    SetWindowText(hwnd, t);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE:
        SetTimer(hwnd, TIMER_ID, 120, NULL);
        return 0;
    case WM_TIMER:
        game_step(&game);
        updateTitle(hwnd);
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;
    case WM_KEYDOWN:
        if (wp == VK_UP    || wp == 'W') game_set_dir(&game, UP);
        if (wp == VK_DOWN  || wp == 'S') game_set_dir(&game, DOWN);
        if (wp == VK_LEFT  || wp == 'A') game_set_dir(&game, LEFT);
        if (wp == VK_RIGHT || wp == 'D') game_set_dir(&game, RIGHT);
        if (wp == VK_ESCAPE) DestroyWindow(hwnd);
        if (wp == VK_RETURN && game.gameOver) { game_reset(&game); updateTitle(hwnd); }
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT:
        paint(hwnd);
        return 0;
    case WM_DESTROY:
        snake_clear(&game.snake);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR cmd, int show) {
    srand((unsigned)time(NULL));
    snake_init(&game.snake);
    game_reset(&game);

    WNDCLASS wc = {0};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.lpszClassName = "SnakeWin";
    RegisterClass(&wc);

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT r = { 0, 0, COLS * CELL, ROWS * CELL };
    AdjustWindowRect(&r, style, FALSE);

    CreateWindow("SnakeWin", "Snake - Score: 0", style | WS_VISIBLE,
                 CW_USEDEFAULT, CW_USEDEFAULT,
                 r.right - r.left, r.bottom - r.top,
                 NULL, NULL, hInst, NULL);

    MSG m;
    while (GetMessage(&m, NULL, 0, 0)) {
        TranslateMessage(&m);
        DispatchMessage(&m);
    }
    return 0;
}
