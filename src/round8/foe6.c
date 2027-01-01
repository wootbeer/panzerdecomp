/* 0609A9C0: one that bursts into pieces */
#include "foe.h"
extern char ram_060B3868[];
extern long ram_060BBFCC[];
extern long ram_060BBFDA[];
extern long ram_060BBFE8[7][3];
extern void *ram_060BC03C[7];

void init_0609A9C0(Flyer *t)
{
    int n;

    t->shape = (void *)0x2a5314;
    START_FLYER(ram_060BBFCC, 3)
    ram_06082940->shown++;
    t->body.place.group = 2;
    n = add_child(0, &t->body);
}

void step_0609AA1A(Flyer *t)
{
    WAIT
}

void step_0609AA6C(Flyer *t)
{
    FLYER_CAN_BE_HIT(1280, t->speed)
}

void hit_0609AB1C(Flyer *t)
{
    LESS_LIFE(t->body, ram_060BBFCC, ram_060BBFDA)
}

/* far away, a simpler one */
void draw_0609ABD0(Flyer *t)
{
    short a[3];
    Matrix *m;

    TURNED(a)
    if (t->drawn_at[2] <= 0x6400) DRAW(0x2a5314, t->move, t->now)
    else DRAW(0x2a57b4, t->move, t->now)
    pop_matrix();
}

void break_0609ACF6(Flyer *t)
{
    Puff *p;

    PIECES(ram_060BBFE8, ram_060BC03C, t->body.hit.at, 768)
    PUFF(Puff, p, step_060914BA)
    PLAY(16, 127)
    ram_06082940->gone++;
    t->routine = 0;
}

void shoot_0609AE40(Flyer *t)
{
    Shot *p = (Shot *)add_task(t, step_0601B890);

    p->flight.at[0] = t->at[0];
    p->flight.at[1] = t->at[1];
    p->flight.at[2] = t->at[2];
    p->speed = 0x400;
    p->kind = ram_060B3868;
    PLAY(20, 127)
}

void nothing_0609AE98(Flyer *t)
{
}
