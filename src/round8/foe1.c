/* 06090158: one that flies and leaves smoke behind */
#include "foe.h"
extern long ram_0609B978[];
extern long ram_0609B986[];

void init_06090158(Flyer *t)
{
    int n;

    t->shape = (void *)0x2813e4;
    START_FLYER(0, 1)
    ram_06082940->shown++;
    t->body.place.group = 2;
    n = add_child(0, &t->body);
}

void step_060901AE(Flyer *t)
{
    WAIT
}

void step_060901FC(Flyer *t)
{
    FLYER_CAN_BE_HIT(1280, t->speed)
}

void hit_060902AC(Flyer *t)
{
    LESS_LIFE(t->body, ram_0609B978, ram_0609B986)
}

void break_0609035A(Flyer *t)
{
    Puff *p;

    PUFF(Puff, p, step_0601B678)
    PUFF(Puff, p, break_0601B748)
    PLAY(14, 127)
    ram_06082940->gone++;
    t->routine = 0;
}

void smoke_060903F0(Flyer *t)
{
    Cloud *p = (Cloud *)add_task(t, step_0609157A);

    p->size = 0x600;
    p->at[0] = t->at[0];
    p->at[1] = t->at[1];
    p->at[2] = t->at[2];
    p->sinks = 0;
    p->lasts = 16;
    PLAY(15, 127)
}

void nothing_06090450(Flyer *t)
{
}
