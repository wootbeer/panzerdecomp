/* 06031B60, 06031F54: lines. */

#include "drawing.h"

typedef struct { short x, y, to_x, to_y; } Line;

#define DRAW_LINE(MODE)                                 \
    Command *c = drawn.command++;                       \
    Entry *n;                                           \
    Line *q;                                           \
                                                        \
    c->control = 0x1006;                                \
    c->mode = MODE;                                     \
    c->colour = colour;                                 \
    q = p;                                              \
    c->xa = p->x;                                       \
    c->ya = -q->y;                                      \
    c->xb = q->to_x;                                     \
    c->yb = -q->to_y;                                    \
    drawn.last = ((long)c - COMMANDS) >> 3;             \
    drawn.commands++;                                   \
    n = drawn.next;                                     \
    n->depth = depth >> 4;                              \
    n->first = drawn.last;                              \
    n->last = drawn.last;                               \
    drawn.next++;                                       \
    drawn.count++

void draw_line(Line *p, long depth, short colour)
{
    DRAW_LINE(192);
}

/* that lets through what's behind it */
void draw_clear_line(Line *p, long depth, short colour)
{
    DRAW_LINE(195);
}
