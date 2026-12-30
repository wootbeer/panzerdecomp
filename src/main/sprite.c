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
    long place[3], second[3];           /* 2C */
} Sprite;
typedef struct {
    char unknown_00[6];
    unsigned short mode, colour;        /* 06 */
} Look;
typedef struct {                        /* a picture is made of pieces */
    short x, y, width, height;          /* its first corner, from the place */
    unsigned short picture;
} Piece;
typedef struct {
    signed char time, count, unknown_02[2];
    Piece *pieces;                      /* 04 */
} Moment;
typedef struct {
    signed char state;                  /* 00: 1: it starts again; 2: the next picture; 4: too near or far to be seen */
    signed char mirrored;               /* 01: 1 across, 2 upside down */
    signed char count, left, now;
    char unknown_05;
    unsigned short mode, colour;        /* 06 */
    char unknown_0a[2];
    Moment *moments;                    /* 0C */
} Moving;
typedef long Matrix[12];
extern long *top_matrix;
int see_point(long *p, short *to);
int project(long *p, short *to);
void draw_stretched(Look *l, int picture, short *at);
void transform_0601F2BC(long *from, long *to, long *m);
/* where the matrix is */
#define GET_PLACE(v) { \
    Matrix *m = (Matrix *)top_matrix; \
    v[0] = (*m)[9]; \
    v[1] = (*m)[10]; \
    v[2] = (*m)[11]; \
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
#pragma inline(add_entry)
/* 06031830: the corners of a square that is turned: its middle, how large it is, the angle */
typedef struct { long sine[0x400], cosine[0x1000]; } SineTable;
#define SINES ((SineTable *)0x200000)
#define TURN_CORNER(n, w, h) \
    by[0] = w; \
    by[1] = h; \
    to[n * 2] = fixed_mul(by[0], cosine) - fixed_mul(by[1], sine); \
    to[n * 2 + 1] = fixed_mul(by[0], sine) + fixed_mul(by[1], cosine); \
    to[n * 2] += at[0]; \
    to[n * 2 + 1] += at[1];
short arctangent(long y, long x);
long fixed_mul(long a, long b);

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
    long *m = top_matrix;
    Drawn *d;
    Command *c;
    Picture *p;

    transform_0601F2BC(s->place, at, m);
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
    {
        Drawn *e = d;
        Entry *n = e->next;

        n->depth = (at[2]) >> 4;
        n->first = e->last;
        n->last = e->last;
        e->next++;
        e->count++;
    }
}

/* 060307E6: from one place to another, as high at each end as it is far */
void draw_sprite_between(Sprite *s)
{
    long at[3];
    long size[3];
    short to[2][2];
    short high[2][2];
    long *m = top_matrix;
    Drawn *d;
    Command *c;
    Picture *p;

    transform_0601F2BC(s->place, at, m);
    if (project(at, to[0]) == 0) return;
    size[0] = s->at[2];
    size[1] = s->at[3];
    size[2] = at[2];
    project(size, high[0]);
    transform_0601F2BC(s->second, at, m);
    if (project(at, to[1]) == 0) return;
    size[0] = s->at[2];
    size[1] = s->at[3];
    size[2] = at[2];
    project(size, &high[0][2]);
    d = &drawn;
    c = d->command++;
    c->control = 0x1002;
    c->mode = s->mode;
    c->colour = s->colour;
    p = &pictures[s->picture];
    c->address = p->address;
    c->size = p->size;
    {
        short *q = to[0];
        c->xa = to[0][0];
        c->ya = -(high[0][0] / 2) - q[1];
        c->xb = q[0];
        c->yb = high[0][0] / 2 - q[1];
        c->xd = q[2];
        c->yd = -(high[1][0] / 2) - q[3];
        c->xc = q[2];
        c->yc = high[1][0] / 2 - q[3];
    }
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    {
        Drawn *e = d;
        Entry *n = e->next;

        n->depth = at[2] >> 4;
        n->first = e->last;
        n->last = e->last;
        e->next++;
        e->count++;
    }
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

/* 06030B64: the picture that it is at, upright, where the matrix is */
int draw_moving(Moving *m)
{
    long at[3];
    short from[2], by[2];
    short to[4];
    short *q;
    Moment *now;
    Piece *p;
    long z;
    int n;

    m->state = 0;
    z = top_matrix[11];
    if (z < 128 || z > 0x7d000) {
        m->state = 4;
        return 4;
    }
    now = &m->moments[m->now];
    p = now->pieces;
    for (n = now->count; n > 0; n--, p++) {
        GET_PLACE(at)
        if ((m->mirrored & 1) == 0) {
            from[0] = p->x;
            by[0] = p->width;
        } else {
            from[0] = -p->x;
            by[0] = -p->width;
        }
        if ((m->mirrored & 2) == 0) {
            from[1] = p->y;
            by[1] = p->height;
        } else {
            from[1] = -p->y;
            by[1] = -p->height;
        }
        q = to;
        at[0] += from[0];
        at[1] -= from[1];
        project(at, &q[0]);
        at[0] += by[0];
        at[1] -= by[1];
        project(at, &q[2]);
        if (q[2] < -176 || q[0] > 176 || q[1] < -112 || q[3] > 112) continue;
        draw_stretched((Look *)m, p->picture, to);
        ADD_ENTRY(&drawn, z)
    }
    return m->state;
}

/* 06030D2C: the same, never larger than at 2560; sorted as if so much farther */
int draw_moving_nearer(Moving *m, long behind)
{
    long at[3];
    short from[2], by[2];
    short to[4];
    short *q;
    Moment *now;
    Piece *p;
    long z;
    int n;

    m->state = 0;
    z = top_matrix[11];
    if (z < 128 || z > 0x7d000) {
        m->state = 4;
        return 4;
    }
    now = &m->moments[m->now];
    p = now->pieces;
    for (n = now->count; n > 0; n--, p++) {
        GET_PLACE(at)
        if ((m->mirrored & 1) == 0) {
            from[0] = p->x;
            by[0] = p->width;
        } else {
            from[0] = -p->x;
            by[0] = -p->width;
        }
        if ((m->mirrored & 2) == 0) {
            from[1] = p->y;
            by[1] = p->height;
        } else {
            from[1] = -p->y;
            by[1] = -p->height;
        }
        at[2] = at[2] < 2560 ? 2560 : at[2];
        q = to;
        at[0] += from[0];
        at[1] -= from[1];
        project(at, &q[0]);
        at[0] += by[0];
        at[1] -= by[1];
        project(at, &q[2]);
        if (q[2] < -176 || q[0] > 176 || q[1] < -112 || q[3] > 112) continue;
        draw_stretched((Look *)m, p->picture, to);
        ADD_ENTRY(&drawn, z + behind)
    }
    return m->state;
}

/* 06030F18: the same at a place */
int draw_moving_at(Moving *m, long *place)
{
    long at[3];
    short from[2], by[2];
    short to[4];
    short *q;
    Moment *now;
    Piece *p;
    int n;

    m->state = 0;
    if (place[2] < 128 || place[2] > 0x7d000) {
        m->state = 4;
        return 4;
    }
    now = &m->moments[m->now];
    p = now->pieces;
    for (n = now->count; n > 0; n--, p++) {
        at[0] = place[0];
        at[1] = place[1];
        at[2] = place[2];
        if ((m->mirrored & 1) == 0) {
            from[0] = p->x;
            by[0] = p->width;
        } else {
            from[0] = -p->x;
            by[0] = -p->width;
        }
        if ((m->mirrored & 2) == 0) {
            from[1] = p->y;
            by[1] = p->height;
        } else {
            from[1] = -p->y;
            by[1] = -p->height;
        }
        q = to;
        at[0] += from[0];
        at[1] -= from[1];
        project(at, &q[0]);
        at[0] += by[0];
        at[1] -= by[1];
        project(at, &q[2]);
        if (q[2] < -176 || q[0] > 176 || q[1] < -112 || q[3] > 112) continue;
        draw_stretched((Look *)m, p->picture, to);
        ADD_ENTRY(&drawn, place[2])
    }
    return m->state;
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

/* 0: one of them can't be seen */
int see_corners(long v[4][3], Matrix *m, short to[4][2])
{
    long at[4][3];

    transform_0601F2BC(v[0], *at, (long *)m);
    transform_0601F2BC(v[1], at[1], (long *)m);
    transform_0601F2BC(v[2], at[2], (long *)m);
    transform_0601F2BC(v[3], at[3], (long *)m);
    if (see_point(*at, to[0]) && see_point(at[1], to[1]) && see_point(at[2], to[2]) && see_point(at[3], to[3])) return 1;
    return 0;
}

/* the same with the matrix that is in use; and how far the middle is */
int see_corners_deep(long v[4][3], short to[4][2], long *depth)
{
    long at[4][3];
    Matrix *m = (Matrix *)top_matrix;

    transform_0601F2BC(v[0], at[0], (long *)m);
    transform_0601F2BC(v[1], at[1], (long *)m);
    transform_0601F2BC(v[2], at[2], (long *)m);
    transform_0601F2BC(v[3], at[3], (long *)m);
    if (see_point(at[0], to[0]) && see_point(at[1], to[1]) && see_point(at[2], to[2]) && see_point(at[3], to[3])) {
        *depth = at[0][2] + at[1][2] + at[2][2] + at[3][2] >> 2;
        return 1;
    }
    return 0;
}

/* 060315C0: a line as wide as it is, seen from the camera: its four corners, and how far its middle is. 0: an end can't be seen */
int see_band(long line[2][3], long *width, short to[4][2], long *depth)
{
    long at[2][3];
    long v[3];
    short size[2][2];
    short across[2], down[2];
    Matrix *m = (Matrix *)top_matrix;
    short a;
    short *q;
    struct { short x0, y0, x1, y1, x2, y2, x3, y3; } *c;

    transform_0601F2BC(line[0], at[0], (long *)m);
    transform_0601F2BC(line[1], at[1], (long *)m);
    if (!see_point(at[0], to[0])) return 0;
    if (!see_point(at[1], to[3])) return 0;
    q = to[0];
    c = (void *)q;
    c->x1 = q[0];
    c->y1 = q[1];
    c->x2 = q[6];
    c->y2 = q[7];
    v[0] = width[0];
    v[1] = width[1];
    v[2] = at[0][2];
    project(v, size[0]);
    v[2] = at[1][2];
    project(v, size[1]);
    if (q[7] - q[1] == 0 && q[6] - q[0] == 0) {
        across[0] = 0;
        down[0] = size[0][0] / 2;
        across[1] = 0;
        down[1] = size[1][0] / 2;
    } else {
        a = arctangent(c->y3 - c->y0, c->x3 - c->x0);
        across[0] = fixed_mul(size[0][0] / 2, SINES->sine[a & 4095]);
        down[0] = fixed_mul(size[0][0] / 2, SINES->cosine[a & 4095]);
        across[1] = fixed_mul(size[1][0] / 2, SINES->sine[a & 4095]);
        down[1] = fixed_mul(size[1][0] / 2, SINES->cosine[a & 4095]);
    }
    c->x0 += across[0] - down[0];
    c->y0 += -down[0] - across[0];
    c->x1 += -across[0] - down[0];
    c->y1 += down[0] - across[0];
    c->x2 += down[1] - across[1];
    c->y2 += down[1] + across[1];
    c->x3 += across[1] + down[1];
    c->y3 += across[1] - down[1];
    *depth = at[0][2] + at[1][2] >> 1;
    return 1;
}

void turn_square(short *at, short *size, short angle, short *to)
{
    long sine, cosine;
    short by[2];

    sine = ((long *)0x200000)[angle & 4095];
    cosine = ((long *)0x201000)[angle & 4095];
    TURN_CORNER(0, -(size[0] >> 1), size[1] >> 1)
    TURN_CORNER(1, size[0] >> 1, size[1] >> 1)
    TURN_CORNER(2, size[0] >> 1, -(size[1] >> 1))
    TURN_CORNER(3, -(size[0] >> 1), -(size[1] >> 1))
}
