/* 06093770: four that come up over the water and dive, and one that goes over it */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { char unknown_00[32]; long at[3]; } Leader;
typedef struct {
    ENEMY_AT
    short life, can_be_shot;            /* 14E */
    short unknown_152;
    Body body;                          /* 154 */
} Diver;
typedef struct { TASK Task *parent; long unknown_14, at[3]; } Puff;
typedef struct { TASK Task *parent; void *list; } Runner;
extern long ram_060B065C[4][3], *ram_060B068C[4][3], *ram_060B06EC[3];
extern short *ram_060B06BC[4][3], *ram_060B06F8[3];
extern struct { void *list; } ram_060B0704[4];
extern long ram_060B0D38[];
void step_06090F48(Task *t);
void run_06015C98(Task *t);
void add_06092AAC(Task *t, long *at);
void aim_06015100(long *from, long *to, long *by);

void start_06093770(Diver *t)
{
    long *p = ((Leader *)t->parent)->at;
    int i = t->time;

    t->old_at[0] = ram_060B065C[i][0] + p[0];
    t->old_at[1] = ram_060B065C[i][1];
    t->old_at[2] = ram_060B065C[i][2] + p[2];
    t->speed[0] = 0;
    t->speed[1] = 0;
    t->speed[2] = 0;
    ((long *)t->unknown_9c)[0] = 0;
    ((long *)t->unknown_9c)[1] = 0;
    ((long *)t->unknown_9c)[2] = 0;
}

#define DRAW_DIVER { \
    long *move; \
    long parts, places, depths; \
    Matrix *m; \
    push_matrix(); \
    translate_top(t->at); \
    rotate_top_x(t->angle[0]); \
    rotate_top_y(t->angle[1]); \
    rotate_top_z(t->angle[2]); \
    m = top_matrix; \
    t->drawn_at[0] = (*m)[9]; \
    t->drawn_at[1] = (*m)[10]; \
    t->drawn_at[2] = (*m)[11]; \
    move = t->move; \
    parts = 0; \
    places = 0; \
    depths = t->depths; \
    draw_0602374C(t->shape, &move, t->now, &parts, &places, &depths); \
    pop_matrix(); }

/* the first part of the way, by a table for each */
void draw_060937CC(Diver *t)
{
    Motion *f = (Motion *)t->old_at;
    int i = t->time;
    int n = t->unknown_1e;

    f->at[2] += ram_0607FB7C[2];
    t->at[0] = f->at[0] + ram_060B068C[i][0][n];
    t->at[1] = f->at[1] + ram_060B068C[i][1][n];
    t->at[2] = f->at[2] + ram_060B068C[i][2][n];
    t->angle[0] = ram_060B06BC[i][0][n];
    t->angle[1] = ram_060B06BC[i][1][n];
    t->angle[2] = ram_060B06BC[i][2][n];
    DRAW_DIVER
}

void keep_place_0609390C(Diver *t)
{
    Motion *f = (Motion *)t->old_at;

    f->at[0] = t->at[0];
    f->at[1] = t->at[1];
    f->at[2] = t->at[2];
}

/* the second, the same for all */
void draw_06093926(Diver *t)
{
    Motion *f = (Motion *)t->old_at;
    int n = t->unknown_1e;

    f->at[2] += ram_0607FB7C[2];
    t->at[0] = f->at[0] + ram_060B06EC[0][n];
    t->at[1] = f->at[1] + ram_060B06EC[1][n];
    t->at[2] = f->at[2] + ram_060B06EC[2][n];
    t->angle[0] = ram_060B06F8[0][n];
    t->angle[1] = ram_060B06F8[1][n];
    t->angle[2] = ram_060B06F8[2][n];
    DRAW_DIVER
}

void aim_06093A48(Diver *t)
{
    Motion *f = (Motion *)t->old_at;

    f->at[0] = t->at[0];
    f->at[1] = t->at[1];
    f->at[2] = t->at[2];
    f->unknown_18 = 1280;
    aim_06015100(f->at, ram_0607FB70, ram_0607FB7C);
}

/* the last: straight at the dragon */
void draw_06093A80(Diver *t)
{
    Motion *f = (Motion *)t->old_at;

    ADD(f->at, f->speed)
    t->at[0] = f->at[0];
    t->at[1] = f->at[1];
    t->at[2] = f->at[2];
    DRAW_DIVER
}

void dive_06093B60(Diver *t)
{
    if (t->old_at[1] < 0) {
        add_06092AAC((Task *)t, t->old_at);
        GO_ON(t, t->done++)
    }
    if (t->unknown_1e > 60) t->speed[1] = -1280;
}

void init_06093BB4(Diver *t)
{
    int n;

    t->angle[0] = 0;
    t->angle[1] = 0;
    t->angle[2] = 0;
    t->shape = (void *)0x295cac;
    t->move = (long *)0x295dc8;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = 0;
    t->life = 0;
    t->can_be_shot = 1;
    t->body.place.group = 2;
    n = add_child(0, &t->body);
}

#define DIVER_CAN_HIT(power) { \
    Body *b; \
    add_to_layer(&t->body, t->drawn_at); \
    b = &t->body; \
    b->place.c = 4; \
    b->place.d = power; \
    if (t->from) { \
        b->place.at[0] = t->from[0]; \
        b->place.at[1] = t->from[1]; \
        b->place.at[2] = t->from[2]; \
    } else { \
        b->place.at[0] = 0; \
        b->place.at[1] = 0; \
        b->place.at[2] = 0; \
    } \
    t->body.is_hit = 0; \
    t->body.tests = 1; \
    set_sphere(&t->body, t->drawn_at, 1280); }

void step_06093C20(Diver *t)
{
    DIVER_CAN_HIT(10)
    add_target(t, t->drawn_at, &t->can_be_shot, 0, t->drawn_at);
}

void next_06093CC0(Diver *t)
{
    if (++t->now > 19) t->now = 0;
}

void hit_06093CDA(Diver *t)
{
    Puff *b;

    if (t->body.is_hit != 0) {
        if (t->body.hit.group == 0) goto end;
        b = (Puff *)add_task(t, step_06090F48);
        b->at[0] = t->at[0];
        b->at[1] = t->at[1];
        b->at[2] = t->at[2];
        PLAY(18, 127)
        t->routine = 0;
    }
end: ;
}

/* the four of them */
void add_06093D5C(Task *t)
{
    int i;

    for (i = 0; i < 4; i++) {
        Runner *p = (Runner *)add_task(t, run_06015C98);

        p->list = ram_060B0704[i].list;
    }
}

void init_06093DB0(Diver *t)
{
    int n;

    t->move = ram_060B0D38;
    t->unknown_144 = 0;
    t->now = 0;
    t->unknown_146 = 30;
    t->depths = 0;
    t->life = 1;
    t->can_be_shot = 1;
    t->body.place.group = 2;
    n = add_child(0, &t->body);
    if (t->time == 0) PLAY(16, 127)
}

#pragma inline(can_hit)
static void can_hit(Diver *t, int how, int power)
{
    Body *b;

    add_to_layer(&t->body, t->drawn_at);
    b = &t->body;
    b->place.c = how;
    b->place.d = power;
    if (t->from) {
        b->place.at[0] = t->from[0];
        b->place.at[1] = t->from[1];
        b->place.at[2] = t->from[2];
    } else {
        b->place.at[0] = 0;
        b->place.at[1] = 0;
        b->place.at[2] = 0;
    }
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_sphere(&t->body, t->drawn_at, 1280);
}

void step_06093E2A(Diver *t)
{
    can_hit(t, 4, 32);
}

void hit_06093EB2(Diver *t)
{
    if (t->body.is_hit != 0) ;
}
