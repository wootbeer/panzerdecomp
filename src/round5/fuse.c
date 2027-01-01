/* 06098188: one puff where something was hit, and its sound */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { long by[3]; short wait, unknown_0e; } Throw;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[8], own[3], wait; Throw *list; short left; } Thrower;
typedef struct { long at[3], speed[3], more[8]; } Flight;
extern Throw ram_060B6FD4[];
extern long ram_0607FB84[];
void step_06092A24(Thrower *t);

void add_06098188(Task *t, long *at)
{
    Thrower *p;
    Flight m;
    long nearer[3];

    nearer[0] = at[0];
    nearer[1] = at[1];
    nearer[2] = at[2] - 0x1900;
    transform_0601F224(at, m.at, ram_0607FCE0);
    m.speed[0] = 0;
    m.speed[1] = 0;
    m.speed[2] = ram_0607FB84[0];
    p = (Thrower *)add_task(t, step_06092A24);
    p->list = ram_060B6FD4;
    p->left = 1;
    p->at[0] = (&m)->at[0];
    p->at[1] = (&m)->at[1];
    p->at[2] = (&m)->at[2];
    p->speed[0] = (&m)->speed[0];
    p->speed[1] = (&m)->speed[1];
    p->speed[2] = (&m)->speed[2];
    PLAY(18, 127);
}
