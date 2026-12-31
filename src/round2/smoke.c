/* 06092AAC: puffs of smoke, spray and light of the second episode */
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
extern Moment ram_060AF99C[], ram_060AFAF0[], ram_060AFBF0[], ram_060AFCA8[], ram_060AFD3C[], ram_060AFF60[], ram_060AFEC4[], ram_060B0078[], ram_060B01B8[];
extern long ram_060B0238[4][8][3], ram_060B03B8[8][3], ram_060B0418[6][3], ram_060B0460[8][3], ram_060B04C0[8][3], ram_060B0520[8][3], ram_060B0580[3];
typedef struct {
    TASK
    Task *parent;
    long at[3], speed[3];               /* 14 */
    long unknown_2c[8];
    Moving moving;                      /* 4C */
    long unknown_60[4], time;           /* 60 */
    Body body;                          /* 74 */
} Spit;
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
void aim_06015100(long *from, long *to, long *by);
void add_06093048(void *t, long *at, long *speed);
void step_06093458(Puff *t);
void step_060934D0(Puff *t);
void step_06093374(Behind *t);
void step_06093590(Behind *t);
void step_06093160(Spit *t);

#define START_PUFF(list, n, mode_, colour_) ( \
    p->moving.moments = list, \
    p->moving.count = n, \
    p->moving.left = list->time, \
    p->moving.now = 0, \
    p->moving.mode = mode_, \
    p->moving.colour = colour_, \
    p->moving.unknown_01 = 0)

/* what the shots stir up on the water */
void add_06092AAC(Task *t, long *at)
{
    Puff *p = (Puff *)add_task(t, step_06093458);

    START_PUFF(ram_060AF99C, 15, 136, 0xf1b0);
    p->at[0] = at[0];
    p->at[1] = 0;
    p->at[2] = at[2];
    p->speed[0] = 0;
    p->speed[1] = 0;
    p->speed[2] = 0;
    p->nearer = -2560;
}

/* eight in a ring, one of four rings */
void add_06092B1C(Task *t, long *at, long which)
{
    long i;

    which &= 3;
    i = 7;
    do {
        Puff *p = (Puff *)add_task(t, step_06093458);

        START_PUFF(ram_060AF99C, 15, 136, 0xf1b0);
        p->at[0] = at[0] + ram_060B0238[which][i][0],
        p->at[1] = ram_060B0238[which][i][1],
        p->at[2] = at[2] + ram_060B0238[which][i][2];
        p->speed[0] = ram_060B03B8[i][0],
        p->speed[1] = ram_060B03B8[i][1],
        p->speed[2] = ram_060B03B8[i][2];
        p->nearer = -2560;
    } while (--i >= 0);
}

void add_06092C68(Task *t, long *at)
{
    long i;

    i = 7;
    do {
        Puff *p = (Puff *)add_task(t, step_06093458);

        START_PUFF(ram_060AF99C, 15, 136, 0xf1b0);
        p->at[0] = at[0] + ram_060B0418[i][0],
        p->at[1] = ram_060B0418[i][1],
        p->at[2] = at[2] + ram_060B0418[i][2];
        p->speed[0] = ram_060B0460[i][0],
        p->speed[1] = ram_060B0460[i][1],
        p->speed[2] = ram_060B0460[i][2];
        p->nearer = -2560;
    } while (--i >= 0);
}

void add_06092D94(Task *t, long *at)
{
    Puff *p = (Puff *)add_task(t, step_06093458);

    START_PUFF(ram_060AFAF0, 22, 136, 0xf1ac);
    p->at[0] = at[0];
    p->at[1] = 0;
    p->at[2] = at[2];
    p->speed[0] = 0;
    p->speed[1] = 0;
    p->speed[2] = 0;
    p->nearer = -2560;
}

void add_06092E04(Task *t, long *at, long which)
{
    Puff *p;

    which &= 7;
    p = (Puff *)add_task(t, step_06093458);
    START_PUFF(ram_060AFBF0, 8, 136, 0xf1b0);
    p->at[0] = at[0] + ram_060B04C0[which][0];
    p->at[1] = ram_060B04C0[which][1];
    p->at[2] = at[2] + ram_060B04C0[which][2];
    p->speed[0] = ram_060B0520[which][0];
    p->speed[1] = ram_060B0520[which][1];
    p->speed[2] = ram_060B0520[which][2];
    p->nearer = 0;
}

/* where something was hit */
void add_06092EA4(Task *t, long *at, long *speed)
{
    Puff *p = (Puff *)add_task(t, step_060934D0);

    START_PUFF(ram_060AFCA8, 12, 136, 0xf1bc);
    transform_0601F224(at,
        p->at, ram_0607FCE0);
    if (speed) {
        p->speed[0] = -speed[0] >> 2;
        p->speed[1] = -speed[1] >> 2;
        p->speed[2] = -speed[2] >> 2;
    }
    p->nearer = 0;
}

void add_06092F3C(Task *t, long *at, long *speed)
{
    Puff *p = (Puff *)add_task(t, step_06093458);

    START_PUFF(ram_060AFD3C, 5, 136, 0xf1c0);
    transform_0601F224(at,
        p->at, ram_0607FCE0);
    p->speed[0] = -speed[0] >> 2;
    p->speed[1] = -speed[1] >> 2;
    p->speed[2] = -speed[2] >> 2;
    p->nearer = -2560;
}

void shoot_06092FD0(Task *t, long *at)
{
    long to[3];
    Puff *p;

    to[0] = ram_060B0580[0] + ram_0607FB70[0];
    to[1] = ram_060B0580[1] + ram_0607FB70[1];
    to[2] = ram_060B0580[2] + ram_0607FB70[2];
    p = (Puff *)add_task(t, step_06093160);
    p->at[0] = at[0];
    p->at[1] = at[1];
    p->at[2] = at[2];
    p->unknown_2c[0] = 640;
    aim_06015100(p->at, to, ram_0607FB7C);
}

void add_06093048(void *t, long *at, long *speed)
{
    Puff *p = (Puff *)add_task(t, step_060934D0);

    START_PUFF(ram_060AFF60, 10, 136, 0xf560);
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

void add_060930C4(Task *t)
{
    Puff *p = (Puff *)add_task(t, step_06093374);

    START_PUFF(ram_060B0078, 20, 139, 0xf54c);
    p->nearer = -2560;
}

void add_06093104(Task *t)
{
    Puff *p = (Puff *)add_task(t, step_06093590);

    START_PUFF(ram_060B01B8, 16, 139, 0xf564);
}

void step_06093160(Spit *t)
{
    long seen[3], v[3], unused[2];
    Motion *f = (Motion *)t->at;
    Moving *m = &t->moving;
    Moment *p;
    Matrix *top = top_matrix;

    t->time++;
    switch (t->step) {
    case 0:
        t->body.place.group = 2;
        add_child(0, &t->body);
        p = ram_060AFEC4;
        START_MOVING(m, 7, 139, 0xf1b8)
        t->step++;
    case 1:
        if (t->time > 100) t->routine = 0;
        if (t->body.is_hit != 0) {
            if (t->body.hit.group == 0) {
                t->step = 3;
                goto gone;
            }
            t->step = 2;
            goto hit;
        }
        ADD(f->at, f->speed)
        transform_0601F2BC(f->at, seen, top);
        if (t->routine) {
            Body *b;

            add_to_layer(&t->body, seen);
            b = &t->body;
            b->place.c = 1;
            b->place.d = 10;
            if (f->speed) {
                b->place.at[0] = f->speed[0];
                b->place.at[1] = f->speed[1];
                b->place.at[2] = f->speed[2];
            } else {
                b->place.at[0] = 0;
                b->place.at[1] = 0;
                b->place.at[2] = 0;
            }
            t->body.is_hit = 0;
            t->body.tests = 1;
            set_sphere(&t->body, seen, 512);
        }
        push_matrix();
        translate_top(f->at);
        draw_moving(m);
        next_picture(m);
        pop_matrix();
        break;
    case 2:
    hit:
        p = ram_060AFD3C;
        m->moments = p, m->count = 5, m->left = p->time, m->now = 0, m->colour = 0xf1b8;
        t->step = 4;
        goto shown;
    case 3:
    gone:
        t->routine = 0;
        break;
    case 4:
    shown:
        if (m->now >= m->count - 2) m->mode |= 0x100;
        else if (m->now >= m->count - 4) m->mode |= 3;
        push_matrix();
        translate_top(f->at);
        draw_moving(m);
        pop_matrix();
        if (next_picture(m) == 1) t->routine = 0;
    }
}

/* it stays behind whoever left it */
void step_06093374(Behind *t)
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

void step_06093458(Puff *t)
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
void step_060934D0(Puff *t)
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

/* 24 of them around it */
void step_06093590(Behind *t)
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
            Swing *w = &((Swing *)0x295424)[i];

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
