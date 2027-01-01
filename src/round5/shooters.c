/* 06099CEE: when the small flyers of the fifth episode shoot: twice, so often */
#include "collide.h"
#include "task.h"
#include "enemy.h"
void nothing_06099CEE(void)
{
}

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
