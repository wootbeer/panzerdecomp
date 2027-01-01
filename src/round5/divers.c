/* 0609D0CE-0609D86E: what comes down in front of the dragon, turns, and dives at it */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#define DEPTH (*(long *)((char *)top_matrix + 44))
typedef struct { long at[3], speed[3], more[4], push[3]; } Flight;
typedef struct {
    TASK
    Task *parent;
    long unknown_14, stage, time;       /* 14 */
    Flight flight;                      /* 20 */
    long unknown_54;
    short angle[4];                     /* 58 */
    Body body;                          /* 60 */
    long away;                          /* E0: how far before the dragon: when it passes it is heard */
    short flags;                        /* E4 */
} Diver;
typedef struct { TASK Task *parent; long at[3], speed[3]; } Smoke;
typedef struct { TASK long unknown_10[3], at[3], speed[3]; } Fired;
extern long ram_0607FB84[];
void share_06023408(void *shape, long shade);
int is_in_view(long width, long depth);
long shade_0609C96A(long depth);
void angles_of(long *v, short *to);
void step_0601B678(Smoke *t), break_0601B748(Smoke *t);
void step_0601BFFC(Fired *t);

/* it is heard as it passes the dragon, either way */
#define HEARD(t, f) \
    if (t->away == 0) t->away = ram_0607FB70[2] - f->at[2]; \
    else if (t->away > 0) { \
        t->away = ram_0607FB70[2] - f->at[2]; \
        if (t->away < 0) PLAY(13, 127) \
    } else { \
        t->away = ram_0607FB70[2] - f->at[2]; \
        if (t->away > 0) PLAY(13, 127) \
    }

/* it falls, and is then drawn forward faster and faster */
#define COMES \
    case 0: \
        f->speed[0] = 0; \
        f->speed[1] = -640; \
        f->speed[2] = 0; \
        f->push[0] = 0; \
        f->push[1] = 0; \
        f->push[2] = 19; \
        t->time = 30; \
        t->stage++; \
    case 1: \
        if (--t->time <= 0) t->stage++; \
        ADD(f->speed, f->push) \
        ADD(f->at, f->speed) \
        break;

/* where it is, what it can hit, and how it is drawn */
#pragma inline(part_can_hit)
static void part_can_hit(Body *b, int kind, int power, long *from)
{
    switch (kind) {
    case 0:
        b->place.c = 4;
        break;
    case 1:
        b->place.c = 6;
        break;
    case 2:
        b->place.c = 8;
        break;
    }
    b->place.d = power;
    if (from) {
        b->place.at[0] = from[0];
        b->place.at[1] = from[1];
        b->place.at[2] = from[2];
    } else {
        b->place.at[0] = 0;
        b->place.at[1] = 0;
        b->place.at[2] = 0;
    }
}

#define IS_SHOWN \
    HEARD(t, f) \
    push_matrix(); \
    translate_top(f->at); \
    rotate_top_y(t->angle[1]); \
    rotate_top_x(t->angle[0]); \
    { \
        Matrix *m = top_matrix; \
 \
        seen[0] = (*m)[9]; \
        seen[1] = (*m)[10]; \
        seen[2] = (*m)[11]; \
    } \
    add_to_layer(&t->body, seen); \
    part_can_hit(&t->body, 0, 30, 0); \
    t->body.is_hit = 0; \
    t->body.tests = 1; \
    set_sphere(&t->body, seen, 0x780); \
    add_target(t, f->at, &t->flags, 0, seen); \
    if (is_in_view(*(long *)0x29a680, *(long *)0x29a67c)) { \
        if (DEPTH > 0x3c00) share_06023408((void *)0x29a804, shade_0609C96A(DEPTH)); \
        else share_06023408((void *)0x29a654, shade_0609C96A(DEPTH)); \
    } \
    pop_matrix(); \
    show_on_radar(f->at, 0x176);

void step_0609D0CE(Diver *t)
{
    Flight *f = &t->flight;
    long at[3];
    long *seen = at;

    switch (t->step) {
    case 0:
        t->body.place.group = 2;
        add_child((char)0, &t->body);
        ram_06082940->shown++;
        t->away = 0;
        t->step++;
    case 1:
        if (t->body.is_hit == 0) {
            switch (t->stage) {
            COMES
            case 2:
                f->speed[0] = (ram_0607FB70[0] - f->at[0]) / 40;
                f->speed[1] = (ram_0607FB70[1] - f->at[1]) / 40;
                f->speed[2] = (ram_0607FB70[2] - f->at[2]) / 40;
                angles_of(f->speed, t->angle);
                t->angle[0] -= 0x1c7;
                f->speed[2] += ram_0607FB84[0];
                t->time = 160;
                t->stage++;
            case 3:
                if (--t->time <= 0) t->routine = 0;
                ADD(f->at, f->speed)
                break;
            }
            IS_SHOWN
        } else {
            Smoke *p = (Smoke *)add_task(t, step_0601B678);

            COPY(p->at, f->at)
            p = (Smoke *)add_task(t, break_0601B748);
            COPY(p->at, f->at)
            PLAY(14, 127)
            ram_06082940->gone++;
            t->routine = 0;
        }
        break;
    }
}

/* the same, but it also fires at the dragon as it dives */
void step_0609D480(Diver *t)
{
    Flight *f = &t->flight;
    long at[3];
    long *seen = at;

    switch (t->step) {
    case 0:
        t->body.place.group = 2;
        add_child((char)0, &t->body);
        ram_06082940->shown++;
        t->away = 0;
        t->step++;
    case 1:
        if (t->body.is_hit == 0) {
            switch (t->stage) {
            COMES
            case 2:
                {
                    Fired *p = (Fired *)add_task(t, step_0601BFFC);

                    COPY(p->at, f->at)
                    p->speed[0] = (ram_0607FB70[0] - f->at[0]) / 22;
                    p->speed[1] = (ram_0607FB70[1] - f->at[1]) / 22;
                    p->speed[2] = (ram_0607FB70[2] - f->at[2]) / 22;
                    f->speed[0] = p->speed[0] >> 1;
                    f->speed[1] = p->speed[1] >> 1;
                    f->speed[2] = p->speed[2] >> 1;
                }
                angles_of(f->speed, t->angle);
                t->angle[0] -= 0x1c7;
                f->speed[2] += ram_0607FB84[0];
                t->time = 160;
                t->stage++;
            case 3:
                if (--t->time <= 0) t->routine = 0;
                ADD(f->at, f->speed)
                break;
            }
            IS_SHOWN
        } else {
            Smoke *p = (Smoke *)add_task(t, step_0601B678);

            COPY(p->at, f->at)
            COPY(p->speed, f->speed)
            p = (Smoke *)add_task(t, break_0601B748);
            COPY(p->at, f->at)
            PLAY(14, 127)
            ram_06082940->gone++;
            t->routine = 0;
        }
        break;
    }
}
