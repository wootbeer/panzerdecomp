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
#define IS_OFF(x, y) ((x) < -512 || (x) > 512 || (y) < -512 || (y) > 512)
#define OFF_SCREEN(p) ((p).x < -512 || (p).x > 512 || (p).y < -512 || (p).y > 512)
/* where the matrix is */
#define GET_PLACE(v) { \
    Matrix *m = top_matrix; \
    v[0] = (*m)[9]; \
    v[1] = (*m)[10]; \
    v[2] = (*m)[11]; \
}
#define SINES ((long *)0x200000)
#define COSINES ((long *)0x201000)
#define SET_PICTURE(c, n) { \
    Picture *p = &pictures[n]; \
    c->address = p->address; \
    c->size = p->size; \
}
/* the last command is sorted by its depth */
#define ADD_ENTRY(drawn, z) { \
    Drawn *e = drawn; \
    Entry *n = e->next; \
    n->depth = (z) >> 4; \
    n->first = e->last; \
    n->last = e->last; \
    e->next++; \
    e->count++; \
}
typedef long Matrix[12];
extern Matrix *top_matrix;
int project(long *v, Pixel *to);
int see_point(long *v, Pixel *to);
short arctangent(long y, long x);
long fixed_mul(long a, long b);
void draw_edge(void *shape, long depth, unsigned short colour);
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *v);
void draw_0601D114(long *place, Shape *s, unsigned short control, unsigned short mode, unsigned short colour, Shades *shades);
void draw_0601D4E8(Shape *s, unsigned short control, unsigned short mode, unsigned short colour, Shades *shades);
/* 0601DC8C: the edge of a square around a place, so many units to each side */
#pragma inline(sq)
#include "task.h"
extern unsigned long ram_0604AF20[];
extern char ram_06045B14[];
extern long text_x, text_y;
void print_060274F4(char *s, ...);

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

void step_0601CF54(Task *t)
{
    switch (t->step) {
    case 0:
        ram_0604AF20[0] = 0;
        t->step++;
    case 1:
        if (ram_0604AF20[0] >= 1023) {
            text_x = 15;
            text_y = 20;
            print_060274F4(ram_06045B14);
        }
    }
}

long count_0601CFB4(long n)
{
    long first = ram_0604AF20[0] + 1;

    if ((ram_0604AF20[0] += n) >= 1023) {
        text_x = 15;
        text_y = 20;
        print_060274F4(ram_06045B14);
    }
    return first;
}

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
    short to[4];
    short by[2];
    Drawn *d;
    Command *c;

    if (place[2] > 0x7d000 || place[2] < 128) return;
    if (place[2] < 2560) {
        {
            short *b = by;
            {
                short *p = to;

                project(place, (Pixel *)p);
                at[0] = s->x;
                at[1] = s->y;
                at[2] = 2560;
                project(at, (Pixel *)b);
                p[0] += b[0];
                p[1] -= b[1];
                if (IS_OFF(p[0], p[1])) return;
            }
            at[0] = s->width;
            at[1] = s->height;
            project(at, (Pixel *)b);
            {
                short *p = to;

                p[2] = p[0] + b[0];
                p[3] = p[1] - b[1];
                if (IS_OFF(p[2], p[3])) return;
            }
        }
    } else
        {
            short *p = to;

            at[0] = place[0] + s->x;
            at[1] = place[1] - s->y;
            at[2] = place[2];
            project(at, (Pixel *)p);
            if (IS_OFF(p[0], p[1])) return;
            at[0] += s->width;
            at[1] -= s->height;
            project(at, (Pixel *)&p[2]);
            if (IS_OFF(p[2], p[3])) return;
        }
    d = &drawn;
    c = d->command++;
    c->control = control | 1;
    c->mode = mode;
    SET_PICTURE(c, s->picture)
    c->colour = colour;
    {
        short *p = to;

        c->xa = p[0];
        c->ya = -p[1];
        c->xc = p[2];
        c->yc = -p[3];
    }
    c->shading = (long)shades >> 3;
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    ADD_ENTRY(d, place[2])
}

void draw_0601D34A(long *place, Shape *s, unsigned short control, unsigned short mode, unsigned short colour, Shades *shades)
{
    long at[3];
    Pixel to[2];
    Pixel by;
    short *q;
    Drawn *d;
    Command *c;

    if (place[2] > 0x7d000 || place[2] < 128) return;
    at[0] = place[0] + s->x;
    at[1] = place[1] - s->y;
    at[2] = place[2];
    project(at, (Pixel *)(q = &to[0].x));
    if (IS_OFF(q[0], q[1])) return;
    at[0] += s->width;
    at[1] -= s->height;
    project(at, (Pixel *)&q[2]);
    if (IS_OFF(q[2], q[3])) return;
    d = &drawn;
    c = d->command++;
    c->control = control | 1;
    c->mode = mode;
    SET_PICTURE(c, s->picture)
    c->colour = colour;
    {
        short *p = q;

        c->xa = p[0];
        c->ya = -p[1];
        c->xc = p[2];
        c->yc = -p[3];
    }
    c->shading = (long)shades >> 3;
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    ADD_ENTRY(d, place[2])
}

void draw_0601D4E8(Shape *s, unsigned short control, unsigned short mode, unsigned short colour, Shades *shades)
{
    long at[3];
    short to[4];
    Pixel by;
    Drawn *d;
    Command *c;

    GET_PLACE(at)
    if (at[2] > 0x7d000 || at[2] < 128) return;
    if (at[2] < 2560) {
        {
            {
                short *p = to;

                project(at, (Pixel *)to);
                if (IS_OFF(p[0], p[1])) return;
            }
            at[0] = s->x;
            at[1] = s->y;
            at[2] = 2560;
            project(at, &by);
            {
                short *p = to;

                p[0] += by.x;
                p[1] -= by.y;
                if (IS_OFF(p[0], p[1])) return;
            }
            at[0] = s->width;
            at[1] = s->height;
            project(at, &by);
            {
                short *p = to;

                p[2] = p[0] + by.x;
                p[3] = p[1] - by.y;
                if (IS_OFF(p[2], p[3])) return;
            }
        }
    } else
        {
            short *p = to;

            at[0] += s->x;
            at[1] -= s->y;
            project(at, (Pixel *)p);
            if (IS_OFF(p[0], p[1])) return;
        }
        at[0] += s->width;
        at[1] -= s->height;
        {
            short *p = to;

            project(at, (Pixel *)&to[2]);
            if (IS_OFF(p[2], p[3])) return;
        }
    d = &drawn;
    c = d->command++;
    c->control = control | 1;
    c->mode = mode;
    SET_PICTURE(c, s->picture)
    c->colour = colour;
    {
        short *p = to;

        c->xa = p[0];
        c->ya = -p[1];
        c->xc = p[2];
        c->yc = -p[3];
    }
    c->shading = (long)shades >> 3;
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    ADD_ENTRY(d, at[2])
}

/* the same without what's done near by */
void draw_0601D788(Shape *s, unsigned short control, unsigned short mode, unsigned short colour, Shades *shades)
{
    long at[3];
    Pixel to[2];
    register Pixel by;
    register short *q;
    register Drawn *d;
    register Command *c;

    GET_PLACE(at)
    if (at[2] > 0x7d000 || at[2] < 128) return;
    at[0] += s->x;
    at[1] -= s->y;
    project(at, (Pixel *)(q = &to[0].x));
    if (IS_OFF(q[0], q[1])) return;
    at[0] += s->width;
    at[1] -= s->height;
    project(at, (Pixel *)&q[2]);
    if (IS_OFF(q[2], q[3])) return;
    d = &drawn;
    c = d->command++;
    c->control = control | 1;
    c->mode = mode;
    SET_PICTURE(c, s->picture)
    c->colour = colour;
    {
        short *p = q;

        c->xa = p[0];
        c->ya = -p[1];
        c->xc = p[2];
        c->yc = -p[3];
    }
    c->shading = (long)shades >> 3;
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    ADD_ENTRY(d, at[2])
}

/* a line of light: the picture is stretched from one place to another, so wide as each is far */
#define XY(corner) ((short *)corner)            /* x and y of each corner, in turn */
void draw_0601D938(long *from, long *to, Shape *s, unsigned short control, unsigned short mode, unsigned short colour, Shades *shades)
{
    long size[3];
    long corner[4];
    Pixel wide[2];
    short across[2], up[2];
    short angle;
    Pixel *p;
    Drawn *d;
    Command *c;

    if (!see_point(from, (Pixel *)corner)) return;
    if (!see_point(to, (Pixel *)&corner[3])) return;
    XY(corner)[2] = XY(corner)[0];
    XY(corner)[3] = XY(corner)[1];
    XY(corner)[4] = XY(corner)[6];
    XY(corner)[5] = XY(corner)[7];
    size[0] = s->width;
    size[1] = s->height;
    size[2] = from[2];
    project(size, &wide[0]);
    size[2] = to[2];
    project(size, &wide[1]);
    if (XY(corner)[7] - XY(corner)[1] == 0 && XY(corner)[6] - XY(corner)[0] == 0) {
        across[0] = 0;
        up[0] = wide[0].x / 2;
        across[1] = 0;
        up[1] = wide[1].x / 2;
    } else {
        angle = arctangent(XY(corner)[7] - XY(corner)[1], XY(corner)[6] - XY(corner)[0]);
        across[0] = fixed_mul(wide[0].x / 2, *(long *)((angle & 4095) * 4 + 0x200000));
        up[0] = fixed_mul(wide[0].x / 2, *(long *)((angle & 4095) * 4 + 0x201000));
        across[1] = fixed_mul(wide[1].x / 2, *(long *)((angle & 4095) * 4 + 0x200000));
        up[1] = fixed_mul(wide[1].x / 2, *(long *)((angle & 4095) * 4 + 0x201000));
    }
    XY(corner)[0] += across[0] - up[0];
    XY(corner)[1] += -up[0] - across[0];
    XY(corner)[2] += -across[0] - up[0];
    XY(corner)[3] += up[0] - across[0];
    XY(corner)[4] += -across[1] + up[1];
    XY(corner)[5] += up[1] + across[1];
    XY(corner)[6] += across[1] + up[1];
    XY(corner)[7] += -up[1] + across[1];
    for (p = (Pixel *)corner; p < (Pixel *)corner + 4; p++) {
        if (OFF_SCREEN(*p)) return;
    }
    d = &drawn;
    c = d->command++;
    c->control = control | 2;
    c->mode = mode;
    SET_PICTURE(c, s->picture)
    c->colour = colour;
    c->xa = XY(corner)[0];
    c->ya = -XY(corner)[1];
    c->xb = XY(corner)[2];
    c->yb = -XY(corner)[3];
    c->xc = XY(corner)[4];
    c->yc = -XY(corner)[5];
    c->xd = XY(corner)[6];
    c->yd = -XY(corner)[7];
    c->shading = (long)shades >> 3;
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    ADD_ENTRY(d, from[2] + to[2] >> 1)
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
