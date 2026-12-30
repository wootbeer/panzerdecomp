/* 0600BA0C, 0600BA82: the nearest of four directions; the dragon leans into a roll to one side or the other, while its nose and its neck go where they are wanted */
#include "task.h"

typedef struct {
    char unknown_00[10];
    short unknown_0a, unknown_0c;       /* 0A */
    short up, across;                   /* 0E: how far the pad is pushed */
    char unknown_12[12];
    short held;                         /* 1E: 1, 2: up and down; 4, 8: to the sides */
    char unknown_20[72];
    short shown[3], colour[3];          /* 68 */
    short turn[3];                      /* 74 */
    short wanted[3];                    /* 7A */
} Steering;

typedef struct {
    char unknown_00[28];
    Steering s;                         /* 1C */
    char unknown_9c[218];
    short nose, roll;                   /* 176 */
} Steered;

/* from b to a the shorter way round; a turn is 1000h */
#define DIFFERENCE(a, b) ((d = (a) - (b) & 4095) >= 2048 ? -4096 + d : d)
#define TOWARDS(i, step) \
    if (DIFFERENCE(s->wanted[i], s->turn[i]) < 0) { \
        if (DIFFERENCE(s->wanted[i] + step, s->turn[i]) >= 0) s->turn[i] = s->wanted[i]; \
        else s->turn[i] -= step; \
    } else { \
        if (DIFFERENCE(s->wanted[i] - step, s->turn[i]) <= 0) s->turn[i] = s->wanted[i]; \
        else s->turn[i] += step; \
    }

void set_colours_0600BA0C(Steered *t)
{
    Steering *b = &t->s;

    b->colour[1] = b->unknown_0c * 512 / 1020;
    b->colour[0] = b->unknown_0a * 341 / 1020;
    b->colour[2] = b->colour[1] / 2;
    b->shown[0] = b->colour[0];
    b->shown[1] = b->colour[1];
    b->shown[2] = b->colour[2];
}

/* the nearest of four directions, and each turned: 1000h is the full circle */
short direction(short a)
{
    a = (a - 0x200) & 0xfff;
    if (a < 0x400) return 0;
    if (a < 0x800) return 0x400;
    if (a < 0xc00) return 0x800;
    return 0xc00;
}

short direction_right(short a)
{
    a = (a + 0x200) & 0xfff;
    if (a < 0x400) return 0x400;
    if (a < 0x800) return 0x800;
    if (a < 0xc00) return 0xc00;
    return 0;
}

short direction_left(short a)
{
    a = (a - 0x200) & 0xfff;
    if (a < 0x400) return 0xc00;
    if (a < 0x800) return 0;
    else if (a < 0xc00) return 0x400;
    return 0x800;
}

short direction_behind(short a)
{
    a = (a + 0x200) & 0xfff;
    if (a < 0x400) return 0x800;
    if (a < 0x800) return 0xc00;
    else if (a < 0xc00) return 0;
    return 0x400;
}

/* with the pad pushed far, where it is wanted moves as well */
void steer_far(Steered *t)
{
    Steering *s = &t->s;
    short more;
    long d;

    more = s->across * 284 / 1020;
    if (more < -227 && (s->held & 4 ? 1 : 0)) s->wanted[1] -= 34;
    else if (more > 227 && (s->held & 8 ? 1 : 0)) s->wanted[1] += 34;
    s->wanted[1] = s->wanted[1] & 4095;
    s->wanted[1] = s->wanted[1] > 568 ? s->wanted[1] : 568;
    s->wanted[1] = s->wanted[1] < 3527 ? s->wanted[1] : 3527;
    TOWARDS(1, 102)
    t->roll = more + s->turn[1];
    more = s->up * 227 / 1020;
    if (more < -170 && (s->held & 2 ? 1 : 0)) {
        if ((s->wanted[0] -= 34) < -56) s->wanted[0] = -56;
    } else if (more > 170 && (s->held & 1 ? 1 : 0)) {
        if ((s->wanted[0] += 34) > 170) s->wanted[0] = 170;
    }
    TOWARDS(0, 11)
    t->nose = more + s->turn[0];
    TOWARDS(2, 11)
}

void steer(Steered *t)
{
    Steering *s = &t->s;
    short more;
    long d;

    more = s->across * 284 / 1020;
    s->wanted[1] = s->wanted[1] & 4095;
    TOWARDS(1, 102)
    t->roll = more + s->turn[1];
    more = s->up * 227 / 1020;
    TOWARDS(0, 11)
    t->nose = more + s->turn[0];
    TOWARDS(2, 11)
}

void roll_left(Steered *t)
{
    Steering *s = &t->s;
    short left, more;
    long d;
    long n;

    s->turn[1] -= 102;
    left = DIFFERENCE(s->turn[1], s->wanted[1]);
    if ((n = left) > -341 && n < 0) s->turn[1] = s->wanted[1];
    more = s->across * 284 / 1020;
    t->roll = more + s->turn[1];
    more = s->up * 227 / 1020;
    TOWARDS(0, 11)
    t->nose = more + s->turn[0];
    TOWARDS(2, 11)
}

void roll_right(Steered *t)
{
    Steering *s = &t->s;
    short left, more;
    long d;
    long n;

    s->turn[1] += 102;
    left = DIFFERENCE(s->turn[1], s->wanted[1]);
    if ((n = left) < 341 && n > 0) s->turn[1] = s->wanted[1];
    more = s->across * 284 / 1020;
    t->roll = more + s->turn[1];
    more = s->up * 227 / 1020;
    TOWARDS(0, 11)
    t->nose = more + s->turn[0];
    TOWARDS(2, 11)
}
