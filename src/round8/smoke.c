/* 06093062: smoke, and the spray of what flies low */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct {
    TASK
    Task *parent;
    long at[3], speed[3];               /* 14 */
    long unknown_2c[8];
    Moving moving;                      /* 4C */
    long unknown_60[3], nearer;         /* 60 */
} Puff;
typedef struct { ENEMY_AT } Large;
typedef struct { ENEMY_AT } Enemy;
typedef struct {
    TASK
    Enemy *parent;
    long at[3], speed[3];               /* 14 */
    long unknown_2c[8];
    Moving moving;                      /* 4C */
    long unknown_60[3], nearer;         /* 60 */
    short time[1];                      /* 70 */
} Behind;
typedef struct { long *by[3]; short *turn[3]; } Swing;
#define START_PUFF(list, n, mode_, colour_) ( \
    p->moving.moments = list, \
    p->moving.count = n, \
    p->moving.left = list->time, \
    p->moving.now = 0, \
    p->moving.mode = mode_, \
    p->moving.colour = colour_, \
    p->moving.unknown_01 = 0)
extern long ram_06046154[12];
void rotate_x(int a, long *m);
void rotate_y(int a, long *m);
void step_06093062(Behind *t);
void step_0609312C(Puff *t);
void step_060931DA(Puff *t);
void translate(long *v, long *m);
void translate_by(long x, long y, long z, long *m);

/* it stays behind whoever left it */
void step_06093062(Behind *t)
{
    long m[12];
    Motion *f = (Motion *)t->at;
    Moving *moving = &t->moving;

    switch (t->step) {
    case 0:
        t->step++;
    case 1:
        copy_matrix(ram_06046154, m);
        translate(t->parent->at, m);
        rotate_y(t->parent->angle[1], m);
        rotate_x(t->parent->angle[0], m);
        translate_by(0, -294, 870, m);
        f->at[0] = (*(Matrix *)m)[9];
        f->at[1] = (*(Matrix *)m)[10];
        f->at[2] = (*(Matrix *)m)[11];
        push_matrix();
        translate_top(f->at);
        draw_moving_nearer(moving, t->nearer);
        if (next_picture(moving) & 1) t->routine = 0;
        pop_matrix();
        break;
    }
}

void step_0609312C(Puff *t)
{
    Motion *f = (Motion *)t->at;
    Moving *m = &t->moving;

    switch (t->step) {
    case 0:
        t->step++;
    case 1:
        ADD(f->at, f->speed)
        push_matrix();
        translate_top(f->at);
        draw_moving_nearer(m, t->nearer);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
        break;
    }
}

/* the same, and it fades */
void step_060931DA(Puff *t)
{
    Motion *f = (Motion *)t->at;
    Moving *m = &t->moving;

    switch (t->step) {
    case 0:
        t->step++;
    case 1:
        if (m->now >= m->count - 2) m->mode |= 0x100;
        else if (m->now >= m->count - 4) m->mode |= 3;
        ADD(f->at, f->speed)
        push_matrix();
        translate_top(f->at);
        draw_moving_nearer(m, t->nearer);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
        break;
    }
}

void flap_06093298(Large *t)
{
    if (t->now == 0) PLAY(27, 127)
}
