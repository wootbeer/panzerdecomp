/* 0600FB40: the dragon's matrix; how far it may go from the way; its wings */
#include "task.h"

typedef struct {
    char unknown_00[12];
    short turn[3], unknown_12;          /* 0C */
    long at[3];                         /* 14 */
    long left, right, bottom, top;      /* 20 */
} Way;

typedef struct {
    char unknown_00[24];
    Way *way;                           /* 18 */
    short how;                          /* 1C */
    short unknown_1e[7];
    long x, y;                          /* 2C */
    char unknown_34[20];
    long at[3];                         /* 48 */
    char unknown_54[0xec];
    char unknown_140[6];
    short step, unknown_148, now;       /* 146 */
    long shift[3];                      /* 14C */
    long moved[3];                      /* 158 */
    short turn_x, turn_y, turn_z;       /* 164 */
    short whole_turn[3];                /* 16A: all of it together */
} Flier;

typedef struct {
    short unknown_00[3];
    short step, unknown_08, now;        /* 06 */
    char unknown_0c[24];
    long what[3];                       /* 24 */
} Wings;

typedef struct { short how, unknown_02[21]; long at[3]; } Limited;
typedef struct { short x, y, z; } Turn;
typedef struct { char unknown_00[76]; long at[3]; } Placed;
typedef struct { short unknown_00[65], flags, way; } Seer;          /* 82 */
typedef struct {
    short count, steps, steps_back, unknown_06; /* 00 */
    long (*from)[3];                    /* 08 */
    long (*at)[3];                      /* 0C */
    short *lean;                        /* 10 */
    long *unknown_14;
} Eyes;
typedef long Matrix[12];
typedef struct { char unknown_00[32]; long drawn_at[3], at[3]; char unknown_38[48]; short turn[3]; } Beside;
extern long ram_0607FC80[], ram_0607FC20[], ram_0607FBF0[];
extern Turn ram_0607FB58;
extern long ram_0607FB4C[3], ram_0607FB7C[3], ram_0607CFB4[], ram_0607FD10[], ram_0607FCE0[], ram_06046154[];
void init_matrices(long *stack);
void rotate_top_x(short a);
void rotate_top_y(short a);
void rotate_top_z(short a);
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
int angles_of(long *v, short *angles);
int angles_from(long *v, short *angles);
extern long ram_0607FBC0[];
extern short ram_0603F7E0, ram_0603F7E2;
void copy_matrix(long *from, long *to);
void translate(long *v, long *m);
void rotate_x(short a, long *m);
void rotate_y(short a, long *m);
void rotate_z(short a, long *m);
void translate_x(long x, long *m);
void translate_y(long y, long *m);
void translate_z(long z, long *m);
void find_turn(short *to, long *m);
void transform_0601F224(long *v, long *to, long *m);
long fixed_mul_div(long a, long b, long c);

#define AT_LEAST(p, v) { long *x = p; long a = *x; if (a > (limit = v)) *x = a; else *x = limit; }
#define AT_MOST(p, v) { long *x = p; long a = *x; if (a < (limit = v)) *x = a; else *x = limit; }

/* where the dragon is drawn, and how it's turned */
void place_flier(Flier *t)
{
    long m[12];

    copy_matrix(ram_0607FBC0, m);
    translate(t->at, m);
    rotate_y(t->turn_y, m);
    rotate_x(t->turn_x, m);
    rotate_z(t->turn_z, m);
    translate_x(t->shift[0], m);
    translate_y(t->shift[1], m);
    translate_z(t->shift[2], m);
    { long *p = m; t->moved[0] = m[9]; t->moved[1] = p[10]; t->moved[2] = p[11]; }
    find_turn(t->whole_turn, m);
}

typedef struct {
    char unknown_00[136];
    short lean;                         /* 88 */
    char unknown_8a[182];
    long unknown_140[3];
    long from[3];                       /* 14C */
    long at[3];                         /* 158 */
    Turn turn;                          /* 164 */
    Turn whole_turn;                    /* 16A */
    char unknown_170[6];
    short aim_x, aim_y;                 /* 176 */
} Eyed;

typedef struct {
    long unknown_00[3];
    long from[3];                       /* 0C */
    long at[3];                         /* 18 */
    short turn[3], whole_turn[3];       /* 24 */
} Seen;

/* from b to a the shorter way round; a turn is 1000h */
#define DIFFERENCE(a, b) ((d = (a) - (b) & 4095) >= 2048 ? -4096 + d : d)
#define PART_OF_TURN(i, steps) { \
    long d; \
    o->whole_turn[i] = DIFFERENCE(there[i], here[i]) * n / steps + here[i]; \
}

/* 0600FBC2: the eye on its way to its place beside the dragon: so many steps of all of them */
void move_eye(char *to, Eyes *e, int n, Eyed *t)
{
    long d[3];
    short a[3];
    long m[12];
    long from[3], at[3];
    short here[3], there[3];
    long *what;
    Seen *o = (Seen *)((char *)t + 320);

    if (e->unknown_14 == 0) what = (long *)to;
    else what = (long *)*e->unknown_14;
    if (e->at) {
        d[0] = e->at[0][0];
        d[1] = e->at[0][1];
        d[2] = e->at[0][2];
    } else {
        d[0] = d[1] = d[2] = 0;
    }
    d[0] -= e->from[0][0];
    d[1] -= e->from[0][1];
    d[2] -= e->from[0][2];
    angles_from(d, a);
    if (e->lean) a[2] = e->lean[0];
    else a[2] = 0;
    copy_matrix(ram_0607FC20, m);
    rotate_y(o->turn[1], m);
    rotate_x(o->turn[0], m);
    rotate_z(o->turn[2], m);
    transform_0601F224(o->from, from, m);
    find_turn(here, m);
    copy_matrix(ram_0607FBF0, m);
    rotate_z(-t->lean, m);
    transform_0601F224(e->from[0], at, m);
    rotate_y(a[1], m);
    rotate_x(a[0], m);
    rotate_z(a[2], m);
    find_turn(there, m);
    o->at[0] = fixed_mul_div(at[0] - from[0], n, e->steps) + from[0];
    o->at[1] = fixed_mul_div(at[1] - from[1], n, e->steps) + from[1];
    o->at[2] = fixed_mul_div(at[2] - from[2], n, e->steps) + from[2];
    PART_OF_TURN(0, e->steps)
    PART_OF_TURN(1, e->steps)
    PART_OF_TURN(2, e->steps)
}

/* 0600FE3C: where the eye is beside the dragon, and which way it looks */
void place_eye_0600FE3C(char *to, Eyes *e, int n, Eyed *t)
{
    long d[3];
    short a[3];
    long m[12];
    long *what;
    Seen *o = (Seen *)((char *)t + 320);

    if (e->unknown_14 == 0) what = (long *)to;
    else what = (long *)*e->unknown_14;
    if (e->at) {
        d[0] = e->at[n][0];
        d[1] = e->at[n][1];
        d[2] = e->at[n][2];
    } else {
        d[0] = d[1] = d[2] = 0;
    }
    d[0] -= e->from[n][0];
    d[1] -= e->from[n][1];
    d[2] -= e->from[n][2];
    angles_from(d, a);
    if (e->lean) a[2] = e->lean[n];
    else a[2] = 0;
    copy_matrix(ram_0607FBF0, m);
    rotate_z(-t->lean, m);
    translate(e->from[n], m);
    rotate_y(a[1], m);
    rotate_x(a[0], m);
    rotate_z(a[2], m);
    { long *q = m; o->at[0] = q[9]; o->at[1] = q[10]; o->at[2] = q[11]; }
    find_turn(o->whole_turn, m);
}

/* 0600FF84: the way back from the last of those places */
void move_eye_back(char *to, Eyes *e, int n, Eyed *t)
{
    long d[3];
    short a[3];
    long m[12];
    long unused[3];
    short unused_turn[3];
    long from[3], at[3];
    short here[3], there[3];
    long *what;
    Seen *o = (Seen *)((char *)t + 320);

    if (e->unknown_14 == 0) what = (long *)to;
    else what = (long *)*e->unknown_14;
    if (e->at) {
        d[0] = e->at[e->count - 1][0];
        d[1] = e->at[e->count - 1][1];
        d[2] = e->at[e->count - 1][2];
    } else {
        d[0] = d[1] = d[2] = 0;
    }
    d[0] -= e->from[e->count - 1][0];
    d[1] -= e->from[e->count - 1][1];
    d[2] -= e->from[e->count - 1][2];
    angles_from(d, a);
    if (e->lean) a[2] = e->lean[e->count - 1];
    else a[2] = 0;
    copy_matrix(ram_0607FC20, m);
    rotate_y(o->turn[1], m);
    rotate_x(o->turn[0], m);
    rotate_z(o->turn[2], m);
    transform_0601F224(o->from, at, m);
    find_turn(there, m);
    copy_matrix(ram_0607FBF0, m);
    rotate_z(-t->lean, m);
    transform_0601F224(e->from[e->count - 1], from, m);
    rotate_y(a[1], m);
    rotate_x(a[0], m);
    rotate_z(a[2], m);
    find_turn(here, m);
    o->at[0] = fixed_mul_div(at[0] - from[0], n, e->steps_back) + from[0];
    o->at[1] = fixed_mul_div(at[1] - from[1], n, e->steps_back) + from[1];
    o->at[2] = fixed_mul_div(at[2] - from[2], n, e->steps_back) + from[2];
    PART_OF_TURN(0, e->steps_back)
    PART_OF_TURN(1, e->steps_back)
    PART_OF_TURN(2, e->steps_back)
}

/* 06010246: the eye goes to the last of its places */
void place_last_eye(char *to, Eyes *e, short now, Eyed *t)
{
    long d[3];
    short a[3];
    long m[12];
    long *what;
    Seen *o = (Seen *)((char *)t + 320);

    if (e->unknown_14 == 0) what = (long *)to;
    else what = (long *)*e->unknown_14;
    if (e->at) {
        d[0] = e->at[e->count - 1][0];
        d[1] = e->at[e->count - 1][1];
        d[2] = e->at[e->count - 1][2];
    } else {
        d[0] = d[1] = d[2] = 0;
    }
    d[0] -= e->from[e->count - 1][0];
    d[1] -= e->from[e->count - 1][1];
    d[2] -= e->from[e->count - 1][2];
    angles_from(d, a);
    if (e->lean) a[2] = e->lean[e->count - 1];
    else a[2] = 0;
    copy_matrix(ram_0607FBF0, m);
    translate(e->from[e->count - 1], m);
    rotate_y(a[1], m);
    rotate_x(a[0], m);
    rotate_z(a[2], m);
    { long *p = m; o->at[0] = m[9]; o->at[1] = p[10]; o->at[2] = p[11]; }
    find_turn(o->whole_turn, m);
    o->from[0] = e->from[e->count - 1][0];
    o->from[1] = e->from[e->count - 1][1];
    o->from[2] = e->from[e->count - 1][2];
    o->turn[0] = a[0];
    o->turn[1] = a[1];
    o->turn[2] = a[2];
}

/* not further than the edges of the way */
void stay_on_way(Flier *t)
{
    Limited *d = (Limited *)&t->how;
    volatile long limit;

    switch (d->how) {
    case 12:
        break;
    default:
        AT_LEAST(&d->at[0], t->way->left)
        AT_MOST(&d->at[1], t->way->right)
        AT_MOST(&d->at[0], t->way->bottom)
        AT_LEAST(&d->at[1], t->way->top)
        break;
    case 10:
        break;
    }
}

/* 060104AC: the matrix of the way, its opposite, and the matrix of what flies beside it */
void make_way_matrices(Flier *t)
{
    Beside *d = (Beside *)((char *)t + 28);
    long *m;

    copy_matrix(ram_06046154, ram_0607FBC0);
    translate_x(t->way->at[0], ram_0607FBC0);
    translate_y(t->way->at[1], ram_0607FBC0);
    translate_z(t->way->at[2], ram_0607FBC0);
    rotate_y(t->way->turn[1], ram_0607FBC0);
    rotate_x(t->way->turn[0], ram_0607FBC0);
    rotate_z(t->way->turn[2], ram_0607FBC0);
    copy_matrix(ram_06046154, ram_0607FC80);
    rotate_z(-t->way->turn[2], ram_0607FC80);
    rotate_x(-t->way->turn[0], ram_0607FC80);
    rotate_y(-t->way->turn[1], ram_0607FC80);
    translate_z(-t->way->at[2], ram_0607FC80);
    translate_y(-t->way->at[1], ram_0607FC80);
    translate_x(-t->way->at[0], ram_0607FC80);
    copy_matrix(ram_0607FBC0, ram_0607FC20);
    translate(d->at, ram_0607FC20);
    copy_matrix(ram_0607FC20, ram_0607FBF0);
    rotate_y(d->turn[1], ram_0607FBF0);
    rotate_x(d->turn[0], ram_0607FBF0);
    rotate_z(d->turn[2], ram_0607FBF0);
    d->drawn_at[0] = (*(Matrix *)ram_0607FBF0)[9];
    d->drawn_at[1] = (*(Matrix *)ram_0607FBF0)[10];
    d->drawn_at[2] = (*(Matrix *)ram_0607FBF0)[11];
}

/* 060105F4: the matrix from the dragon's side, and back */
#pragma inline(flip)
static void flip(long *m)
{
    m[6] = -m[6];
    m[7] = -m[7];
    m[8] = -m[8];
}

void make_flier_matrices(Flier *t)
{
    long *m;

    init_matrices(ram_0607CFB4);
    rotate_top_z(-t->whole_turn[2]);
    rotate_top_x(-t->whole_turn[0]);
    rotate_top_y(-t->whole_turn[1]);
    translate_top_x(-t->moved[0]);
    translate_top_y(-t->moved[1]);
    translate_top_z(-t->moved[2]);
    copy_matrix(ram_0607FD10, ram_0607FCE0);
    copy_matrix(ram_06046154, ram_0607FD10);
    translate_z(t->moved[2], ram_0607FD10);
    translate_y(t->moved[1], ram_0607FD10);
    translate_x(t->moved[0], ram_0607FD10);
    rotate_y(t->whole_turn[1], ram_0607FD10);
    rotate_x(t->whole_turn[0], ram_0607FD10);
    rotate_z(t->whole_turn[2], ram_0607FD10);
    flip(ram_0607FD10);
}

/* 06010710: how fast the dragon goes; where the eye is, the rider and what the rider aims at, for all to read */
typedef struct { long x, y, z; } Vector;
typedef struct { short unknown_00[16]; long at[3]; Vector drawn_at; } Carried;    /* 20, 2C */
extern long ram_0607FB70[3];
extern Vector ram_0607FB88, ram_0607FB64, ram_0607FBA0;
extern short ram_0607FB9A;
extern Turn ram_0607FB5E, ram_0607FBAC, ram_0607FBB2;
long fixed_mul(long a, long b);
long square_root(long x);
void translate_by(long x, long y, long z, long *m);

void tell_places(Eyed *t)
{
    Carried *d = (Carried *)((char *)t + 28);
    Seen *e = (Seen *)((char *)t + 320);
    long m[12];
    short a[4];
    long v[3];
    long *p;
    Matrix *M;

    ram_0607FB7C[0] = d->at[0] - ram_0607FB70[0];
    ram_0607FB7C[1] = d->at[1] - ram_0607FB70[1];
    ram_0607FB7C[2] = d->at[2] - ram_0607FB70[2];
    ram_0607FB70[0] = d->at[0];
    ram_0607FB70[1] = d->at[1];
    ram_0607FB70[2] = d->at[2];
    ram_0607FB88.x = d->drawn_at.x;
    ram_0607FB88.y = d->drawn_at.y;
    ram_0607FB88.z = d->drawn_at.z;
    ram_0607FB9A = square_root(fixed_mul(ram_0607FB7C[0], ram_0607FB7C[0]) + fixed_mul(ram_0607FB7C[1], ram_0607FB7C[1]) + fixed_mul(ram_0607FB7C[2], ram_0607FB7C[2]));
    { Vector *p = (Vector *)ram_0607FB4C; p->x = e->at[0]; p->y = e->at[1]; p->z = e->at[2]; }
    ram_0607FB58.x = e->whole_turn[0];
    ram_0607FB58.y = e->whole_turn[1];
    ram_0607FB58.z = e->whole_turn[2];
    ram_0607FB5E.x = e->turn[0];
    ram_0607FB5E.y = e->turn[1];
    ram_0607FB5E.z = e->turn[2];
    ram_0607FB64.x = d->drawn_at.x;
    ram_0607FB64.y = d->drawn_at.y;
    ram_0607FB64.z = d->drawn_at.z;
    copy_matrix(ram_0607FBC0, m);
    translate(&d->drawn_at.x, m);
    rotate_y(t->aim_y, m);
    rotate_x(t->aim_x, m);
    translate_by(-4, 131, -265, m);
    p = m;
    ram_0607FBA0.x = m[9];
    ram_0607FBA0.y = p[10];
    ram_0607FBA0.z = p[11];
    translate_z(-0x10000, p);
    v[0] = p[9];
    v[1] = p[10];
    v[2] = p[11];
    v[0] -= d->at[0] - 4;
    v[1] -= d->at[1] + 131;
    v[2] -= d->at[2] - 265;
    angles_of(v, a);
    ram_0607FBAC.x = a[0];
    ram_0607FBAC.y = a[1];
    ram_0607FBB2.x = t->aim_x;
    ram_0607FBB2.y = t->aim_y;
    ram_0607FBB2.z += 102;
}

/* 06010D3C: which quarter of the way round something is */
void look_at_06010D3C(Seer *t, Placed *o)
{
    short a[3];
    long d[3];

    d[0] = o->at[0] - ram_0607FB7C[0];
    d[1] = o->at[1] - ram_0607FB7C[1];
    d[2] = o->at[2] - ram_0607FB7C[2];
    angles_of(d, a);
    a[1] += 0x200;
    a[1] = 4095 & a[1];
    if (a[1] < 0x400) {
        t->way = 9;
        t->flags |= 1;
    } else if (a[1] < 0x800) {
        t->way = 12;
        t->flags |= 1;
    } else if (a[1] < 0xc00) {
        t->way = 10;
        t->flags |= 1;
    } else {
        t->way = 11;
        t->flags |= 1;
    }
}

void move_wings(char *t)
{
    char *d = t + 28;
    Wings *w = (Wings *)(t + 320);

    switch (w->step) {
    case 0:
        move_eye(d + 32, (Eyes *)&ram_0603F7E0, w->now, t);
        if (++w->now >= ram_0603F7E2) {
            w->now = 0;
            w->step++;
        }
        break;
    case 1:
        place_eye_0600FE3C(d + 32, (Eyes *)&ram_0603F7E0, w->now, t);
        if (++w->now >= ram_0603F7E0) w->now--;
        break;
    }
    {
        long *volatile what = w->what;
    }
}

/* 060114A0: where the eye is, and what it looks at */
void place_eye(Eyes *t, int n)
{
    long d[3];
    short a[3];
    Turn *to;

    if (t->at) {
        d[0] = t->at[n][0];
        d[1] = t->at[n][1];
        d[2] = t->at[n][2];
    } else {
        d[0] = d[1] = d[2] = 0;
    }
    d[0] -= t->from[n][0];
    d[1] -= t->from[n][1];
    d[2] -= t->from[n][2];
    angles_from(d, a);
    ram_0607FB4C[0] = t->from[n][0];
    ram_0607FB4C[1] = t->from[n][1];
    ram_0607FB4C[2] = t->from[n][2];
    to = &ram_0607FB58;
    to->x = a[0];
    to->y = a[1];
    if (t->lean) to->z = t->lean[n];
    else to->z = 0;
}

#define BYTES(t) ((char *)(t))
#define SHORT(t, n) (*(short *)(BYTES(t) + (n)))
#define LONG(t, n) (*(long *)(BYTES(t) + (n)))

/* 06011582: the sight: four squares, one behind the other, that turn; faster while the button is held */
typedef struct { unsigned short a[4]; } Shades;
typedef struct {
    char unknown_00[20];
    long time;                          /* 14 */
    char unknown_18[48];
    long drawn_at[3];                   /* 48 */
    char unknown_54[290];
    short turn_x, turn_y;               /* 176 */
    char unknown_17a[6];
    short turning[2];              /* 180 */
} Aimer;
extern long ram_0607FBC0[], ram_0603F800[], ram_0603F80C[], ram_0603F818[], ram_0603F824[], ram_0603F7F8[];
extern Shades ram_0603F830[];
extern long ram_06082378;
void copy_matrix(long *from, long *to);
void translate(long *v, long *m);
void rotate_x(short a, long *m);
void rotate_y(short a, long *m);
void translate_by(long x, long y, long z, long *m);
void transform_0601F224(long *v, long *to, long *m);
int is_box_at_seen(long *at, long *size, short *to, long *depth);
void turn_square(short *at, short *size, short angle, short *to);
int clip_06026AA8(short *p);
void draw_shaded_edge(short *p, long depth, unsigned short colour, Shades *shades);

void draw_sight(Aimer *t)
{
    long m[12];
    long at[3];
    short corners[8];
    short seen[2][2];
    char *d = BYTES(t) + 28;
    long depth;
    short *q;

    copy_matrix(ram_0607FBC0, m);
    translate((long *)(d + 44), m);
    rotate_y(t->turn_y, m);
    rotate_x(t->turn_x, m);
    translate_by(-4, 131, -265, m);
    if (ram_06082378) {
        t->turning[0] -= 341;
        t->turning[1] += 159;
    } else {
        t->turning[0] += 85;
        t->turning[1] -= 39;
    }
    transform_0601F224(ram_0603F800, at, m);
    if (is_box_at_seen(at, ram_0603F7F8, seen[0], &depth)) {
        turn_square(seen[0], seen[1], t->turning[0], corners);
        if (clip_06026AA8(corners)) draw_shaded_edge(corners, depth, 0xc210, &ram_0603F830[t->time & 7]);
    }
    transform_0601F224(ram_0603F80C, at, m);
    if (is_box_at_seen(at, ram_0603F7F8, seen[0], &depth)) {
        turn_square(seen[0], seen[1], t->turning[1], corners);
        if (clip_06026AA8(corners)) draw_shaded_edge(corners, depth, 0xd294, &ram_0603F830[t->time & 7]);
    }
    transform_0601F224(ram_0603F818, at, m);
    if (is_box_at_seen(at, ram_0603F7F8, seen[0], &depth)) {
        turn_square(seen[0], seen[1], t->turning[0], corners);
        if (clip_06026AA8(corners)) draw_shaded_edge(corners, depth, 0xe318, &ram_0603F830[t->time & 7]);
    }
    transform_0601F224(ram_0603F824, at, m);
    if (is_box_at_seen(at, ram_0603F7F8, seen[0], &depth)) {
        turn_square(seen[0], seen[1], t->turning[1], corners);
        if (clip_06026AA8(corners)) draw_shaded_edge(corners, depth, 0xf39c, &ram_0603F830[t->time & 7]);
    }
}

/* 060117D4: the rider's weapon: what is in its sight, a shot when the button is pressed, more of them while it's held */
typedef struct { short x0, y0, x1, y1; } Box;
typedef struct { long at[3]; Task **shot; } Target;     /* the shot tells itself there */
typedef struct { signed char kind, unknown_01[2], shots; short is_off; } Weapon;
typedef struct { long held, pressed, unknown_08[6], held_20, released; } Buttons;
typedef struct {
    char unknown_00[20];
    short n;                            /* 14 */
    char unknown_16[390];
    long to[3];                         /* 19C */
} Shot;
extern long ram_0603F888[];
extern Box ram_0603F870, ram_0603F878, ram_0603F880;
extern long difficulty, ram_06081FE0[], ram_0607FBB8;
extern TaskRoutine ram_0608681C, ram_06086824;
extern Buttons ram_06082358;
int is_point_seen(long *at, short *to, long *depth);
Target *find_target(short *box);
void draw_06011D48(Task *t, int now, int kind);

Task *add_task(Task *parent, TaskRoutine routine);

void step_060117D4(Task *t)
{
    Weapon *w = (Weapon *)(BYTES(t) + 368);
    char *d = BYTES(t) + 28;
    long at[3];
    short to[2];
    short box[4];
    long m[12];
    long depth;
    Target *target;
    Shot *shot;

    copy_matrix(ram_0607FBC0, m);
    translate((long *)(d + 44), m);
    rotate_y(SHORT(t, 376), m);
    rotate_x(SHORT(t, 374), m);
    translate_by(-4, 131, -265, m);
    transform_0601F224(ram_0603F888, at, m);
    is_point_seen(at, to, &depth);
    if (SHORT(t, 320) == 1 || SHORT(t, 320) == 2) {
        short *b = box;

        b[0] = ram_0603F870.x0;
        b[1] = ram_0603F870.y0;
        b[2] = ram_0603F870.x1;
        b[3] = ram_0603F870.y1;
    } else if (difficulty == 0) {
        short *b = box;

        b[0] = ram_0603F878.x0 + to[0];
        b[1] = ram_0603F878.y0 + to[1];
        b[2] = ram_0603F878.x1 + to[0];
        b[3] = ram_0603F878.y1 + to[1];
    } else {
        short *b = box;

        b[0] = ram_0603F880.x0 + to[0];
        b[1] = ram_0603F880.y0 + to[1];
        b[2] = ram_0603F880.x1 + to[0];
        b[3] = ram_0603F880.y1 + to[1];
    }
    target = find_target(box);
    if (ram_06082358.pressed & ram_06081FE0[0] && ram_0607FBB8 < w->kind) add_task(t, ram_0608681C);
    if (ram_06082358.held_20) {
        w->is_off = 0;
        if (((signed char *)t)[371] < ((signed char *)t)[370] && target) {
            shot = (Shot *)add_task(t, ram_06086824);
            shot->n = w->shots;
            shot->to[0] = target->at[0];
            shot->to[1] = target->at[1];
            shot->to[2] = target->at[2];
            if (target->shot) *target->shot = (Task *)shot;
            w->shots++;
        }
        draw_06011D48(t, LONG(t, 20), w->shots);
    }
    if (ram_06082358.released) {
        w->is_off = 1;
        w->shots = 0;
    }
}
