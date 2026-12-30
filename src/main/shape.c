/* 0601CFEE: a picture is drawn upright, so big as it's far, at a place or where the matrix is; and small tasks that draw one so. */

#include "drawing.h"

typedef struct {
    short x, y;                         /* 00: of its first corner, from the place */
    short width, height;                /* 04 */
    unsigned short picture;             /* 08 */
} Shape;

typedef struct { short x, y; } Pixel;

typedef struct {
    void *task[3];
    long unknown_0c[16];
    long at[3];                         /* 4C */
    long unknown_58[4];
    long to[3];                         /* 68 */
    short now;                          /* 74 */
} Puff;

extern char ram_06045B24[], ram_06045B56[], ram_06045B92[];     /* Shapes, ten bytes each */

#define OFF_SCREEN(p) ((p).x < -512 || (p).x > 512 || (p).y < -512 || (p).y > 512)

/* where the matrix is */
#define GET_PLACE(v) { \
    long *m = top_matrix; \
    v[0] = m[9]; \
    v[1] = m[10]; \
    v[2] = m[11]; \
}

#define SET_PICTURE(c, n) { \
    Picture *p = &pictures[n]; \
    c->address = p->address; \
    c->size = p->size; \
}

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
void draw_edge(void *shape, long depth, unsigned short colour);
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *v);
void draw_0601D114(long *place, Shape *s, unsigned short control, unsigned short mode, unsigned short colour, Shades *shades);
void draw_0601D4E8(Shape *s, unsigned short control, unsigned short mode, unsigned short colour, Shades *shades);

void step_0601CFEE(Puff *t)
{
    push_matrix();
    translate_top(t->at);
    draw_0601D4E8((Shape *)&ram_06045B24[(char)((char)t->now * 10)], 4096, 128, 1552, 0);
    pop_matrix();
    if (++t->now >= 5U) t->task[0] = 0;
}

void step_0601D070(Puff *t)
{
    draw_0601D114(t->to, (Shape *)&ram_06045B56[(char)((char)t->now * 10)], 4096, 128, 1568, 0);
    if (++t->now >= 6U) t->task[0] = 0;
}

void step_0601D0BA(Puff *t)
{
    draw_0601D114(t->to, (Shape *)&ram_06045B92[(char)((char)t->now * 10)], 4096, 128, 1632, 0);
    if (++t->now >= 3U) t->task[0] = 0;
}

void draw_0601D114(long *place, Shape *s, unsigned short control, unsigned short mode, unsigned short colour, Shades *shades)
{
    long at[3];
    struct { Pixel a, b; } to;
    Pixel by;
    Command *c;

    if (place[2] > 0x7d000 || place[2] < 128) return;
    if (place[2] < 2560) {
        project(place, &to.a);
        at[0] = s->x;
        at[1] = s->y;
        at[2] = 2560;
        project(at, &by);
        to.a.x += by.x;
        to.a.y -= by.y;
        if (OFF_SCREEN(to.a)) return;
        at[0] = s->width;
        at[1] = s->height;
        project(at, &by);
        to.b.x = to.a.x + by.x;
        to.b.y = to.a.y - by.y;
        if (OFF_SCREEN(to.b)) return;
    } else {
        at[0] = place[0] + s->x;
        at[1] = place[1] - s->y;
        at[2] = place[2];
        project(at, &to.a);
        if (OFF_SCREEN(to.a)) return;
        at[0] += s->width;
        at[1] -= s->height;
        project(at, &to.b);
        if (OFF_SCREEN(to.b)) return;
    }
    c = drawn.command++;
    c->control = control | 1;
    c->mode = mode;
    SET_PICTURE(c, s->picture);
    c->colour = colour;
    c->xa = to.a.x;
    c->ya = -to.a.y;
    c->xc = to.b.x;
    c->yc = -to.b.y;
    c->shading = (long)shades >> 3;
    drawn.last = ((long)c - COMMANDS) >> 3;
    drawn.commands++;
    ADD_ENTRY(place[2])
}

void draw_0601D34A(long *place, Shape *s, unsigned short control, unsigned short mode, unsigned short colour, Shades *shades)
{
    long at[3];
    struct { Pixel a, b; } to;
    Pixel by;
    Command *c;

    if (place[2] > 0x7d000 || place[2] < 128) return;
    at[0] = place[0] + s->x;
    at[1] = place[1] - s->y;
    at[2] = place[2];
    project(at, &to.a);
    if (OFF_SCREEN(to.a)) return;
    at[0] += s->width;
    at[1] -= s->height;
    project(at, &to.b);
    if (OFF_SCREEN(to.b)) return;
    c = drawn.command++;
    c->control = control | 1;
    c->mode = mode;
    SET_PICTURE(c, s->picture);
    c->colour = colour;
    c->xa = to.a.x;
    c->ya = -to.a.y;
    c->xc = to.b.x;
    c->yc = -to.b.y;
    c->shading = (long)shades >> 3;
    drawn.last = ((long)c - COMMANDS) >> 3;
    drawn.commands++;
    ADD_ENTRY(place[2])
}

void draw_0601D4E8(Shape *s, unsigned short control, unsigned short mode, unsigned short colour, Shades *shades)
{
    long at[3];
    struct { Pixel a, b; } to;
    Pixel by;
    Command *c;

    GET_PLACE(at)
    if (at[2] > 0x7d000 || at[2] < 128) return;
    if (at[2] < 2560) {
        project(at, &to.a);
        if (OFF_SCREEN(to.a)) return;
        at[0] = s->x;
        at[1] = s->y;
        at[2] = 2560;
        project(at, &by);
        to.a.x += by.x;
        to.a.y -= by.y;
        if (OFF_SCREEN(to.a)) return;
        at[0] = s->width;
        at[1] = s->height;
        project(at, &by);
        to.b.x = to.a.x + by.x;
        to.b.y = to.a.y - by.y;
        if (OFF_SCREEN(to.b)) return;
    } else {
        at[0] += s->x;
        at[1] -= s->y;
        project(at, &to.a);
        if (OFF_SCREEN(to.a)) return;
        at[0] += s->width;
        at[1] -= s->height;
        project(at, &to.b);
        if (OFF_SCREEN(to.b)) return;
    }
    c = drawn.command++;
    c->control = control | 1;
    c->mode = mode;
    SET_PICTURE(c, s->picture);
    c->colour = colour;
    c->xa = to.a.x;
    c->ya = -to.a.y;
    c->xc = to.b.x;
    c->yc = -to.b.y;
    c->shading = (long)shades >> 3;
    drawn.last = ((long)c - COMMANDS) >> 3;
    drawn.commands++;
    ADD_ENTRY(at[2])
}

/* 0601DC8C: the edge of a square around a place, so many units to each side */
#pragma inline(sq)
static void sq(short *s, short *ax, short *ay, short *bx, short *by)
{
        s[0] = *ax - *bx / 2;
        s[1] = *ay + *by / 2;
        s[2] = *ax + *bx / 2;
        s[3] = *ay + *by / 2;
        s[4] = *ax + *bx / 2;
        s[5] = *ay - *by / 2;
        s[6] = *ax - *bx / 2;
        s[7] = *ay - *by / 2;
}
void draw_square_around(long *place, long size)
{
    struct { short at[8]; } s;
    struct { Pixel a, b; } to;
    long at[3];

    if (place[2] > 0x7d000 || place[2] < 128) return;
    project(place, &to.a);
    if (OFF_SCREEN(to.a)) return;
    at[0] = size;
    at[1] = size;
    at[2] = place[2];
    project(at, &to.b);
    if (OFF_SCREEN(to.b)) return;
    sq(s.at, &to.a.x, &to.a.y, &to.b.x, &to.b.y);
    draw_edge(&s, at[2], 0xffff);
}
