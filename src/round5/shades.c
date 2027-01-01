/* 060A64CE: how dark something is by how far away it is */
int shade_060A64CE(long depth)
{
    if (depth < 0x3200) return 0x94a6;
    else if (depth < 0x4b00) return 0x98c7;
    else if (depth < 0x6400) return 0x9ce8;
    else if (depth < 0x7d00) return 0xa109;
    else if (depth < 0x9600) return 0xa52a;
    else if (depth < 0xaf00) return 0xa94b;
    else if (depth < 0xc800) return 0xad6c;
    else if (depth < 0xe100) return 0xb18d;
    else if (depth < 0xfa00) return 0xb5ae;
    else if (depth < 0x11300) return 0xb9cf;
    return 0xbdf0;
}

/* 060A688C: nine shots of the dragon, one each picture */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { TASK Task *parent; short which, count; } Shots;
void dragonShot2(Shots *t);

void DragonShot2(Shots *t)
{
    Shots *s = (Shots *)add_task(t->parent, dragonShot2);

    s->which = t->count;
    if (++t->count > 8) t->routine = 0;
}
