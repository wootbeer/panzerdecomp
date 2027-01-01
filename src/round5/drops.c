/* 060AC700: something that comes down into the water, and what lets six shots go, one every sixth picture */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "drawn.h"
typedef struct { TASK Task *parent; long unknown_14[2], at[3], speed[3], unknown_34[12], pace, unknown_68[33], unknown_ec, unknown_f0; } Shot;
typedef struct { long at[3], speed[3]; } Flight;
typedef struct { TASK Task *parent; Flight flight; } Smoke;
typedef struct { TASK Task *parent; long at[3]; } Puff;
typedef struct { TASK Task *parent; Flight flight; char unknown_2c[32]; short angle[3]; char unknown_52[150]; long age; short now; } Falling;
typedef struct { TASK Task *parent; char unknown_14[232]; short wait; } Gunner;
typedef struct { TASK Task *parent; Flight flight; long unknown_2c[8], from[3], path[6]; long unknown_70[2]; Body body; long age; } Bomb;
typedef struct { TASK Task *parent; long shape, unknown_18, at[3], speed[3]; } Left;
extern long ram_06046154[], ram_060C2A1C[6][3];
void step_0609BE30(Smoke *t);
void step_0609C00E(Puff *t);
void step_0609C3D6(Puff *t);
void step_060AD304(Bomb *t);
void step_0601BCC8(Left *t);
void transform_0601F2BC(long *v, long *to, Matrix *m);
extern long ram_0607FB84[], ram_060C2A64[8];
long *set_matrix(const long *m);
#define STOP_PLAYING(n) { \
    Sound *s = &sounds[first_sound--]; \
    s->what = n; \
    s->side = 2; \
    s->volume = 0; \
    sounds[first_sound].what = -1; \
}

void step_060AC700(Falling *t)
{
    Flight *f = &t->flight;

    switch (t->step) {
    case 0: {
        Smoke *p;

        f->speed[1] = -f->at[1] / 200;
        t->step++;
        t->age = 0;
        p = (Smoke *)add_task(t, step_0609BE30);
        COPY(p->flight.at, f->at)
        COPY(p->flight.speed, f->speed)
        PLAY(19, 127)
    }
    case 1:
        ADD(f->at, f->speed)
        if (++t->age >= 6) {
            Puff *p = (Puff *)add_task(t, step_0609C00E);
            COPY(p->at, f->at)
            t->age = 0;
        }
        if (f->at[1] <= 0) {
            Puff *p = (Puff *)add_task(t, step_0609C3D6);
            p->at[0] = f->at[0];
            p->at[1] = 0;
            p->at[2] = f->at[2];
            PLAY(20, 127)
            t->routine = 0;
            STOP_PLAYING(16)
        }
        break;
    }
    push_matrix();
    translate_top(f->at);
    rotate_top_y(t->angle[1]);
    {
        long *move = (long *)0x2a10a4;
        long parts = 0, places = 0, depths = 0;

        draw_0602374C((void *)0x2a0858, &move, t->now, &parts, &places, &depths);
    }
    pop_matrix();
    show_on_radar(f->at, 374);
    if (++t->now >= 30) t->now = 0;
}

void send_060AD216(Gunner *t, long *from);
#define NEXT(n) \
        t->wait = 6; \
        send_060AD216(t, ram_060C2A1C[n]); \
        t->step++; \

#define WAIT \
        if (--t->wait == 0) t->step++; \
        break;

void step_060AD0BA(Gunner *t)
{
    {
        Task *p = t->parent;

        if (p->routine == 0) {
            t->routine = 0;
            return;
        }
    }
    switch (t->step) {
    case 0:
        NEXT(5)
    case 1:
        WAIT
    case 2:
        NEXT(4)
    case 3:
        WAIT
    case 4:
        NEXT(3)
    case 5:
        WAIT
    case 6:
        NEXT(2)
    case 7:
        WAIT
    case 8:
        NEXT(1)
    case 9:
        WAIT
    case 10:
        send_060AD216(t, ram_060C2A1C[0]);
        t->routine = 0;
        break;
    }
}

void send_060AD216(Gunner *t, long *from)
{
    Falling *p = (Falling *)t->parent;
    long at[3];
    long *m;
    Bomb *b;

    PLAY(17, 127)
    push_matrix();
    m = set_matrix(ram_06046154);
    translate_top(p->flight.at);
    rotate_top_y(p->angle[1]);
    transform_0601F224(from, at, m);
    b = (Bomb *)add_task(t, step_060AD304);
    b->from[0] = at[0];
    b->from[1] = at[1];
    b->from[2] = at[2];
    b->flight.speed[1] = (ram_0607FB70[1] - at[1]) / 40;
    b->flight.speed[2] = ram_0607FB7C[2] - 224;
    pop_matrix();
}

void step_060AD304(Bomb *t)
{
    Flight *f = &t->flight;
    Matrix *m = top_matrix;
    long seen[3];
    Seen on_screen;

    switch (t->step) {
    case 0:
        t->path[0] = t->from[0];
        t->path[1] = t->from[1];
        t->path[2] = t->from[2];
        t->age = 0;
        t->body.place.group = 2;
        add_child((char)0, &t->body);
        t->step++;
    case 1:
        if (t->age > 200) t->routine = 0;
        if (t->body.is_hit != 0) {
            if (t->body.hit.group == 1) {
                Left *p = (Left *)add_task(t, step_0601BCC8);

                p->shape = 0x233ff8;
                p->at[0] = t->path[3];
                p->at[1] = t->path[4];
                p->at[2] = t->path[5];
                p->speed[0] = f->speed[0];
                p->speed[1] = f->speed[1];
                p->speed[2] = f->speed[2];
            }
            t->routine = 0;
        }
        if (t->path[1] <= 0) t->routine = 0;
        if ((t->path[2] - ram_0607FB70[2]) * (f->speed[2] - ram_0607FB84[0]) > 0) t->age += 5;
        t->path[3] = t->path[0] + f->speed[0];
        t->path[4] = t->path[1] + f->speed[1];
        t->path[5] = t->path[2] + f->speed[2];
        t->path[0] = t->path[3];
        t->path[1] = t->path[4];
        t->path[2] = t->path[5];
        transform_0601F2BC(t->path + 3, seen, m);
        if (t->routine) {
            add_to_layer(&t->body, seen);
            HARMS(&t->body, 0, 17, f->speed)
            t->body.is_hit = 0;
            t->body.tests = 1;
            set_sphere(&t->body, seen, 512);
        }
        if (see_point(seen, &on_screen)) {
            DRAW_AT(seen, on_screen, ram_060C2A64[t->age & 7], 0x670, 512)
        }
        t->age++;
        break;
    }
}
