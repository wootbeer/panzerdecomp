/* 06030334, 060310E4: sprites, their moving pictures, and whether points and boxes are on the screen. */

#include "drawing.h"

typedef struct {
    char unknown_00[4];
    short picture;                      /* 04 */
    short unknown_06;
    unsigned short mode;                /* 08 */
    short unknown_0a;
    unsigned short colour;              /* 0C */
    unsigned short how;                 /* 0E: a sprite is scaled */
    char unknown_10[10];
    short at[8];                        /* 1A: up to four corners */
    long place[3];                      /* 2C */
} Sprite;

typedef struct {
    char unknown_00[6];
    unsigned short mode, colour;        /* 06 */
} Look;

typedef struct {
    signed char time, unknown_01[7];
} Moment;

typedef struct {
    signed char state;                  /* 00: 1: it starts again; 2: the next picture */
    signed char unknown_01, count, left, now;
    char unknown_05[7];
    Moment *moments;                    /* 0C */
} Moving;

extern long *top_matrix;
int see_point(long *p, short *to);
int project(long *p, short *to);
void transform_0601F2BC(long *from, long *to, long *m);

#pragma inline(add_entry)
static void add_entry(Drawn *d, long depth)
{
    Entry *n = d->next;

    n->depth = depth;
    n->first = d->last;
    n->last = d->last;
    d->next++;
    d->count++;
}

void draw_sprite(Sprite *s)
{
    Drawn *d = &drawn;
    Command *c = d->command++;
    Picture *p;

    c->control = 0x1000;
    c->mode = s->mode;
    c->colour = s->colour;
    p = &pictures[s->picture];
    c->address = p->address;
    c->size = p->size;
    c->xa = s->at[0];
    c->ya = -s->at[1];
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    add_entry(d, 0);
}

/* the same between two corners, or, if how is given, from a place, so wide and so high */
void draw_sprite_scaled(Sprite *s)
{
    Drawn *d = &drawn;
    Command *c = d->command++;
    Picture *p;

    c->mode = s->mode;
    c->colour = s->colour;
    p = &pictures[s->picture];
    c->address = p->address;
    c->size = p->size;
    if (s->how == 0) {
        c->control = 0x1001;
        c->xa = s->at[0];
        c->ya = -s->at[1];
        c->xc = s->at[4];
        c->yc = -s->at[5];
    } else {
        c->control = s->how | 0x1001;
        c->xa = s->at[0];
        c->ya = -s->at[1];
        c->xb = s->at[2];
        c->yb = s->at[3];
    }
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    add_entry(&drawn, 0);
}

/* by its four corners */
void draw_sprite_corners(Sprite *s)
{
    Drawn *d = &drawn;
    Command *c = d->command++;
    Picture *p;

    c->control = 0x1002;
    c->mode = s->mode;
    c->colour = s->colour;
    p = &pictures[s->picture];
    c->address = p->address;
    c->size = p->size;
    c->xa = s->at[0];
    c->ya = -s->at[1];
    c->xb = s->at[2];
    c->yb = -s->at[3];
    c->xc = s->at[4];
    c->yc = -s->at[5];
    c->xd = s->at[6];
    c->yd = -s->at[7];
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    add_entry(d, 0);
}

/* a surface of one colour, its edge alone, and a line */
void draw_surface_of(Sprite *s)
{
    Drawn *d = &drawn;
    Command *c = d->command++;

    c->control = 0x1004;
    c->mode = 192;
    c->colour = s->colour;
    c->xa = s->at[0];
    c->ya = -s->at[1];
    c->xb = s->at[2];
    c->yb = -s->at[3];
    c->xc = s->at[4];
    c->yc = -s->at[5];
    c->xd = s->at[6];
    c->yd = -s->at[7];
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    add_entry(d, 0);
}

void draw_edge_of(Sprite *s)
{
    Drawn *d = &drawn;
    Command *c = d->command++;

    c->control = 0x1005;
    c->mode = 192;
    c->colour = s->colour;
    c->xa = s->at[0];
    c->ya = -s->at[1];
    c->xb = s->at[2];
    c->yb = -s->at[3];
    c->xc = s->at[4];
    c->yc = -s->at[5];
    c->xd = s->at[6];
    c->yd = -s->at[7];
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    add_entry(d, 0);
}

void draw_line_of(Sprite *s)
{
    Drawn *d = &drawn;
    Command *c = d->command++;

    c->control = 0x1006;
    c->mode = 192;
    c->colour = s->colour;
    c->xa = s->at[0];
    c->ya = -s->at[1];
    c->xb = s->at[2];
    c->yb = -s->at[3];
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    add_entry(d, 0);
}

/* 060306DC: a sprite at a place, as large as it looks from here */
void draw_sprite_at(Sprite *s)
{
    long at[3];
    long size[3];
    short to[2];
    short wide[2];
    Drawn *d;
    Command *c;
    Picture *p;

    transform_0601F2BC(s->place, at, top_matrix);
    if (project(at, to) == 0) return;
    size[0] = s->at[2];
    size[1] = s->at[3];
    size[2] = at[2];
    project(size, wide);
    d = &drawn;
    c = d->command++;
    c->control = s->how | 0x1001;
    c->mode = s->mode;
    c->colour = s->colour;
    p = &pictures[s->picture];
    c->address = p->address;
    c->size = p->size;
    c->xa = to[0];
    c->ya = -to[1];
    c->xb = wide[0];
    c->yb = wide[1];
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    add_entry(d, at[2] >> 4);
}

/* a line of letters, eight dots each */
void draw_letters(short *at, unsigned char *s, unsigned short colour)
{
    unsigned short x = 0;
    unsigned short letter;
    Drawn *d = &drawn;
    Command *c;
    Picture *p;

    while ((letter = *s++) != 0) {
        c = d->command++;
        c->control = 0x1000;
        c->mode = 0;
        c->colour = colour;
        p = &pictures[letter - 32];
        c->address = p->address;
        c->size = p->size;
        c->xa = at[0] + x - 176;
        c->ya = at[1] - 111;
        d->last = ((long)c - COMMANDS) >> 3;
        d->commands++;
        add_entry(d, 0);
        x += 8;
    }
}

/* a number, by its eight digits of 16 */
void draw_number_06030A6C(short *at, unsigned long value)
{
    char digits[17] = "0123456789ABCDEF";
    short x = 0;
    unsigned short letter;
    Drawn *d = &drawn;
    Command *c;
    Picture *p;
    int n;

    for (n = 8; n != 0; n--) {
        c = d->command++;
        letter = (unsigned char)digits[(value & 0xf0000000) >> 28];
        value <<= 4;
        c->control = 0x1000;
        c->mode = 0x80;
        c->colour = 0x70;
        p = &pictures[letter - 32];
        c->address = p->address;
        c->size = p->size;
        c->xa = at[0] + x - 111;
        c->ya = at[1] - 176;
        d->last = ((long)c - COMMANDS) >> 3;
        d->commands++;
        add_entry(d, 0);
        x += 8;
    }
}

/* between two corners */
void draw_stretched(Look *l, int picture, short *at)
{
    Command *c = drawn.command++;
    Picture *p;
    short *q;

    c->control = 0x1001;
    c->mode = l->mode;
    c->colour = l->colour;
    p = &pictures[picture];
    c->address = p->address;
    c->size = p->size;
    q = at;
    c->xa = at[0];
    c->ya = -q[1];
    c->xc = q[2];
    c->yc = -q[3];
    drawn.last = ((long)c - COMMANDS) >> 3;
    drawn.commands++;
}

/* around a middle, so wide and so high */
void draw_scaled(Look *l, int picture, short *at)
{
    Command *c = drawn.command++;
    Picture *p;
    short *q;

    c->control = 0x1a01;
    c->mode = l->mode;
    c->colour = l->colour;
    p = &pictures[picture];
    c->address = p->address;
    c->size = p->size;
    q = at;
    c->xa = at[0];
    c->ya = -q[1];
    c->xb = q[2];
    c->yb = q[3];
    drawn.last = ((long)c - COMMANDS) >> 3;
    drawn.commands++;
}

int next_picture(Moving *m)
{
    m->state = 0;
    if (--m->left == 0) {
        m->state = 2;
        if (++m->now == m->count) {
            m->now = 0;
            m->state = 1;
        }
        m->left = m->moments[m->now].time;
    }
    return m->state;
}

int is_seen(long *p, short *to)
{
    if (see_point(p, to)) return 1;
    return 0;
}

int is_seen_by(long *p, long *m, short *to)
{
    long a[3];

    transform_0601F2BC(p, a, m);
    if (see_point(a, to)) return 1;
    return 0;
}

int is_point_seen(long *p, short *to, long *depth)
{
    long a[3];
    long *m = top_matrix;

    transform_0601F2BC(p, a, m);
    if (see_point(a, to)) {
        *depth = a[2];
        return 1;
    }
    return 0;
}

/* to gets the middle and how far the box goes from there */
int is_box_seen(long *p, long *size, short *to)
{
    long b[3];

    b[0] = size[0];
    b[1] = size[1];
    b[2] = p[2];
    if (see_point(p, to)) {
        project(b, to + 2);
        return 1;
    }
    return 0;
}

int is_box_seen_by(long *p, long *size, long *m, short *to)
{
    long a[3], b[3];

    transform_0601F2BC(p, a, m);
    b[0] = size[0];
    b[1] = size[1];
    b[2] = a[2];
    if (see_point(a, to)) {
        project(b, to + 2);
        return 1;
    }
    return 0;
}

int is_box_at_seen(long *p, long *size, short *to, long *depth)
{
    long a[3], b[3];
    long *m = top_matrix;

    transform_0601F2BC(p, a, m);
    b[0] = size[0];
    b[1] = size[1];
    b[2] = a[2];
    if (see_point(a, to)) {
        project(b, to + 2);
        *depth = a[2];
        return 1;
    }
    return 0;
}

int are_two_seen(long p[2][3], short to[2][2])
{
    if (see_point(&p[0][0], &to[0][0]) && see_point(&p[1][0], &to[1][0])) return 1;
    return 0;
}

int are_four_seen(long p[4][3], short to[4][2])
{
    if (see_point(p[0], to[0]) && see_point(p[1], to[1]) && see_point(p[2], to[2]) && see_point(p[3], to[3])) return 1;
    return 0;
}
