/* 0609BA48: where the small flyers go next, along with the dragon */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[14], from[3]; } Mover;
#define SINES ((struct { long sine[1024], cosine[4096]; } *)0x200000)
extern long ram_0607FB84[];
void step_0609BB64(Mover *t);

void aim_0609BA48(Motion *m, long far, short a, short by)
{
    m->speed[0] = far * (SINES->sine[(a + by) & 0xfff] - SINES->sine[a & 0xfff]) / 0x10000;
    m->speed[1] = 0;
    m->speed[2] = far * (SINES->cosine[(a + by) & 0xfff] - SINES->cosine[a & 0xfff]) / 0x10000;
    m->speed[2] += ram_0607FB84[0];
}

/* one that is where the dragon is, and so far from it, after 40 pictures */
void send_0609BAD0(Mover *t, long *by)
{
    Mover *p;
    long v[3];

    v[0] = (ram_0607FB70[0] + by[0] - t->at[0]) / 40;
    v[1] = (ram_0607FB70[1] + by[1] - t->at[1]) / 40;
    v[2] = (ram_0607FB70[2] + by[2] - t->at[2]) / 40 + ram_0607FB84[0];
    p = (Mover *)add_task(t, step_0609BB64);
    p->from[0] = t->at[0];
    p->from[1] = t->at[1];
    p->from[2] = t->at[2];
    p->speed[0] = v[0];
    p->speed[1] = v[1];
    p->speed[2] = v[2];
}

void step_0609E0B0(Mover *t);

void aim_0609DF8C(Motion *m, long far, short a, short by)
{
    a += 0x400;
    m->speed[0] = -(far * (SINES->sine[(a + by) & 0xfff] - SINES->sine[a & 0xfff])) / 0x10000;
    m->speed[1] = 0;
    m->speed[2] = -(far * (SINES->cosine[(a + by) & 0xfff] - SINES->cosine[a & 0xfff])) / 0x10000;
    m->speed[2] += ram_0607FB84[0];
}

/* one that is where the dragon is, and so far from it, after 40 pictures */
void send_0609E01C(Mover *t, long *by)
{
    Mover *p;
    long v[3];

    v[0] = (ram_0607FB70[0] + by[0] - t->at[0]) / 40;
    v[1] = (ram_0607FB70[1] + by[1] - t->at[1]) / 40;
    v[2] = (ram_0607FB70[2] + by[2] - t->at[2]) / 40 + ram_0607FB84[0];
    p = (Mover *)add_task(t, step_0609E0B0);
    p->from[0] = t->at[0];
    p->from[1] = t->at[1];
    p->from[2] = t->at[2];
    p->speed[0] = v[0];
    p->speed[1] = v[1];
    p->speed[2] = v[2];
}
