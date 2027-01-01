/* 06091E2E: puffs that stay with what they belong to */
#include "task.h"
#include "enemy.h"
typedef struct { TASK Task *parent; Moving moving; long unknown_28[3], at[3]; } Along;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[8]; Moving moving; } Puff;
int draw_moving_at(Moving *m, long *at);
typedef struct { TASK Task *parent; Moving moving; long unknown_28[3], *from; } With;
extern Moment ram_060B85E4[], ram_060B8654[];
extern short ram_060B8694[];

typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[8]; Moving moving; long unknown_60[3], kind; } Kinds;
extern Moment ram_060B843C[], ram_060B84BC[], ram_060B853C[];
#define BEGIN(list) \
    p = list; \
    m->moments = p; \
    m->count = 16; \
    m->left = p->time; \
    m->now = 0;

/* one of three, as its kind says */
void step_06091D52(Kinds *t)
{
    Moving *m = &t->moving;
    Moment *p;
    long unused[3];

    switch (t->step) {
    case 0:
        switch (t->kind) {
        case 0:
            BEGIN(ram_060B843C)
            break;
        case 1:
            BEGIN(ram_060B84BC)
            break;
        case 2:
            BEGIN(ram_060B853C)
            break;
        default:
            break;
        }
        m->mode = 136;
        m->colour = 0xf038;
        m->unknown_01 = 0;
        t->step++;
    case 1:
        t->at[0] += t->speed[0];
        t->at[1] += t->speed[1];
        t->at[2] += t->speed[2];
        push_matrix();
        translate_top(t->at);
        draw_moving(m);
        pop_matrix();
        if (next_picture(m) & 1) t->routine = 0;
    }
}

void step_06091E2E(Along *t)
{
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060B85E4;
        START_MOVING(m, 4, 136, 0xf130)
        t->step++;
    case 1:
        {
            long at[3];

            at[0] = t->at[0];
            at[1] = t->at[1];
            at[2] = t->at[2] - 768;
            draw_moving_at(m, at);
        }
        if (next_picture(m) & 1) t->routine = 0;
    }
}

void step_06091EC6(With *t)
{
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060B8654;
        START_MOVING(m, 8, 136, 0xf03c)
        t->step++;
    case 1:
        if (t->parent->routine) {
            long at[3];

            at[0] = t->from[0];
            at[1] = t->from[1];
            at[2] = t->from[2] - 1280;
            draw_moving_at(m, at);
            if (next_picture(m) & 1) t->routine = 0;
        } else {
            t->routine = 0;
        }
    }
}

short get_06091F76(char n)
{
    return ram_060B8694[n - 1];
}

extern Moment ram_060B8754[];
extern short ram_060B87D4[];
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[4], pull[3], unknown_48; Moving moving; long unknown_60[3]; short now; } Falls;

/* under the boss, on the ground */
typedef struct { TASK struct Under *parent; Moving moving; } Below;
typedef struct Under { TaskRoutine routine; char unknown_04[28]; long at[3]; char unknown_2c[374]; short right; char unknown_1a4[8]; char stays; } Under;
extern Moment ram_060B86AC[];
void draw_moving_nearer(Moving *m, long depth);
void step_06091F82(Below *t)
{
    Moving *m = &t->moving;
    Under *from = t->parent;
    Moment *p;
    long at[3];

    if (!from->routine) {
        t->routine = 0;
        return;
    }
    if (from->right <= 0 && from->stays) {
        t->routine = 0;
        return;
    }
    switch (t->step) {
    case 0:
        p = ram_060B86AC;
        START_MOVING(m, 1, 128, 0x1ef0)
        t->step++;
    case 1:
        at[0] = from->at[0];
        at[1] = 0;
        at[2] = from->at[2];
        push_matrix();
        translate_top(at);
        draw_moving_nearer(m, 0x12c00);
        pop_matrix();
    }
}

/* it falls, in other colours at each picture, and is gone under the water */
void step_06092024(Falls *t)
{
    Moving *m = &t->moving;
    Moment *p;
    long unused[3];

    switch (t->step) {
    case 0:
        p = ram_060B8754;
        m->moments = p;
        m->count = 16;
        m->left = p->time;
        m->now = 0;
        m->mode = 136;
        m->unknown_01 = 0;
        t->now = 0;
        t->step++;
    case 1:
        t->speed[0] += t->pull[0];
        t->speed[1] += t->pull[1];
        t->speed[2] += t->pull[2];
        t->at[0] += t->speed[0];
        t->at[1] += t->speed[1];
        t->at[2] += t->speed[2];
        if (t->at[1] < 0) {
            t->routine = 0;
            break;
        }
        m->colour = ram_060B87D4[t->now];
        push_matrix();
        translate_top(t->at);
        draw_moving(m);
        pop_matrix();
        next_picture(m);
        t->now = (t->now + 1) & 15;
        break;
    }
}
