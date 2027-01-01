/* 060928F2: a picture on what was hit, which goes with it */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "drawn.h"
typedef struct Sight { TASK struct Sight *parent; long unknown_14[8], at[3], unknown_40; short unknown_44, now; } Sight;
extern long ram_060B5EFC[];

void step_060928F2(Sight *t)
{
    Sight *p = t->parent;
    Seen seen;

    switch (t->step) {
    case 0:
        t->now = -1;
        t->step++;
    case 1:
        if (++t->now < 16U) {
            t->at[0] = p->at[0];
            t->at[1] = p->at[1];
            t->at[2] = p->at[2];
            if (see_point(t->at, &seen)) {
                DRAW_AT(t->at, seen, ram_060B5EFC[t->now], 0x6b0, 0x1800)
            }
        } else {
            t->routine = 0;
            break;
        }
    }
}
