#include <stdlib.h>
#include "snake.h"

void snake_init(Snake *s) {
    s->head = s->tail = NULL;
    s->length = 0;
}

void snake_push_head(Snake *s, int x, int y) {
    Node *n = malloc(sizeof(Node));
    if (!n) return;
    n->x = x; n->y = y;
    n->prev = NULL;
    n->next = s->head;
    if (s->head) s->head->prev = n;
    else         s->tail = n;
    s->head = n;
    s->length++;
}

void snake_pop_tail(Snake *s) {
    if (!s->tail) return;
    Node *t = s->tail;
    s->tail = t->prev;
    if (s->tail) s->tail->next = NULL;
    else         s->head = NULL;
    free(t);
    s->length--;
}

int snake_contains(const Snake *s, int x, int y) {
    for (Node *n = s->head; n; n = n->next)
        if (n->x == x && n->y == y) return 1;
    return 0;
}

void snake_clear(Snake *s) {
    while (s->tail) snake_pop_tail(s);
}