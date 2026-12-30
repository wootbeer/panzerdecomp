/* 0600FB40: the dragon's matrix; how far it may go from the way; its wings */
#include "task.h"
#include "collide.h"
typedef struct { long left, top, right, bottom; } Rect;
typedef struct {
    char unknown_00[12];
    short turn[3], unknown_12;          /* 0C */
    long at[3];                         /* 14 */
    Rect side;     /* 20: how far it may go */
} Way;
typedef struct {
    char unknown_00[24];
    Way *way;                           /* 18 */
    short how;                          /* 1C */
    short unknown_1e[7];
    long x, y;                          /* 2C */
    char unknown_34[20];
    long at[3];                         /* 48 */
    char unknown_54[0x30];
    short lean_x, lean_y;               /* 84 */
    char unknown_88[0xb8];
    char unknown_140[6];
    short step, view, now;        /* 146 */
    long shift[3];                      /* 14C */
    long moved[3];                      /* 158 */
    short turn_x, turn_y, turn_z;       /* 164 */
    short whole_turn[3];                /* 16A: all of it together */
} Flier;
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
/* 060105F4: the matrix from the dragon's side, and back */
#pragma inline(flip)
/* 06010710: how fast the dragon goes; where the eye is, the rider and what the rider aims at, for all to read */
typedef struct { long x, y, z; } Point;
typedef struct { short unknown_00[16]; long at[3]; Point drawn_at; } Carried;    /* 20, 2C */
extern long ram_0607FB70[3];
extern Point ram_0607FB88, ram_0607FB64, ram_0607FBA0;
extern short ram_0607FB9A;
extern Turn ram_0607FB5E, ram_0607FBAC, ram_0607FBB2;
long fixed_mul(long a, long b);
long square_root(long x);
void translate_by(long x, long y, long z, long *m);
extern long ram_0607FBC0[], ram_0603F800[], ram_0603F80C[], ram_0603F818[], ram_0603F824[], ram_0603F7F8[];
typedef struct { short what; char side, volume; } Sound;
extern Sound sounds[32];        /* waiting to be played; what -1: no more */
extern short last_sound;
typedef struct {
    char unknown_00[10];
    short unknown_0a, unknown_0c;       /* 0A */
    char unknown_0e[90];
    short shown[3], colour[3];          /* 68 */
    char unknown_74[18];
    short unknown_86;                   /* 86 */
    short unknown_88, time;             /* 88 */
} Turned;
#pragma inline(play_sound)

static void flip(long *m)
{
    m[6] = -m[6];
    m[7] = -m[7];
    m[8] = -m[8];
}

static void play_sound(int what)
{
    Sound *s = &sounds[last_sound++];

    s->what = what;
    s->side = 0;
    s->volume = 127;
    sounds[last_sound].what = -1;
}

/* 0600F718: where the eye goes, from the middle of the way: the further out the dragon, the further the other way */
#define SINE(a) (((long *)0x200000)[(a) & 4095])
void find_eye(Flier *t, long *to)
{
    long a;
    Rect *r;

    switch (t->view) {
    case 0:                     /* ahead */
        to[0] = t->at[0] - (r = &t->way->side, (r->left + r->right) / 2);
        to[1] = t->at[1] - (r = &t->way->side, (r->top + r->bottom) / 2);
        (a = to[0]) > 0x2800 ? (to[0] = 0x2800) : (to[0] = a);
        (a = to[0]) < -0x2800 ? (to[0] = -0x2800) : (to[0] = a);
        to[1] = to[1] > 0x1e00 ? 0x1e00 : to[1];
        to[1] = to[1] < -0x1e00 ? -0x1e00 : to[1];
        to[0] = -fixed_mul_div(0x4e6, to[0], 0x2800);
        to[1] = -fixed_mul_div(0x28a, to[1], 0x1e00);
        to[2] = 0;
        if (to[1] < 0) (a = to[1]) < 256 ? (to[1] = a) : (to[1] = 256);
        else (a = to[1]) > 128 ? (to[1] = a) : (to[1] = 128);
        if (to[0] < 0) (a = to[0]) < -128 ? (to[0] = a) : (to[0] = -128);
        else (a = to[0]) > 128 ? (to[0] = a) : (to[0] = 128);
        to[1] += fixed_mul(128, SINE(t->lean_x));
        to[0] += fixed_mul(64, -SINE(t->lean_y));
        to[1] += 256;
        to[2] += 0x700;
        break;
    case 1:
        to[0] = t->at[0] - (r = &t->way->side, (r->left + r->right) / 2);
        (a = to[0]) > 0x2800 ? (to[0] = 0x2800) : (to[0] = a);
        (a = to[0]) < -0x2800 ? (to[0] = -0x2800) : (to[0] = a);
        to[0] = -fixed_mul_div(0x273, to[0], 0x2800);
        to[1] = 0x180;
        to[2] = 0x380;
        break;
    case 2:
        to[0] = t->at[0] - (r = &t->way->side, (r->left + r->right) / 2);
        to[1] = t->at[1] - (r = &t->way->side, (r->top + r->bottom) / 2);
        (a = to[0]) > 0x2800 ? (to[0] = 0x2800) : (to[0] = a);
        (a = to[0]) < -0x2800 ? (to[0] = -0x2800) : (to[0] = a);
        to[1] = to[1] > 0x1e00 ? 0x1e00 : to[1];
        to[1] = to[1] < -0x1e00 ? -0x1e00 : to[1];
        to[0] = -fixed_mul_div(0x9cc, to[0], 0x2800);
        to[1] = -fixed_mul_div(0x514, to[1], 0x1e00);
        to[2] = 0;
        to[1] += 256;
        to[2] += 0xe00;
        break;
    case 3:
        to[0] = t->at[0] - (r = &t->way->side, (r->left + r->right) / 2);
        to[1] = t->at[1] - (r = &t->way->side, (r->top + r->bottom) / 2);
        (a = to[0]) > 0x2800 ? (to[0] = 0x2800) : (to[0] = a);
        (a = to[0]) < -0x2800 ? (to[0] = -0x2800) : (to[0] = a);
        to[1] = to[1] > 0x1e00 ? 0x1e00 : to[1];
        to[1] = to[1] < -0x1e00 ? -0x1e00 : to[1];
        to[0] = -fixed_mul_div(0x4e6, to[0], 0x2800);
        to[1] = -fixed_mul_div(0x28a, to[1], 0x1e00);
        to[2] = 0;
        if (to[1] < 0) (a = to[1]) < 256 ? (to[1] = a) : (to[1] = 256);
        else (a = to[1]) > 128 ? (to[1] = a) : (to[1] = 128);
        if (to[0] < 0) (a = to[0]) < -128 ? (to[0] = a) : (to[0] = -128);
        else (a = to[0]) > 128 ? (to[0] = a) : (to[0] = 128);
        to[1] += fixed_mul(128, SINE(t->lean_x));
        to[0] += fixed_mul(64, -SINE(t->lean_y));
        to[1] += 256;
        to[2] += 128;
        break;
    }
}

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
    long limit, a;

    switch (d->how) {
    case 12:
        break;
    default:
        (a = d->at[0]) > (limit = t->way->side.left) ? (d->at[0] = a) : (d->at[0] = limit);
        (a = d->at[1]) < (limit = t->way->side.top) ? (d->at[1] = a) : (d->at[1] = limit);
        (a = d->at[0]) < (limit = t->way->side.right) ? (d->at[0] = a) : (d->at[0] = limit);
        (a = d->at[1]) > (limit = t->way->side.bottom) ? (d->at[1] = a) : (d->at[1] = limit);
    case 10:
        ;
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
    { Point *p = (Point *)ram_0607FB4C; p->x = e->at[0]; p->y = e->at[1]; p->z = e->at[2]; }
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

/* 06010902: the dragon and its rider are hit in three places: what did it takes life away, or gives some */
typedef struct {
    short how;                          /* 0 */
    char unknown_02[54];
    long at[3][3];                      /* 38 */
    char unknown_5c[36];
    short time;                         /* 80: how long it can't be hit again */
    short flags, way;                   /* 82 */
} Struck;
typedef struct { char unknown_00[388]; Body *body[3]; } Bodies;     /* 184 */
typedef struct { char unknown_00[20]; unsigned short colour; } Flash;
extern short ram_0607FB08, ram_0607FB9C;        /* the dragon's life, and the most it can have */
extern long invincible, ram_06084BE0, ram_060823AC;
void step_06011A12(Task *t);
void look_at_06010D3C(Seer *t, Placed *o);
Task *add_task(void *parent, void *routine);
#pragma inline(flash)
static void flash(Task *parent, unsigned short colour)
{
    Flash *f = (Flash *)add_task(parent, step_06011A12);

    f->colour = colour;
}
#define NOT_HIT(i) ((Bodies *)t)->body[i]->is_hit = 0
#define STRUCK(what) { \
    NOT_HIT(0); \
    NOT_HIT(1); \
    NOT_HIT(2); \
    if (b->hit.c == 0 && b->hit.group == 4) break; \
    if (b->hit.c == 9 && b->hit.group == 2) { \
        ram_0607FB08 += b->hit.d; \
        ram_0607FB08 = ram_0607FB9C < ram_0607FB08 ? ram_0607FB9C : ram_0607FB08; \
        flash(t, 0xd210); \
    } else if (w->time == 0) { \
        ram_0607FB08 -= b->hit.d; \
        w->time = 30; \
        look_at_06010D3C((Seer *)w, (Placed *)b); \
        play_sound(what); \
        flash(t, 0x8018); \
    } \
}
#define SET_BODY(t, how, power, v) { \
    Body *b = t; \
    b->place.c = how; \
    b->place.d = power; \
    b->place.at[0] = 0; \
    b->place.at[1] = 0; \
    b->place.at[2] = 0; \
    (t)->is_hit = 0; \
    (t)->tests = 1; }
#define PLACE(i, size) { \
    Body *a = ((Bodies *)t)->body[i]; \
    add_to_layer(a, w->at[i]); \
    SET_BODY(a, i, 0, 0) \
    set_sphere(a, w->at[i], size); \
}
void take_hits(Task *t)
{
    Struck *w = (Struck *)((char *)t + 28);
    Body *b;

    switch (w->how) {
    case 10:
        break;
    default:
        if (--w->time < 0) w->time = 0;
        if ((b = ((Bodies *)t)->body[0])->is_hit) {
            STRUCK(3)
        } else if ((b = ((Bodies *)t)->body[1])->is_hit) {
            STRUCK(4)
        } else if ((b = ((Bodies *)t)->body[2])->is_hit) {
            STRUCK(4)
        } else {
            PLACE(0, 512)
            PLACE(1, 256)
            PLACE(2, 256)
        }
        break;
    case 12:
        break;
    }
    if (invincible) ram_0607FB08 = ram_0607FB9C;
    if (ram_0607FB08 < 0) {
        ram_06084BE0 = 1;
        t->step = 2;
        ram_060823AC = 0;
    }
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

void warn_06010E28(Task *t)
{
    Turned *b = (Turned *)((char *)t + 28);

    if (b->unknown_86 == 0) {
        if (b->time == 20 || b->time == 21) play_sound(5);
    }
}

/* 06010E80: the dragon goes down at the end of a flight: it levels off, waits, falls and is gone */
#define TURN_TO(angle, to, step) { \
    if (DIFFERENCE(to, angle) < 0) { \
        if (DIFFERENCE(to + step, angle) >= 0) angle = to; \
        else angle -= step; \
    } else { \
        if (DIFFERENCE(to - step, angle) <= 0) angle = to; \
        else angle += step; \
    } \
}
#define KEEP_WAY(n) { b->way = n; b->flags = b->flags & ~1; }
#define TAKE_WAY(n) { b->way = n; b->flags |= 1; }
typedef struct {
    short how, unknown_02[2], stage, time;      /* 00 */
    short unknown_0a[10], lean;                 /* 1E */
    char unknown_20[72];
    short turn_x[1], turn_y[1], turn_z[1];
    char unknown_6e[20];
    short flags, way, last_way;                 /* 82 */
    char unknown_88[66];
    short unknown_ca, unknown_cc, unknown_ce, unknown_d0;       /* CA */
} Falling;
typedef struct { char unknown_00[72]; short flags; long speed; } Ground;     /* 48 */
extern Ground ram_0607CF48;
extern long ram_06084BE4;       /* the dragon is gone */

void fall_down(Task *t)
{
    register long d;
    register Falling *b = (Falling *)((char *)t + 28);

    switch (b->stage) {
    case 0:
        b->lean = 0;
        b->time = 0;
        b->stage++;
    case 1:
        KEEP_WAY(13)
        if (b->last_way != 13) TAKE_WAY(13)
        TURN_TO(b->turn_z[0], 0, 204)
        TURN_TO(b->turn_y[0], 0, 145)
        TURN_TO(b->turn_x[0], -341, 96)
        if (++b->time >= 20) {
            b->time = 0;
            b->stage++;
            TAKE_WAY(14)
        }
        break;
    case 2:
        TURN_TO(b->turn_z[0], 0, 204)
        TURN_TO(b->turn_y[0], 0, 145)
        TURN_TO(b->turn_x[0], -341, 96)
        KEEP_WAY(14)
        if (++b->time >= 25) {
            b->stage++;
            b->time = 0;
            b->unknown_ca = 15;
            b->unknown_cc = 15;
            b->unknown_d0 = 0;
            b->how = 11;
            TAKE_WAY(15)
        }
        break;
    case 3:
        KEEP_WAY(15)
        ram_0607CF48.flags |= 4;
        ram_0607CF48.speed = 0;
        if (++b->time >= 20) ram_06084BE4 = 1;
        break;
    }
}
