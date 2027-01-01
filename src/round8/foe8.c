/* 0609B0AC: one that swings as it flies */
#include "foe.h"

void init_0609B0AC(Flyer *t)
{
    int n;

    t->shape = (void *)0x2ab548;
    START_FLYER(0, 1)
    ram_06082940->shown++;
    t->body.place.group = 2;
    n = add_child(0, &t->body);
}

void step_0609B102(Flyer *t)
{
    WAIT
}

void step_0609B150(Flyer *t)
{
    FLYER_CAN_BE_HIT(768, t->from)
}

void hit_0609B200(Flyer *t)
{
    if (t->body.is_hit != 0 && t->body.hit.group == 1) GO_ON(t, t->done = 4)
}

/* 0601B13C: a thing in its place and turned; two angles are added */
void draw_shown_0609B23A(Flyer *t)
{
    long *move;
    long parts, places, depths;
    short a[3];
    Matrix *m;

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    if (t->at[1] <= 0x800) t->at[1] = 0x800;
    if (t->shape) {
        push_matrix();
        translate_top(t->at);
        rotate_top_y(a[1]);
        rotate_top_x(a[0]);
        rotate_top_z(a[2]);
        m = top_matrix;
        t->drawn_at[0] = (*m)[9];
        t->drawn_at[1] = (*m)[10];
        t->drawn_at[2] = (*m)[11];
        move = t->move;
        parts = 0;
        places = 0;
        depths = t->depths;
        draw_0602374C(t->shape, &move, t->now, &parts, &places, &depths);
        pop_matrix();
    }
}

void break_0609B33C(Flyer *t)
{
    Puff *p;

    PUFF(Puff, p, step_060914BA)
    PLAY(16, 127)
    ram_06082940->gone++;
    t->routine = 0;
}

void swing_0609B396(Flyer *t)
{
    *(long *)&t->unknown_102[22] = SINES[t->own[0] & 4095] * 768 >> 16;
    t->own[0] += 341;
}

void nothing_0609B3E8(Flyer *t)
{
}
