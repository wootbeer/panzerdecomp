/* 0609721E: puffs: two that stay with what they belong to, two that go along with the dragon, and one that flies */
#include "task.h"
#include "enemy.h"
typedef struct { TASK Task *parent; Moving moving; long unknown_28[3], at[3]; } Along;
typedef struct { TASK Task *parent; long at[3]; Moving moving; } Drifting;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[8]; Moving moving; } Puff;
extern Moment ram_060B2558[], ram_060B25B4[], ram_060B2684[], ram_060B27A4[], ram_060B286C[];
extern short ram_060B28A4[];
int draw_moving_at(Moving *m, long *at);

void step_0609721E(Along *t)
{
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060B2558;
        START_MOVING(m, 4, 136, 0xf130)
        t->step++;
    case 1:
        {
            long at[3];

            at[0] = t->at[0];
            at[1] = t->at[1];
            at[2] = t->at[2] - 768;
            draw_moving_at(m, at);
        }
        if (next_picture(m) & 1) t->routine = 0;
    }
}

void step_060972B6(Along *t)
{
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060B25B4;
        START_MOVING(m, 6, 128, 0x620)
        t->step++;
    case 1:
        {
            long at[3];

            at[0] = t->at[0];
            at[1] = t->at[1];
            at[2] = t->at[2] - 768;
            draw_moving_at(m, at);
        }
        if (next_picture(m) & 1) t->routine = 0;
    }
}

void step_06097352(Drifting *t)
{
    Moving *m = &t->moving;
    Moment *p;
    long unused[3];

    switch (t->step) {
    case 0:
        p = ram_060B2684;
        START_MOVING(m, 16, 136, 0xf0b8)
        t->step++;
    case 1:
        ADD(t->at, ram_0607CF48.speed)
        push_matrix();
        translate_top(t->at);
        draw_moving_nearer(m, -768);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}

void step_06097410(Drifting *t)
{
    Moving *m = &t->moving;
    Moment *p;
    long unused[3];

    switch (t->step) {
    case 0:
        p = ram_060B27A4;
        START_MOVING(m, 16, 136, 0xf0b8)
        t->step++;
    case 1:
        ADD(t->at, ram_0607CF48.speed)
        push_matrix();
        translate_top(t->at);
        draw_moving_nearer(m, -768);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}

void step_060974AA(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060B286C;
        m->moments = p;
        m->count = 7;
        m->left = p->time;
        m->now = 0;
        m->mode = 136;
        m->unknown_01 = 0;
        t->step++;
    case 1:
        at[0] += at[3];
        at[1] += at[4];
        at[2] += at[5];
        m->colour = ram_060B28A4[m->now];
        push_matrix();
        translate_top(at);
        draw_moving(m);
        pop_matrix();
        if (next_picture(m) & 1) t->routine = 0;
    }
}
