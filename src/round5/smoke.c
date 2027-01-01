/* 0609BE30: the smoke and the explosion of what is shot down: moving pictures, and sparks that fly apart */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { TASK Task *parent; Moving moving; long unknown_28[3], at[3]; } Along;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[8]; Moving moving; } Puff;
int draw_moving_at(Moving *m, long *at);
typedef struct { TASK Task *parent; long at[3], unknown_20[11], wait; } Blast;
typedef struct { short xa, ya, width, height; unsigned short picture; } Shape;
typedef struct { long *x, *y, *z, unknown_0c; } Part;
typedef struct {
    TASK
    Task *parent;
    long at[3];                         /* 14 */
    char unknown_20[84];
    signed char now, wait;              /* 74 */
    short time, colour;                 /* 76 */
    char is_near;                       /* 7A */
} Fire;
typedef struct { TASK Task *parent; long at[3]; short now; } Spark;
extern Moment ram_060BD068[], ram_060BD164[];
extern short ram_060BEBFC[];
extern Part ram_060BEB6C[9];
extern Shape ram_060BEB24[7];
extern char ram_060C1C90[];             /* Shapes, ten bytes each */
int is_in_view(long width, long depth);
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void draw_0601D4E8(Shape *s, unsigned short control, unsigned short mode, unsigned short colour, void *shades);
void step_0609BF66(Puff *t);

void step_0609BE30(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060BD068;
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

/* the explosion, and another behind it */
void step_0609BEC8(Blast *t)
{
    long *at = t->at;
    Puff *p;

    switch (t->step) {
    case 0:
        t->wait = 4;
        p = (Puff *)add_task(t, step_0609BF66);
        p->at[0] = at[0] + 512;
        p->at[1] = at[1] + 512;
        p->at[2] = at[2];
        p->speed[0] = 0;
        p->speed[1] = 0;
        p->speed[2] = ram_0607FB7C[2] >> 1;
        t->step++;
    case 1:
        if ((t->wait = t->wait - 1) <= 0) t->step++;
        break;
    case 2:
        t->routine = 0;
        break;
    }
}

void step_0609BF66(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060BD164;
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

void step_0609C00E(Fire *t)
{
    short i;
    unsigned short mode;
    short control = 4096;
    short depth = -5120;

    switch (t->step) {
    case 0:
        t->wait = 2;
        t->step++;
    case 1:
        if (t->time >= 59) t->routine = 0;
        t->colour = ram_060BEBFC[t->time >> 2];
        mode = 136;
        if (t->time >= 56) mode = 392;
        push_matrix();
        translate_top(t->at);
        translate_top_x(ram_060BEB6C[0].x[t->time]);
        translate_top_y(ram_060BEB6C[0].y[t->time]);
        translate_top_z(ram_060BEB6C[0].z[t->time]);
        t->is_near = (*top_matrix)[11] > 76800 ? 0 : 1;
        if (is_in_view(0, depth)) draw_0601D4E8(&ram_060BEB24[t->now], control, mode, t->colour, 0);
        pop_matrix();
        if (t->is_near) {
            i = 1;
            do {
                push_matrix();
                translate_top(t->at);
                translate_top_x(ram_060BEB6C[i].x[t->time]);
                translate_top_y(ram_060BEB6C[i].y[t->time]);
                translate_top_z(ram_060BEB6C[i].z[t->time]);
                if (is_in_view(0, depth)) draw_0601D4E8(&ram_060BEB24[t->now], control, mode, t->colour, 0);
                pop_matrix();
                i++;
            } while (i < 9);
        }
        if (--t->wait <= 0) {
            if (++t->now >= 7) t->now = 0;
            t->wait = 2;
        }
        t->time++;
        break;
    }
}

void step_0609C448(Spark *t)
{
    push_matrix();
    translate_top(t->at);
    draw_0601D4E8((Shape *)&ram_060C1C90[(char)((char)t->now * 10)], 4096, 136, 0xf430, 0);
    pop_matrix();
    if (++t->now >= 5U) t->routine = 0;
}
