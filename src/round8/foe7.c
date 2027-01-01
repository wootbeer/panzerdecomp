/* 0609AEB4 */
#include "foe.h"

void init_0609AEB4(Flyer *t)
{
    int n;

    t->shape = (void *)0x2ab0ec;
    START_FLYER(0, 1)
    t->body.place.group = 2;
    n = add_child(0, &t->body);
}

void step_0609AF02(Flyer *t)
{
    WAIT
}

void step_0609AF4C(Flyer *t)
{
    FLYER_CAN_BE_HIT(1280, t->from)
}

void hit_0609AFFC(Flyer *t)
{
    if (t->body.is_hit != 0 && t->body.hit.group == 1) GO_ON(t, t->done = 4)
}

void break_0609B032(Flyer *t)
{
    Puff *p;

    PUFF(Puff, p, step_060914BA)
    PLAY(16, 127)
    ram_06082940->gone++;
    t->routine = 0;
}

void nothing_0609B0A8(Flyer *t)
{
}
