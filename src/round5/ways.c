/* 0609958C: how the small flyers of the fifth episode go, and when they shoot */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { TASK Task *parent; long unknown_14, part, wait, unknown_20[3], at[3], speed[3]; } Goer;

#define NEXT(wait_) \
        t->wait = wait_; \
        t->part++;
#define FLY_ON \
        if (--t->wait <= 0) t->part++; \
        FLY(m->at, m->speed) \
        break;
#define FLY(a, b) a[0] += b[0]; a[1] += b[1]; a[2] += b[2];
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
