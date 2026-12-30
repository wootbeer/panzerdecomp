#include "task.h"
typedef struct { long a[12]; } Twelve;
extern struct Settings {
    short how, flags;
    void *a, *second;                   /* 04 */
    long b;                             /* 0C */
    Twelve first;                       /* 10 */
} ram_0607FB0C;
typedef struct Settings Settings;
typedef struct {
    char unknown_00[32];
    long lowest, unknown_24, highest;   /* 20 */
} Limits;
typedef struct {
    char unknown_00[24];
    Limits *limits;                     /* 18 */
    long unknown_1c[11];
    long value;                         /* 48 */
} Limited;
/* from 1C on */
typedef struct { char unknown_00[44]; long value; } Kept;
Task *add_task(Task *parent, TaskRoutine routine);
typedef struct {
    short unknown_00[3];
    short step, unknown_08, now;        /* 06 */
    char unknown_0c[24];
    long what[3];                       /* 24 */
} Wings;
typedef struct { short x, y, z; } Turn;
typedef struct {
    short count, steps, steps_back, unknown_06; /* 00 */
    long (*from)[3];                    /* 08 */
    long (*at)[3];                      /* 0C */
    short *lean;                        /* 10 */
    long *unknown_14;
} Eyes;
extern Turn ram_0607FB58;
extern long ram_0607FB4C[3], ram_0607FB7C[3], ram_0607CFB4[], ram_0607FD10[], ram_0607FCE0[], ram_06046154[];
int angles_from(long *v, short *angles);
extern long ram_0607FBC0[];
extern short ram_0603F7E0, ram_0603F7E2;
void copy_matrix(long *from, long *to);
void translate(long *v, long *m);
void rotate_x(short a, long *m);
void rotate_y(short a, long *m);
void transform_0601F224(long *v, long *to, long *m);
void translate_by(long x, long y, long z, long *m);
#define BYTES(t) ((char *)(t))
#define SHORT(t, n) (*(short *)(BYTES(t) + (n)))
#define LONG(t, n) (*(long *)(BYTES(t) + (n)))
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
int is_box_at_seen(long *at, long *size, short *to, long *depth);
void turn_square(short *at, short *size, short angle, short *to);
int clip_06026AA8(short *p);
void draw_shaded_edge(short *p, long depth, unsigned short colour, Shades *shades);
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

void limit_06011330(Task *task)
{
    Kept *k = (Kept *)((char *)task + 28);

    {
        long limit[1], v, *p;

        if ((v = *(p = &k->value)) > (limit[0] = ((Limited *)task)->limits->lowest)) *p = v;
        else *p = limit[0];
    }
    {
        long limit[1], v, *p;

        if ((v = *(p = &k->value)) < (limit[0] = ((Limited *)task)->limits->highest)) *p = v;
        else *p = limit[0];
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

/* 06011412 */
int set_06011412(short how, void *a, long b, char *from)
{
    Settings *s = &ram_0607FB0C;

    if ((s->flags & 1 ? 1 : 0) != 0) return 0;
    s->how = how;
    s->b = b;
    switch (how) {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        s->a = a;
        if (from) s->first = *(Twelve *)from;
        break;
    case 5:
        s->second = a;
        if (from) s->first = *(Twelve *)from;
        break;
    default:
        return 0;
    }
    return 1;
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

void nothing_060119F4(void)
{
}
