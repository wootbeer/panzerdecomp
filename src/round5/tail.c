/* 060904C8: something falls off the large flyer's tail, and what breaks on it one after the other */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { TASK Task *parent; long at[3]; } Piece;
typedef struct { char unknown_00[284]; long at[3]; short turns[3]; } Tail;
extern long ram_060B59AC[], ram_06046154[];
void translate_top_by(long x, long y, long z);
long *set_matrix(long *m);
void step_060905B0(Piece *t);
void step_06091D36(Piece *t);

void add_060904C8(Tail *t, int is_other)
{
    long at[3];
    long *m;
    Piece *p;

    PLAY(23, 127)
    push_matrix();
    m = set_matrix(ram_06046154);
    translate_top_by(t->at[0], t->at[1], t->at[2]);
    rotate_top_y(t->turns[1]);
    rotate_top_x(t->turns[0]);
    transform_0601F224(ram_060B59AC, at, m);
    if (!is_other) p = (Piece *)add_task(t, step_060905B0);
    else p = (Piece *)add_task(t, step_06091D36);
    COPY(p->at, at)
    pop_matrix();
}
