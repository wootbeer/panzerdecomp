/* 06096464: three parts of the large one, torn off: each falls with a trail, and is gone after 200 turns */
#include "foe.h"
typedef struct { long at[3], speed[3], unknown_18[4], pull[3]; } Fall;
typedef struct {
    TASK
    Task *parent;
    Fall motion;                        /* 14 */
    long unknown_48;
    short angle[3];                     /* 4C */
    short age, wait;                    /* 52 */
} Fragment;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[8]; Moving moving; } Puff;
void step_06097352(Puff *t), step_060974AA(Puff *t);
void draw_0609EFD8(Task *t), draw_0609F002(Task *t), draw_0609F054(Task *t);

#define FALLS(draw) { \
    Fall *m = &t->motion; \
    Puff *p, *q; \
    long at[3]; \
 \
    switch (t->step) { \
    case 0: \
        t->age = 0; \
        t->wait = 0; \
        t->angle[0] = 0; \
        t->angle[1] = 0; \
        t->angle[2] = 0; \
        m->speed[0] = 0; \
        m->speed[1] = ram_0607CF48.speed[1]; \
        m->speed[2] = 0; \
        m->pull[0] = 0; \
        m->pull[1] = -62; \
        m->pull[2] = 0; \
        { Matrix *top = top_matrix; transform_0601F2BC(m->at, at, top); } \
        p = (Puff *)add_task(t, step_06097352); \
        transform_0601F224(at, p->at, ram_0607FD10); \
        PLAY(20, 127) \
        t->step++; \
    case 1: \
        ADD(m->speed, m->pull) \
        ADD(m->at, m->speed) \
        t->angle[0] += 113; \
        t->angle[1] += 227; \
        push_matrix(); \
        translate_top(m->at); \
        rotate_top_y(t->angle[1]); \
        rotate_top_x(t->angle[0]); \
        draw(t->parent); \
        pop_matrix(); \
        if (++t->wait >= 6) { \
            q = (Puff *)add_task(t, step_060974AA); \
            q->at[0] = m->at[0]; \
            q->at[1] = m->at[1]; \
            q->at[2] = m->at[2]; \
            q->speed[0] = 0; \
            q->speed[1] = m->speed[1] + 256; \
            q->speed[2] = 0; \
            t->wait = 0; \
        } \
        if (++t->age >= 200) t->routine = 0; \
    } \
}

void step_06096464(Fragment *t)
{
    FALLS(draw_0609EFD8)
}

void step_06096622(Fragment *t)
{
    FALLS(draw_0609F002)
}

void step_060967E2(Fragment *t)
{
    FALLS(draw_0609F054)
}
