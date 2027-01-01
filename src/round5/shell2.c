/* 06097EC0: a thing that flies on, a picture going round on it, until it is hit or behind */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "drawn.h"
typedef struct { long at[3], speed[3]; } Flight;
typedef struct { TASK Task *parent; long shape, unknown_18, at[3], speed[3]; } Left;
typedef struct {
    TASK
    Task *parent;
    Flight flight;                      /* 14 */
    long unknown_2c[8];
    long place[6], from[3];             /* 4C: where it is, and where next */
    long unknown_70[2], age;            /* 70 */
    Body body;                          /* 7C */
} Shell;
extern long ram_060B6FB4[], ram_0607FB84[];
void step_0601BCC8(Task *t);

void step_06097EC0(Shell *t)
{
    Flight *f = &t->flight;
    long *m = *top_matrix;
    long at[3];
    Seen seen;

    switch (t->step) {
    case 0:
        t->place[0] = t->from[0];
        t->place[1] = t->from[1];
        t->place[2] = t->from[2];
        t->age = 0;
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->step++;
    case 1:
        if (t->age > 200) t->routine = 0;
        if (t->body.is_hit != 0) {
            if (t->body.hit.group == 1) {
                Left *p = (Left *)add_task(t, step_0601BCC8);

                p->shape = 0x233ff8;
                p->at[0] = t->place[3];
                p->at[1] = t->place[4];
                p->at[2] = t->place[5];
                p->speed[0] = f->speed[0];
                p->speed[1] = f->speed[1];
                p->speed[2] = f->speed[2];
            }
            t->routine = 0;
        }
        if (t->place[1] <= 0) t->routine = 0;
        if ((t->place[2] - ram_0607FB70[2]) * (f->speed[2] - ram_0607FB84[0]) > 0) t->age += 5;
        t->place[3] = t->place[0] + f->speed[0];
        t->place[4] = t->place[1] + f->speed[1];
        t->place[5] = t->place[2] + f->speed[2];
        t->place[0] = t->place[3];
        t->place[1] = t->place[4];
        t->place[2] = t->place[5];
        transform_0601F2BC(&t->place[3], at, m);
        if (t->routine) {
            add_to_layer(&t->body, at);
            HARMS(&t->body, 2, 17, f->speed)
            t->body.is_hit = 0;
            t->body.tests = 1;
            set_sphere(&t->body, at, 0x200);
        }
        if (see_point(at, &seen)) {
            DRAW_AT(at, seen, ram_060B6FB4[t->age & 7], 0x670, 0x400)
        }
        t->age++;
        break;
    }
}
