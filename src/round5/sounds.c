/* 060927C0: sounds at their times */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { short at, sound; } Sound_at;
typedef struct { short now, unknown_02[11]; } Turn;
typedef struct { TASK Task *parent; long unknown_14[11], count; short n; } Player;
extern Sound_at ram_060B5DE4[];
extern Turn ram_060B5C1C[];

void step_060927C0(Player *t)
{
    Task *p = t->parent;

    if (!p->routine) t->routine = 0;
    switch (t->step) {
    case 0:
        t->count = 0;
        t->n = 0;
        t->step++;
    case 1:
        if (++t->count == ram_060B5DE4[t->n].at) {
            if (ram_060B5DE4[t->n].sound >= 0) PLAY(ram_060B5DE4[t->n].sound, 127);
            if (ram_060B5C1C[t->n = t->n + 1].now == -1) t->routine = 0;
        }
        break;
    }
}
