/* 0601D34A: a picture is drawn upright, so big as it's far, at a place or where the matrix is. */

#include "drawing.h"

typedef struct {
    short x, y;                         /* 00: of its first corner, from the place */
    short width, height;                /* 04 */
    unsigned short picture;             /* 08 */
} Shape;

typedef struct { short x, y; } Pixel;

#define OFF_SCREEN(p) ((p).x < -512 || (p).x > 512 || (p).y < -512 || (p).y > 512)

/* where the matrix is */
#define GET_PLACE(v) { \
    long *m = top_matrix; \
    v[0] = m[9]; \
    v[1] = m[10]; \
    v[2] = m[11]; \
}

#define SET_PICTURE(c, n) do { \
    Picture *p = &pictures[n]; \
    c->address = p->address; \
    c->size = p->size; \
} while (0)

/* the last command is sorted by its depth */
#define ADD_ENTRY(z) { \
    Drawn *d = &drawn; \
    Entry *n = d->next; \
    n->depth = (z) >> 4; \
    n->first = d->last; \
    n->last = d->last; \
    d->next++; \
    d->count++; \
}

extern long *top_matrix;
int project(long *v, Pixel *to);

void draw_0601D34A(long *place, Shape *s, unsigned short control, unsigned short mode, unsigned short colour, Shades *shades)
{
    Pixel by;
    long at[3];
    Pixel to[2];
    Command *c;

    if (place[2] > 0x7d000 || place[2] < 128) return;
    at[0] = place[0] + s->x;
    at[1] = place[1] - s->y;
    at[2] = place[2];
    project(at, &to[0]);
    if (OFF_SCREEN(to[0])) return;
    at[0] += s->width;
    at[1] -= s->height;
    project(at, &to[1]);
    if (OFF_SCREEN(to[1])) return;
    c = drawn.command++;
    c->control = control | 1;
    c->mode = mode;
    SET_PICTURE(c, s->picture);
    c->colour = colour;
    c->xa = to[0].x;
    c->ya = -to[0].y;
    c->xc = to[1].x;
    c->yc = -to[1].y;
    c->shading = (long)shades >> 3;
    drawn.last = ((long)c - COMMANDS) >> 3;
    drawn.commands++;
    ADD_ENTRY(place[2])
}

void draw_0601D4E8(Shape *s, unsigned short control, unsigned short mode, unsigned short colour, Shades *shades)
{
    Pixel by;
    long at[3];
    Pixel to[2];
    Command *c;

    GET_PLACE(at)
    if (at[2] > 0x7d000 || at[2] < 128) return;
    if (at[2] < 2560) {
        project(at, &to[0]);
        if (OFF_SCREEN(to[0])) return;
        at[0] = s->x;
        at[1] = s->y;
        at[2] = 2560;
        project(at, &by);
        to[0].x += by.x;
        to[0].y -= by.y;
        if (OFF_SCREEN(to[0])) return;
        at[0] = s->width;
        at[1] = s->height;
        project(at, &by);
        to[1].x = to[0].x + by.x;
        to[1].y = to[0].y - by.y;
        if (OFF_SCREEN(to[1])) return;
    } else {
        at[0] += s->x;
        at[1] -= s->y;
        project(at, &to[0]);
        if (OFF_SCREEN(to[0])) return;
        at[0] += s->width;
        at[1] -= s->height;
        project(at, &to[1]);
        if (OFF_SCREEN(to[1])) return;
    }
    c = drawn.command++;
    c->control = control | 1;
    c->mode = mode;
    SET_PICTURE(c, s->picture);
    c->colour = colour;
    c->xa = to[0].x;
    c->ya = -to[0].y;
    c->xc = to[1].x;
    c->yc = -to[1].y;
    c->shading = (long)shades >> 3;
    drawn.last = ((long)c - COMMANDS) >> 3;
    drawn.commands++;
    ADD_ENTRY(at[2])
}
