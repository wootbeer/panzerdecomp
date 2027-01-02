/* 0609958C: how the small flyers of the fifth episode go, and when they shoot */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { TASK Task *parent; long unknown_14, part, wait, unknown_20[3], at[3], speed[3]; char unknown_44[32]; short turns[3]; } Goer;
typedef struct { long at[3], speed[3], length; short turn[3], by[3]; } Swing;
typedef struct { long at[3], speed[3], unknown_18[4], pull[3]; } Flight;
#define SINES ((struct { long sine[1024], cosine[4096]; } *)0x200000)
extern long ram_0607FB84[];

#define NEXT(wait_) \
        t->wait = wait_; \
        t->part++;
#define FLY_ON \
        if (--t->wait <= 0) t->part++; \
        FLY(m->at, m->speed) \
        break;
#define FLY(a, b) a[0] += b[0]; a[1] += b[1]; a[2] += b[2];
#define CURVE(m, first, second, pull_x, pull_z, back_x, third, last) \
    switch (t->part) { \
    case 0: \
        m->speed[0] = 0; \
        m->speed[1] = 0; \
        m->speed[2] = first; \
        NEXT(73) \
    case 1: \
        FLY_ON \
    case 2: \
        m->speed[2] = second; \
        m->pull[0] = pull_x; \
        m->pull[1] = 0; \
        m->pull[2] = pull_z; \
        NEXT(54) \
    case 3: \
        if (--t->wait <= 0) t->part++; \
        FLY(m->speed, m->pull) \
        FLY(m->at, m->speed) \
        t->turns[1] -= 28; \
        break; \
    case 4: \
        m->pull[0] = back_x; \
        NEXT(54) \
    case 5: \
        if (--t->wait <= 0) t->part++; \
        FLY(m->speed, m->pull) \
        FLY(m->at, m->speed) \
        t->turns[1] -= 9; \
        break; \
    case 6: \
        m->speed[0] = 0; \
        m->speed[2] = third; \
        NEXT(182) \
    case 7: \
        FLY_ON \
    case 8: \
        m->speed[2] = last; \
        NEXT(146) \
    case 9: \
        FLY(m->at, m->speed) \
        break; \
    }
/* the last way is round a circle */
#define ROUND(m, side, down, third, wait_, far, from) \
    switch (t->part) { \
    case 0: \
        m->speed[0] = 0; \
        m->speed[1] = 0; \
        m->speed[2] = -2100; \
        NEXT(73) \
    case 1: \
        FLY_ON \
    case 2: \
        m->speed[0] = 0; \
        m->speed[1] = 0; \
        m->speed[2] = -1750; \
        NEXT(73) \
    case 3: \
        FLY_ON \
    case 4: \
        m->speed[0] = 0; \
        m->speed[1] = 0; \
        m->speed[2] = -933; \
        NEXT(109) \
    case 5: \
        FLY_ON \
    case 6: \
        m->speed[0] = side; \
        m->speed[1] = down; \
        m->speed[2] = third; \
        NEXT(182) \
    case 7: \
        FLY_ON \
    case 8: \
        m->speed[0] = 0; \
        m->speed[1] = 0; \
        m->speed[2] = -700; \
        NEXT(219) \
    case 9: \
        FLY_ON \
    case 10: \
        m->length = far; \
        m->turn[0] = 0; \
        m->turn[1] = from; \
        m->turn[2] = 0; \
        m->by[0] = 0; \
        m->by[1] = 28; \
        m->by[2] = 0; \
        NEXT(146) \
    case 11: \
        m->turn[0] += m->by[0]; \
        m->turn[1] += m->by[1]; \
        m->speed[1] = fixed_mul(m->length, SINES->sine[m->turn[0] & 0xfff]); \
        across = fixed_mul(m->length, SINES->cosine[m->turn[0] & 0xfff]); \
        m->speed[0] = fixed_mul(across, SINES->sine[m->turn[1] & 0xfff]); \
        m->speed[2] = fixed_mul(across, SINES->cosine[m->turn[1] & 0xfff]); \
        m->speed[1] += 262; \
        m->speed[2] += ram_0607FB84[0]; \
        FLY(m->at, m->speed) \
        break; \
    }
#define WAY(first, second, third) \
    Motion *m = (Motion *)t->at; \
 \
    switch (t->part) { \
    case 0: \
        m->speed[0] = 0; \
        m->speed[1] = 0; \
        m->speed[2] = first; \
        NEXT(182) \
    case 1: \
        FLY_ON \
    case 2: \
        m->speed[2] = second; \
        NEXT(182) \
    case 3: \
        FLY_ON \
    case 4: \
        m->speed[2] = third; \
        NEXT(146) \
    case 5: \
        FLY(m->at, m->speed) \
        break; \
    }

void go_060990A0(Goer *t)
{
    Flight *m = (Flight *)t->at;

    CURVE(m, 2450, 746, -5, -13, 5, -839, -1225)
}

void go_06099244(Goer *t)
{
    Flight *m = (Flight *)t->at;

    CURVE(m, 2625, 2333, -18, -42, 18, -909, -1312)
}

void go_060993E8(Goer *t)
{
    Flight *m = (Flight *)t->at;

    CURVE(m, 3325, 1586, -17, -28, 13, -909, -1312)
}

void go_0609958C(Goer *t)
{
    WAY(-1399, -979, -1487)
}

void go_06099656(Goer *t)
{
    WAY(-1357, -881, -1487)
}

void go_06099720(Goer *t)
{
    WAY(-1399, -979, -1225)
}

void go_060997EA(Goer *t)
{
    Swing *m = (Swing *)t->at;
    long across;

    ROUND(m, -41, 41, -601, 182, 668, 107)
}

void go_06099A6E(Goer *t)
{
    Swing *m = (Swing *)t->at;
    long across;

    ROUND(m, 0, 70, -573, 182, 800, 2229)
}

void nothing_06099CEE(void)
{
}

/* when they shoot: twice, so often */
typedef struct { TASK Task *parent; long unknown_14[3], part, wait, times, unknown_2c[20], from[3], at[3]; } Shooter;
typedef struct { TASK Task *parent; long shape, unknown_18, at[3], unknown_28[15], speed; } Shot;
void step_0601B890(Shot *t);

#define SHOOT(from_) { \
            Shot *p; \
 \
            PLAY(17, 127); \
            p = (Shot *)add_task(t, step_0601B890); \
            p->shape = 0x234128; \
            p->speed = 512; \
            p->at[0] = from_[0]; \
            p->at[1] = from_[1]; \
            p->at[2] = from_[2]; \
        }
#define SHOOT_AGAIN(times_, first, later, from_, then) \
    if (t->times < times_) switch (t->part) { \
    case 0: \
        t->wait = first; \
        t->part++; \
    case 1: \
        if (--t->wait <= 0) t->part++; \
        break; \
    case 2: \
        SHOOT(from_) \
        t->wait = 8; \
        t->part++; \
    case 3: \
        if (--t->wait <= 0) t->part++; \
        break; \
    case 4: \
        SHOOT(then) \
        t->wait = later; \
        t->part = 1; \
        t->times++; \
        break; \
    }

void shoot_06099CF2(Shooter *t)
{
    SHOOT_AGAIN(1, 183, 100, t->at, t->at)
}

void shoot_06099E24(Shooter *t)
{
    SHOOT_AGAIN(1, 286, 100, t->at, t->at)
}

void shoot_06099F62(Shooter *t)
{
    SHOOT_AGAIN(1, 361, 100, t->at, t->at)
}

void shoot_0609A0A0(Shooter *t)
{
    SHOOT_AGAIN(2, 277, 84, t->at, t->at)
}

void shoot_0609A1EC(Shooter *t)
{
    SHOOT_AGAIN(1, 341, 100, t->at, t->at)
}

void shoot_0609A32A(Shooter *t)
{
    SHOOT_AGAIN(1, 401, 100, t->from, t->at)
}

#define SHOOT_ON(from_, then, again) \
    switch (t->part) { \
    case 0: \
        t->times = 0; \
        t->part++; \
    case 1: \
        SHOOT(from_) \
        NEXT_IN(8) \
    case 2: \
        if (--t->wait <= 0) t->part++; \
        break; \
    case 3: \
        SHOOT(then) \
        NEXT_IN(8) \
    case 4: \
        if (--t->wait <= 0) t->part++; \
        break; \
    case 5: \
        SHOOT(from_) \
        NEXT_IN(60) \
        t->times++; \
    case 6: \
        if (--t->wait <= 0) { \
            if (t->times < 3) t->part = again; \
            else t->part++; \
            break; \
        } \
    }
#define NEXT_IN(wait_) \
        t->wait = wait_; \
        t->part++;
void shoot_0609A46C(Shooter *t)
{
    SHOOT_ON(t->at, t->at, 1)
}

void shoot_0609A630(Shooter *t)
{
    SHOOT_ON(t->from, t->at, 0)
}
