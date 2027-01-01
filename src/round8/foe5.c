/* 0609A740 */
#include "foe.h"
extern long ram_060B9478[];
extern long ram_060B9486[];

void init_0609A740(Flyer *t)
{
    int n;

    t->shape = (void *)0x2a4dac;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = (long)ram_060B9478;
    t->life = 1;
    t->can_be_shot = 1;
    t->body.place.group = 2;
    n = add_child(0, &t->body);
}

void step_0609A788(Flyer *t)
{
    WAIT
}

void step_0609A7D4(Flyer *t)
{
    FLYER_CAN_BE_HIT(2560, t->speed)
}

void hit_0609A884(Flyer *t)
{
    LESS_LIFE(t->body, ram_060B9478, ram_060B9486)
}

void break_0609A932(Flyer *t)
{
    Puff *p;

    PUFF(Puff, p, step_0601B678)
    PUFF(Puff, p, break_0601B748)
    PLAY(14, 127)
    t->routine = 0;
}

void nothing_0609A9A0(Flyer *t)
{
}
