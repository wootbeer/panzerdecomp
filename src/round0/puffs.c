/* 0609036C: the smoke and the explosion of what is shot down in the training course: moving pictures */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct {
    TASK
    Task *parent;
    long at[3], speed[3];               /* 14 */
    char unknown_2c[32];
    Moving moving;                      /* 4C */
} Puff;
extern Moment ram_0609AA98[], ram_0609ABA4[];

void step_0609036C(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        at[3] = 0;
        at[4] = 0;
        at[5] = ram_0607FB7C[2] >> 1;
        p = ram_0609AA98;
        START_MOVING(m, 16, 136, 0xf0e4)
        t->step++;
    case 1:
        at[0] += at[3];
        at[1] += at[4];
        at[2] += at[5];
        push_matrix();
        translate_top(at);
        draw_moving(m);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}

void step_06090410(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_0609ABA4;
        START_MOVING(m, 14, 136, 0xf40c)
        t->step++;
    case 1:
        at[0] += at[3];
        at[1] += at[4];
        at[2] += at[5];
        push_matrix();
        translate_top(at);
        draw_moving(m);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}
