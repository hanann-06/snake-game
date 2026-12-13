# Snake Game (C, Win32)

A Snake game written in C for a Data Structures and Algorithms project. It runs in its own window using the Windows API (no console, no extra libraries), and the snake itself is stored as a **doubly linked list**.

## Features

- Classic snake gameplay: eat the red box, grow longer, don't hit the walls or yourself
- Pastel checkerboard background with a pink snake (brighter head, darker body)
- Score shown live in the window title
- Restart instantly after game over
- Smooth, flicker-free drawing (everything is drawn off-screen, then copied to the window once per frame)

## Controls

| Key | Action |
|---|---|
| Arrow keys or `W` `A` `S` `D` | Steer the snake |
| `Enter` | Restart after game over |
| `Esc` | Quit |

## Data structure: the snake as a doubly linked list

The snake is a doubly linked list used as a deque (double-ended queue). The head of the list is the head of the snake, and the tail of the list is the tail of the snake.

```c
typedef struct Node {
    int x, y;
    struct Node *prev, *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    int length;
} Snake;
```

Each game tick works like this:

1. Work out the cell the head is moving into.
2. If that cell holds food, the snake grows: just push a new head.
3. Otherwise push a new head **and** pop the tail, so the snake appears to slide forward.

| Operation | Function | Time |
|---|---|---|
| Add a segment at the head | `snake_push_head` | O(1) |
| Remove a segment from the tail | `snake_pop_tail` | O(1) |
| Check if a cell is on the snake | `snake_contains` | O(n) |
| Free the whole snake | `snake_clear` | O(n) |

Moving and growing are constant time. The self-collision check and the food placement check each scan the list, so a full game tick is O(n) in the snake's length. Memory is allocated with `malloc` when a node is pushed and released with `free` when it is popped or when the list is cleared.

An array-based snake would have to shift every segment on every move (O(n)). The linked list avoids that.

## Project structure

| File | Responsibility |
|---|---|
| `snake.h` / `snake.c` | The linked-list data structure (no game or Windows code) |
| `loopingthegame.h` / `loopingthegame.c` | Game rules: movement, direction changes, food spawning, collisions, scoring |
| `main.c` | Windows window, timer, keyboard input, and drawing |

## Build and run

You need **gcc for Windows** (for example MinGW-w64) on your `PATH`.

```
gcc -Wall -o snake.exe main.c loopingthegame.c snake.c -mwindows -lgdi32
.\snake.exe
```

Run the commands from PowerShell, cmd, or Windows Terminal in the project folder.

## Possible improvements

- Speed that increases as the score goes up
- Pause key
- High score saved to a file
- Hash set for O(1) collision checks

## Platform

Windows only, because it uses the Win32 API for the window and graphics.