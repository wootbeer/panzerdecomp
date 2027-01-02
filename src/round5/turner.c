/* 06096BE0: what turns step by step: it waits, shoots twice, and turns on by a quarter of its round, about the axes that it may; and what it shoots (one file in the game) */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { TASK long unknown_10[2], at[3]; char unknown_24[262]; short turn, unknown_12c[15], may_turn[3]; } Owner;     /* 18, 12A, 14A */
typedef struct {
    TASK
    Owner *parent;
    short wait, round, pose;            /* 14 */
    short x_pace, x_now, x_to, y_pace, y_now, y_to, z_pace, z_now, z_to;        /* 1A, 20, 26 */
    char is_still;                      /* 2C */
} Turner;
extern short ram_060B6E58[4], ram_060B6E60[4], ram_060B6E68[4];     /* how far about each axis, by pose */
typedef struct { TASK Task *parent; long unknown_14[2], at[3], speed[3]; } Fired;     /* 1C, 28 */
typedef struct { TASK Task *parent; long unknown_14[3], speed[3], unknown_2c[14], at[3]; } Aimed;
typedef struct { long x, y, z; } Three;     /* 20, 64 */
typedef struct { long by[3]; } Spot;
extern Spot ram_060B6E70[3], ram_060B6E94[3], ram_060B6EB8[3];      /* where the aimed ones come from */
extern Spot ram_060B6EDC[6], ram_060B6F24[6], ram_060B6F6C[6];      /* and the others: three to one side, three to the other */
extern long ram_06046154[], ram_0607FB84[], difficulty;
long random_number(void);
long fixed_mul(long a, long b);
long *set_matrix(long *m);
void rotate_top_y(short a);
void translate_top_by(long x, long y, long z);
void step_0601BFFC(Fired *t), step_06097EC0(Aimed *t);
void shoot_06097370(Owner *t);

#define STOP_PLAYING(n) { \
    Sound *s = &sounds[first_sound--]; \
    s->what = n; \
    s->side = 2; \
    s->volume = 0; \
    sounds[first_sound].what = -1; \
}
#define PACE(axis, n, far) \
    t->axis##_pace = o->may_turn[n] ? far[t->pose] / 42 : 0;
#define NO_LESS(axis) \
    if (t->axis##_pace < 0) t->axis##_pace = -t->axis##_pace;
#define COME(axis) \
    if (t->axis##_now > t->axis##_to) { \
        if (t->axis##_now - t->axis##_to < t->axis##_pace) t->axis##_now = t->axis##_to; \
        else t->axis##_now -= t->axis##_pace; \
    } else { \
        if (t->axis##_to - t->axis##_now < t->axis##_pace) t->axis##_now = t->axis##_to; \
        else t->axis##_now += t->axis##_pace; \
    }
#define START_TO_TURN \
    if (t->x_pace | t->y_pace | t->z_pace) PLAY(22, 127) \
    t->wait = 43; \
    PACE(x, 0, ram_060B6E58) \
    PACE(y, 1, ram_060B6E60) \
    PACE(z, 2, ram_060B6E68) \
    NO_LESS(x) \
    NO_LESS(y) \
    NO_LESS(z) \
    t->x_to = t->x_now + ram_060B6E58[t->pose]; \
    t->y_to = t->y_now + ram_060B6E60[t->pose]; \
    t->z_to = t->z_now + ram_060B6E68[t->pose]; \
    t->is_still = 0; \
    t->step++;
#define TURN \
    COME(x) \
    COME(y) \
    COME(z) \
    if (--t->wait == 0) { \
        t->pose = t->pose + 1 & 3; \
        t->step++; \
    }
#define WAIT \
    if (--t->wait == 0) t->step++;

void step_06096BE0(Turner *t)
{
    Owner *o = t->parent;

    switch (t->step) {
    case 0:
        t->pose = 0;
        t->round = 0;
        t->step++;
    case 1:
        STOP_PLAYING(22)
        t->wait = 5;
        t->x_now = 0;
        t->y_now = 0;
        t->z_now = 0;
        t->is_still = 1;
        t->step++;
    case 2:
        WAIT
        break;
    case 3:
        t->wait = 26;
        if (t->round != 2) shoot_06097370(o);
        t->step++;
    case 4:
        WAIT
        break;
    case 5:
        t->wait = 5;
        t->step++;
    case 6:
        WAIT
        break;
    case 7:
        t->wait = 15;
        if (t->round != 2) shoot_06097370(o);
        t->step++;
    case 8:
        WAIT
        break;
    case 9:
        START_TO_TURN
    case 10:
        TURN
        break;
    case 11:
        STOP_PLAYING(22)
        t->wait = 30;
        t->x_pace = 0;
        t->y_pace = 0;
        t->z_pace = 0;
        t->is_still = 1;
        t->step++;
    case 12:
        WAIT
        break;
    case 13:
        START_TO_TURN
    case 14:
        TURN
        break;
    case 15:
        STOP_PLAYING(22)
        t->wait = 15;
        t->x_pace = 0;
        t->y_pace = 0;
        t->z_pace = 0;
        t->is_still = 1;
        t->step++;
    case 16:
        if (--t->wait == 0) {
            t->round = t->round + 1 & 3;
            t->step = 1;
        }
        break;
    }
}

#define SINE(a) ((long *)0x200000)[(a) & 0xfff]
#define COSINE(a) ((long *)0x201000)[(a) & 0xfff]
#define FIRE(spot, way) \
    transform_0601F224(spot.by, &at.x, m); \
    p = (Fired *)add_task(t, step_0601BFFC); \
    if (1) { p->at[0] = at.x; p->at[1] = at.y; p->at[2] = at.z; } \
    if (1) { COPY(p->speed, way) }
#define FIRE_SIX(spots) \
    FIRE(spots[0], one) \
    FIRE(spots[1], one) \
    FIRE(spots[2], one) \
    FIRE(spots[3], other) \
    FIRE(spots[4], other) \
    FIRE(spots[5], other)
#define TAKE_AIM(time) \
    one[0] = (ram_0607FB70[0] - at.x) / time; \
    one[1] = (ram_0607FB70[1] - at.y) / time; \
    one[2] = (ram_0607FB70[2] - at.z) / time + ram_0607FB84[0];
#define AIM(spot) \
    transform_0601F224(spot.by, &at.x, m); \
    q = (Aimed *)add_task(t, step_06097EC0); \
    if (1) { q->at[0] = at.x; q->at[1] = at.y; q->at[2] = at.z; } \
    if (1) { COPY(q->speed, one) }
#define AIM_THREE(spots, hard, easy) \
    n = random_number() % 3; \
    transform_0601F224(spots[n].by, &at.x, m); \
    switch (difficulty) { \
    case 2: \
        TAKE_AIM(hard) \
        break; \
    default: \
        TAKE_AIM(easy) \
        break; \
    } \
    AIM(spots[0]) \
    AIM(spots[1]) \
    AIM(spots[2])

void shoot_06097370(Owner *t)
{
    long *m;
    Three at;
    long one[3], other[3];
    Fired *p;
    Aimed *q;
    int n;

    one[0] = fixed_mul(0x300, SINE(t->turn + -0x8aa));
    one[1] = 0;
    one[2] = fixed_mul(0x300, COSINE(t->turn + -0x8aa)) + ram_0607FB84[0];
    other[0] = fixed_mul(0x300, SINE(t->turn + -0x756));
    other[1] = 0;
    other[2] = fixed_mul(0x300, COSINE(t->turn + -0x756)) + ram_0607FB84[0];
    push_matrix();
    m = set_matrix(ram_06046154);
    translate_top_by(t->at[0], t->at[1], t->at[2]);
    rotate_top_y(t->turn);
    if (t->may_turn[0]) { FIRE_SIX(ram_060B6EDC) }
    if (t->may_turn[1]) { FIRE_SIX(ram_060B6F24) }
    if (t->may_turn[2]) { FIRE_SIX(ram_060B6F6C) }
    if (t->may_turn[0]) { AIM_THREE(ram_060B6E70, 24, 26) }
    if (t->may_turn[1]) { AIM_THREE(ram_060B6E94, 30, 32) }
    if (t->may_turn[2]) { AIM_THREE(ram_060B6EB8, 36, 38) }
    pop_matrix();
    if (t->may_turn[0] | t->may_turn[1] | t->may_turn[2]) PLAY(23, 127)
}
