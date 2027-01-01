/* 060A0D18: one that comes up to a height */
#include "foe.h"
void step_060A1006(Task *t);
void shoot_060A04C4(Task *t, long *at, long speed, Turn *angle);

int is_up_060A0D18(Flyer *t, long y)
{
    if (t->at[1] < y) {
        t->at[1] = y;
        t->old_at[1] = y;
        ((Falls *)t)->unknown_e8 = 0;
        ((Falls *)t)->pull[1] = 0;
        t->speed[1] = 0;
        return 1;
    }
    return 0;
}

void init_060A0D42(Flyer *t)
{
    int n;

    START_FLYER(0x2d1764, 0, 1, 2)
    ram_06082940->shown++;
}

void init_060A0DB0(Flyer *t)
{
    int n;

    START_FLYER(0x2d1d88, 0, 1, 2)
    ram_06082940->shown++;
}

void step_060A0E0A(Flyer *t)
{
    CAN_BE_HIT(30, 1536)
    show_on_radar(t->at, 374);
}

void hit_060A0EB0(Flyer *t)
{
    GONE_IF_HIT
}

void break_060A0F00(Flyer *t)
{
    Burst *p;
    Motion *m = (Motion *)t->old_at;

    PUFF(Burst, p, step_0601B678, t->at)
    p->speed[0] = m->speed[0];
    p->speed[1] = m->speed[1];
    p->speed[2] = m->speed[2];
    PUFF(Burst, p, break_0601B748, m->at)
    PLAY(22, 127)
    t->routine = 0;
    ram_06082940->gone++;
}

void follow_060A0F84(Flyer *t)
{
    Motion *m = (Motion *)t->old_at;

    m->at[0] = ((Flyer *)t->parent)->at[0];
    m->at[1] = ((Flyer *)t->parent)->at[1] + 384;
    m->at[2] = ((Flyer *)t->parent)->at[2];
}

int is_level_060A0FC4(Flyer *t, long d)
{
    if (abs(ram_0607FB70[1] - t->at[1]) < d) return 1;
    return 0;
}

void add_060A0FF6(Flyer *t)
{
    Task *p = add_task(t, step_060A1006);
}
