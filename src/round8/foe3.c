/* 0609435C: one that takes more */
#include "foe.h"
extern long ram_060B63F4[];
extern long ram_060B63F8[];

void init_0609435C(Flyer *t)
{
    int n;

    t->shape = (void *)0x2868c0;
    START_FLYER(0, 5)
    ram_06082940->shown++;
    t->body.place.group = 2;
    n = add_child(0, &t->body);
}

void step_060943B4(Flyer *t)
{
    WAIT
}

void step_06094404(Flyer *t)
{
    FLYER_CAN_BE_HIT(1280, t->speed)
}

void hit_060944B4(Flyer *t)
{
    LESS_LIFE(t->body, ram_060B63F4, ram_060B63F8)
}

/* far away, a simpler one */
void draw_06094568(Flyer *t)
{
    short a[3];
    Matrix *m;

    TURNED(a)
    if (t->drawn_at[2] <= 0x6400) DRAW(0x2868c0, t->move, t->now)
    else DRAW(0x286be8, 0, 0)
    pop_matrix();
}

void break_06094688(Flyer *t)
{
    Puff *p;

    PUFF(Puff, p, step_0601B678)
    PUFF(Puff, p, break_0601B748)
    PLAY(14, 127)
    ram_06082940->gone++;
    t->routine = 0;
}

/* turned to the dragon */
void turn_06094728(Flyer *t)
{
    TURN_TO_DRAGON(t->swing[1])
}

void smoke_06094770(Flyer *t)
{
    Cloud *p = (Cloud *)add_task(t, step_0609157A);

    p->size = 0x540;
    p->at[0] = t->at[0];
    p->at[1] = t->at[1];
    p->at[2] = t->at[2];
    p->sinks = 0;
    p->lasts = 16;
    PLAY(15, 127)
}

void nothing_060947F0(Flyer *t)
{
}
