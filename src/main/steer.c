/* 0600C108: the dragon leans into a roll to one side or the other, while its nose and its neck go where they are wanted */
#include "task.h"

typedef struct {
    char unknown_00[14];
    short up, across;                   /* 0E: how far the pad is pushed */
    char unknown_12[98];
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
#define TOWARDS(i) \
    if (DIFFERENCE(s->wanted[i], s->turn[i]) < 0) { \
        if (DIFFERENCE(s->wanted[i] + 11, s->turn[i]) >= 0) s->turn[i] = s->wanted[i]; \
        else s->turn[i] -= 11; \
    } else { \
        if (DIFFERENCE(s->wanted[i] - 11, s->turn[i]) <= 0) s->turn[i] = s->wanted[i]; \
        else s->turn[i] += 11; \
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
    TOWARDS(0)
    t->nose = more + s->turn[0];
    TOWARDS(2)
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
    TOWARDS(0)
    t->nose = more + s->turn[0];
    TOWARDS(2)
}
