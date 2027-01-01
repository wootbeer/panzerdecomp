/* 0609FFAE: five kinds that are only there to be shot at, and what two of them let go */
#include "foe.h"
extern Moment ram_060C2354[], ram_060C23E4[], ram_060C2490[];
void step_060A01A0(Task *t), step_060A0774(Task *t), step_060A08A2(Shot *t), step_060A0AFC(Task *t);

void add_0609FFAE(Task *t)
{
    add_task(t, step_060A01A0);
    t->routine = 0;
}

void init_0609FFC6(Flyer *t)
{
    int n;

    START_FLYER(0x2cfc34, 256, 0, 3)
}

void init_060A0030(Flyer *t)
{
    int n;

    START_FLYER(0x2cff20, 256, 0, 3)
}

void init_060A0084(Flyer *t)
{
    int n;

    START_FLYER(0x2d011c, 0, 0, 2)
}

void init_060A00E8(Flyer *t)
{
    int n;

    START_FLYER(0x2d0200, 0, 0, 2)
}

void init_060A0138(Flyer *t)
{
    int n;

    START_FLYER(0x2d0308, 0, 0, 2)
}

void play_060A039E(Task *t)
{
    PLAY(18, 127)
}

void play_060A03C8(Task *t)
{
    PLAY(18, 127)
}

/* it goes off from where it is towards the dragon */
void shoot_060A03FC(Flyer *t)
{
    Shot *p = (Shot *)add_task(t, step_060A0774);

    START_PUFF(ram_060C2354, 8, 136, 0xf000);
    p->speed = 1280;
    transform_0601F224(t->drawn_at, p->at, ram_0607FD10);
    aim_06015100(p->at, ram_0607FB70, ram_0607FB7C);
    p->nearer = 0;
    PLAY(20, 127)
}

void shoot_060A04C4(Task *t, long *at, long speed, Turn *angle)
{
    Shot *p = (Shot *)add_task(t, step_060A0AFC);

    START_PUFF(ram_060C23E4, 8, 136, 0xf214);
    p->at[0] = at[0];
    p->at[1] = at[1];
    p->at[2] = at[2];
    p->speed = speed;
    p->angle[0] = angle->a[0];
    p->angle[1] = angle->a[1];
    p->nearer = 0;
    PLAY(20, 127)
}

void add_060A0578(Flyer *t)
{
    Shot *p = (Shot *)add_task(t, step_060A08A2);

    START_PUFF(ram_060C2490, 5, 136, 0xf238);
    p->at[0] = t->at[0];
    p->at[1] = t->at[1];
    p->at[2] = t->at[2];
    p->nearer = 0;
}

void step_060A08A2(Shot *t)
{
    long *at = t->at;
    Moving *m = &t->moving;

    t->time++;
    switch (t->step) {
    case 0:
        t->step++;
    case 1:
        push_matrix();
        translate_top(at);
        draw_moving_nearer(m, t->nearer);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
        break;
    }
}
