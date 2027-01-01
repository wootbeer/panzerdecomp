/* 060B159C: two guns of a large one: each shoots so many times, ten pictures apart */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { TASK Task *parent; long unknown_14[2], at[3], unknown_28[15], pace; } Shot;
typedef struct { TASK Task *parent; long unknown_14[17], is_there, is_shooting, wait, left; } Gun;
extern long ram_060C3EC0[], ram_060C3ECC[], ram_0607FD10[];
void step_0601CAFC(Shot *t);
void transform_0601F2BC(long *v, long *to, long *m);

void shoot_060B159C(Gun *t)
{
    long seen[3], at[3];
    long *m = *top_matrix;
    Shot *s;

    if (t->is_there && t->is_shooting && (t->wait = t->wait - 1) <= 0) {
        transform_0601F2BC(ram_060C3EC0, seen, m);
        transform_0601F224(seen, at, ram_0607FD10);
        s = (Shot *)add_task(t, step_0601CAFC);
        s->pace = 512;
        s->at[0] = at[0];
        s->at[1] = at[1];
        s->at[2] = at[2];
        PLAY(17, 127)
        if ((t->left = t->left - 1) > 0) t->wait = 10;
        else t->is_shooting = 0;
    }
}

void shoot_060B166C(Gun *t)
{
    long seen[3], at[3];
    long *m = *top_matrix;
    Shot *s;

    if (t->is_there && t->is_shooting && --t->wait <= 0) {
        transform_0601F2BC(ram_060C3ECC, seen, m);
        transform_0601F224(seen, at, ram_0607FD10);
        s = (Shot *)add_task(t, step_0601CAFC);
        s->pace = 512;
        s->at[0] = at[0];
        s->at[1] = at[1];
        s->at[2] = at[2];
        PLAY(17, 127)
        if (--t->left > 0) t->wait = 10;
        else t->is_shooting = 0;
    }
}
