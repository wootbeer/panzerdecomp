/* 0609262C: what breaks on the large flyer one after the other while it falls */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "carrier.h"
typedef struct { short time, unknown_02; void *routine; long at[3], far; } Break;
typedef struct { TASK Carrier *carrier; long unknown_14[8], at[3], time; short now; } Breaks;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[17], far; } Near;
typedef struct { TASK Task *parent; long at[3]; } Smoke;
extern char ram_060B5C1C[];             /* Breaks: when, what, where and how far off */
#define BREAK(n) ((Break *)(ram_060B5C1C + (short)((n) * 24)))
void step_06092C7A(Near *t);
void step_0609C00E(Smoke *t);

void step_0609262C(Breaks *t)
{
    Carrier *c = t->carrier;

    if (c->routine == 0) t->routine = 0;
    switch (t->step) {
    case 0:
        t->time = 0;
        t->now = 1;
        t->step++;
    case 1:
        push_matrix();
        translate_top(c->at);
        rotate_top_z(c->turns[2]);
        rotate_top_y(c->turns[1]);
        rotate_top_x(c->turns[0]);
        translate_top(BREAK((short)(t->now - 1))->at);
        {
            Matrix *m = top_matrix;

            t->at[0] = (*m)[9];
            t->at[1] = (*m)[10];
            t->at[2] = (*m)[11];
        }
        pop_matrix();
        if (++t->time == BREAK(t->now)->time) {
            Near *p = (Near *)add_task(t, step_06092C7A);
            Smoke *s;

            p->far = BREAK(t->now)->far;
            transform_0601F224(t->at, p->at, ram_0607FCE0);
            add_task(t, BREAK(t->now)->routine);
            s = (Smoke *)add_task(t, step_0609C00E);
            s->at[0] = c->at[0];
            s->at[1] = 5120;
            s->at[2] = c->at[2];
            if (BREAK(++t->now)->time == -1) t->routine = 0;
        }
        break;
    }
}
