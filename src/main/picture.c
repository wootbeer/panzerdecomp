/* 06025BC4: pictures with their middle where they are put, from a list */
#include "drawing.h"

typedef struct { short colour, picture, at[2]; } Shown;
typedef struct { short colour, picture, x; } ShownInLine;
typedef struct { char unknown_00[28]; short at[2]; } Middle;
typedef struct {
    char unknown_00[13], step, unknown_0e[2];
    Middle *parent;                     /* 10 */
    unsigned long count;                /* 14 */
} Turner;
extern short ram_0604624C[20];
void draw_06025C88(int colour, int picture, short *at);

/* a list of them ends with a negative number */
void draw_list(Shown *s)
{
    while (s->colour >= 0) {
        draw_06025C88(s->colour, s->picture, s->at);
        s++;
    }
}

void draw_line_of_pictures(ShownInLine *s, short y)
{
    short at[2];

    while (s->colour >= 0) {
        at[0] = s->x;
        at[1] = y;
        draw_06025C88(s->colour, s->picture, at);
        s++;
    }
}

void step_06025C36(Turner *t)
{
    unsigned long n;

    switch (t->step) {
    case 0:
        t->count = 0;
        t->step++;
    case 1:
        draw_06025C88(256, ram_0604624C[t->count], t->parent->at);
        t->count++;
        if (t->count >= 20) t->count = 0;
        break;
    }
}

void draw_06025C88(int colour, int picture, short *at)
{
    Command *c = drawn.command++;
    Picture *p;
    Entry *n;

    c->control = 0x1000;
    c->mode = colour == 128 || colour == 0x4080 ? 128 : 160;
    c->colour = colour;
    p = &pictures[picture];
    c->address = p->address;
    c->size = p->size;
    c->xa = at[0];
    c->ya = -at[1];
    drawn.last = ((long)c - COMMANDS) >> 3;
    drawn.commands++;
    n = drawn.next;
    n->depth = 0;
    n->first = drawn.last;
    n->last = drawn.last;
    drawn.next++;
    drawn.count++;
}
