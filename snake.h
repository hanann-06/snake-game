#ifndef SNAKE_H
#define SNAKE_H

typedef struct Node {
    int x, y;
    struct Node *prev, *next;
} Node;

typedef struct {
    Node *head;   /* front of the snake */
    Node *tail;   /* back of the snake  */
    int length;
} Snake;

void snake_init(Snake *s);
void snake_push_head(Snake *s, int x, int y);   /* O(1) */
void snake_pop_tail(Snake *s);                  /* O(1) */
int  snake_contains(const Snake *s, int x, int y);  /* O(n) */
void snake_clear(Snake *s);

#endif