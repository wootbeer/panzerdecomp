/* 06091808: how the third episode's boss comes, and what it throws up */
#include "body.h"
typedef struct { long at[3], speed[3]; } Flight;
typedef struct { TASK Task *parent; long at[3], speed[3]; long unknown_2c[8]; Flight *way; } Flyer;
typedef struct { long by[3]; short wait; } Spot;
typedef struct { TASK Task *parent; long unknown_14[3], speed[3]; long unknown_2c[8]; long *from; long wait; Spot *spots; short left; } Spray;
typedef struct { TASK Task *parent; long at[3], speed[3]; } Puff;
void step_060919A4(Flyer *t);
void step_060919FA(Flyer *t);
void step_06091C24(Spray *t);
void step_06091D52(Puff *t);
void step_06095430(Task *t);
void step_06096EA8(Task *t);
void step_060921C2(Task *t);
void set_06011412(short how, void *a, long b, char *from);
extern Flight *ram_060B7C68[5];
extern char ram_060B7C7C[], ram_060B7C94[];
extern long ram_0607FB78[], ram_0607FB84[], ram_06084BD8;
extern Spot ram_060B7CAC[], ram_060B7D5C[], ram_060B815C[], ram_060B820C[];
#define SHOW_IT(shape) { \
    long *move = 0, parts = 0, places = 0, depths = 0; \
    draw_0602374C((void *)shape, &move, 0, &parts, &places, &depths); \
}

void step_06091808(Boss *t)
{
    switch (t->step) {
    case 0:
        t->wait = 100;
        t->step++;
    case 1:
        if (--t->wait <= 0) t->step++;
        break;
    case 2:
        t->wait = 40;
        set_06011412(5, ram_060B7C7C, 6, 0);
        t->step++;
    case 3:
        if (--t->wait <= 0) t->step++;
        break;
    case 4: {
        int i;

        t->count = 0;
        i = 5;
        while (i--) {
            Flyer *p = (Flyer *)add_task(t, step_060919FA);

            p->way = ram_060B7C68[i];
        }
        set_06011412(5, ram_060B7C94, 6, 0);
        t->step++;
        break;
    }
    case 5:
        if ((t->count = t->count + 1) == 21) {
            Flyer *p = (Flyer *)add_task(t, step_060919A4);

            p->at[0] = 0x1e00;
            p->at[1] = 0;
            p->at[2] = ram_0607FB78[0] - 0x1f400;
            t->step++;
        }
        break;
    case 6:
        if (++t->count >= 183) {
            t->count--;
            t->step++;
        }
        break;
    case 7:
        ram_06082940[0].gone++;
        ram_06084BD8 = 1;
        t->step++;
        break;
    case 8:
        break;
    }
}

void step_060919A4(Flyer *t)
{
    if (!t->parent->routine) t->routine = 0;
    push_matrix();
    translate_top(t->at);
    SHOW_IT(0x281008)
    pop_matrix();
}

void step_060919FA(Flyer *t)
{
    long *at = t->at;

    if (!t->parent->routine) t->routine = 0;
    switch (t->step) {
    case 0:
        at[3] = t->way->speed[0];
        at[4] = t->way->speed[1];
        at[5] = t->way->speed[2] + ram_0607FB84[0];
        at[0] = t->way->at[0] + ram_0607CF48.at[0];
        at[1] = t->way->at[1] + ram_0607CF48.at[1];
        at[2] = t->way->at[2] + ram_0607CF48.at[2];
        t->step++;
        break;
    case 1:
        break;
    }
    at[0] += at[3];
    at[1] += at[4];
    at[2] += at[5];
    push_matrix();
    translate_top(at);
    rotate_top_y(0x800);
    SHOW_IT(0x281474)
    pop_matrix();
    show_on_radar(at, 374);
}

#define THROW(name, place, list, n) \
void name(Boss *t) \
{ \
    Spray *p = (Spray *)add_task(t, step_06091C24); \
 \
    p->from = place; \
    p->speed[0] = t->by[0]; \
    p->speed[1] = t->by[1]; \
    p->speed[2] = t->by[2]; \
    p->spots = list; \
    p->wait = p->spots->wait; \
    p->left = n; \
}
THROW(throw_06091B04, t->from_0, ram_060B7CAC, 11)
THROW(throw_06091B42, t->from_0, ram_060B7D5C, 64)
THROW(throw_06091B94, t->from_1, ram_060B815C, 11)
THROW(throw_06091BD2, t->from_2, ram_060B820C, 5)

void step_06091C24(Spray *t)
{
    long at[3];

    if (!t->parent->routine) {
        t->routine = 0;
        return;
    }
    if (t->left <= 0) {
        t->routine = 0;
        return;
    }
    while (t->wait == 0) {
        Puff *p = (Puff *)add_task(t, step_06091D52);

        at[0] = t->from[0] + t->spots->by[0];
        at[1] = t->from[1] + t->spots->by[1];
        at[2] = t->from[2] + t->spots->by[2] + 1280;
        transform_0601F224(at, p->at, ram_0607FD10);
        p->speed[0] = t->speed[0];
        p->speed[1] = t->speed[1];
        p->speed[2] = t->speed[2];
        if (--t->left <= 0) break;
        t->spots++;
        t->wait = t->spots->wait;
        PLAY(22, 127)
    }
    t->wait--;
}
