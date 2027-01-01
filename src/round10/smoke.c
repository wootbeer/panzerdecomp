/* 06099590: puffs of smoke, spray and light of the last episode */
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
extern Moment ram_0609EF70[], ram_0609F060[], ram_0609F0F4[], ram_0609F180[], ram_0609F248[], ram_0609F370[], ram_0609F474[], ram_0609F518[], ram_0609F6B8[], ram_0609F7D0[];
extern unsigned short ram_0609F410[];
extern long ram_0609F560[16][3];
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
extern long ram_06046154[12];
void translate(long *v, long *m);
void translate_by(long x, long y, long z, long *m);
void rotate_x(int a, long *m);
void rotate_y(int a, long *m);
void transform_0601F2BC(long *v, long *to, Matrix *m);
void add_06099708(void *t, long *at, long *speed);
void step_06099A30(Puff *t);
void step_06099AA8(Puff *t);
void step_06099B68(Behind *t);
void step_06099C2C(Behind *t);

#define START_PUFF(list, n, mode_, colour_) ( \
    p->moving.moments = list, \
    p->moving.count = n, \
    p->moving.left = list->time, \
    p->moving.now = 0, \
    p->moving.mode = mode_, \
    p->moving.colour = colour_, \
    p->moving.unknown_01 = 0)

void add_06099590(Task *t, long *at, long *speed)
{
    Puff *p = (Puff *)add_task(t, step_06099A30);

    START_PUFF(ram_0609EF70, 15, 136, 0xf1e4);
    transform_0601F224(at,
        p->at, ram_0607FCE0);
    p->speed[0] = speed[0] >> 2;
    p->speed[1] = speed[1] >> 2;
    p->speed[2] = speed[2] >> 2;
    p->nearer = -2560;
}

/* where something was hit */
void add_06099620(Task *t, long *at)
{
    Puff *p = (Puff *)add_task(t, step_06099A30);

    START_PUFF(ram_0609F060, 12, 136, 0xf1ec);
    transform_0601F224(at,
        p->at, ram_0607FCE0);
    p->nearer = -2560;
}

void add_06099694(Task *t, long *at)
{
    Puff *p = (Puff *)add_task(t, step_06099A30);

    START_PUFF(ram_0609F0F4, 5, 136, 0xf1f0);
    transform_0601F224(at,
        p->at, ram_0607FCE0);
    p->nearer = -2560;
}

void add_06099708(void *t, long *at, long *speed)
{
    Puff *p = (Puff *)add_task(t, step_06099AA8);

    START_PUFF(ram_0609F180, 10, 136, 0xf560);
    if (speed) {
        p->speed[0] = speed[0];
        p->speed[1] = speed[1];
        p->speed[2] = speed[2];
    }
    p->at[0] = at[0];
    p->at[1] = at[1];
    p->at[2] = at[2];
    p->nearer = 0;
}

void add_06099784(Task *t, long *at)
{
    Puff *p = (Puff *)add_task(t, step_06099AA8);

    START_PUFF(ram_0609F248, 12, 136, 0xf1d4);
    p->at[0] = at[0];
    p->at[1] = at[1];
    p->at[2] = at[2];
    p->nearer = 0;
}

void add_060997E8(Task *t, long which)
{
    Puff *p = (Puff *)add_task(t, step_06099B68);

    START_PUFF(ram_0609F370, 20, 139, ram_0609F410[which]);
    p->nearer = -2560;
}

void add_0609984C(void *t, long *at, long *speed)
{
    Puff *p = (Puff *)add_task(t, step_06099AA8);

    START_PUFF(ram_0609F474, 9, 136, 0xf1e8);
    p->at[0] = at[0];
    p->at[1] = at[1];
    p->at[2] = at[2];
    if (speed) {
        p->speed[0] = speed[0];
        p->speed[1] = speed[1];
        p->speed[2] = speed[2];
    }
    p->nearer = 0;
}

/* sixteen in a ring around something large that falls on the water */
void add_060998C8(Large *t, long speed)
{
    int i = 0;

    do {
        Puff *p = (Puff *)add_task(t, step_06099AA8);

        START_PUFF(ram_0609F518, 9, 136, 0xf1e8);
        p->at[0] = t->at[0];
        p->at[1] = 0;
        p->at[2] = t->at[2] - 9785;
        p->speed[0] = ram_0609F560[i][0] * speed;
        p->speed[1] = ram_0609F560[i][1] * speed;
        p->speed[2] = ram_0609F560[i][2] * speed;
        p->nearer = 0;
    } while (++i < 16);
}

void add_06099988(Task *t, long *at)
{
    Puff *p = (Puff *)add_task(t, step_06099AA8);

    START_PUFF(ram_0609F6B8, 15, 136, 0xf1e8);
    p->at[0] = at[0];
    p->at[1] = at[1];
    p->at[2] = at[2];
    p->nearer = 0;
}

void add_060999D8(Task *t)
{
    Puff *p = (Puff *)add_task(t, step_06099C2C);

    START_PUFF(ram_0609F7D0, 16, 136, 0xf57c);
}

void step_06099A30(Puff *t)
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
void step_06099AA8(Puff *t)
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

/* it stays behind whoever left it */
void step_06099B68(Behind *t)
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

/* 24 of them around it */
void step_06099C2C(Behind *t)
{
    Motion *f = (Motion *)t->at;
    Moving *m = &t->moving;
    int i;

    switch (t->step) {
    case 0:
        t->time[0] = 0;
        t->step++;
    case 1:
        i = 0;
        do {
            Swing *w = &((Swing *)0x2b4b58)[i];

            f->at[0] = w->by[0][t->time[0]] + t->parent->at[0],
            f->at[1] = w->by[1][t->time[0]] + t->parent->at[1],
            f->at[2] = w->by[2][t->time[0]] + t->parent->at[2];
            push_matrix();
            translate_top(f->at);
            draw_moving(m);
            next_picture(m);
            pop_matrix();
        } while (++i < 24);
        if (++t->time[0] >= 60) t->routine = 0;
    }
}
