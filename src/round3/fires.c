/* 0609C810: three parts that are drawn along their ways; a ball of fire and what it leaves behind, and smoke */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[8]; Moving moving; } Puff;
typedef struct {
    TASK
    Task *parent;
    long at[3], speed[3];               /* 14 */
    char unknown_2c[32];
    Moving moving;                      /* 4C */
    long unknown_60[3], fast, age;      /* 60 */
    Body body;                          /* 74 */
    long turns, lasts;                  /* F4: from when it goes for the dragon, and until when */
} Ball;
typedef struct { TASK Task *parent; void *kind; long unknown_18, at[3], by[3]; } Thrown;
typedef struct { long at[3]; short angle[3], unknown_12; long until; } Thing;
typedef struct { TASK Task *parent; Thing *thing; long until; } Scenery;
extern Moment ram_060B8F84[], ram_060B9034[], ram_060B9B68[];
extern long ram_060B9074[5];            /* how far each shape is for */
extern void *ram_060B9088[5];
extern char ram_060B9AC4[];
void translate_top_by(long x, long y, long z);
void rotate_top_xyz(short *angle);
void share_06023526(void *shape, int colour);
int draw_moving_at(Moving *m, long *at);
void step_0601BCC8(Task *t);
void step_0609CBC4(Puff *t);
#define SHOW_PART(shape, x, y, z, ax, ay) \
    push_matrix(); \
    translate_top_by(((long *)x)[now], ((long *)y)[now], ((long *)z)[now]); \
    rotate_top_y(((short *)ay)[now]); \
    rotate_top_x(((short *)ax)[now]); \
    share_06023526((void *)shape, colour); \
    pop_matrix();

void draw_0609C810(short now, int colour)
{
    SHOW_PART(0x291c88, 0x291dec, 0x291e8c, 0x291f2c, 0x291fcc, 0x29201c)
    SHOW_PART(0x291c98, 0x29206c, 0x29210c, 0x2921ac, 0x29224c, 0x29229c)
    SHOW_PART(0x291ca8, 0x2922ec, 0x29238c, 0x29242c, 0x2924cc, 0x29251c)
}

/* it turns to the dragon for a while, and leaves small ones behind it */
void step_0609C94C(Ball *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;
    Matrix *matrix = top_matrix;
    long seen[3];
    short unused[4];
    long d[3];

    switch (t->step) {
    case 0:
        aim_0601BF1C(at, t->fast, at + 3);
        t->step++;
    case 1:
        p = ram_060B8F84;
        START_MOVING(m, 12, 136, 0xf040)
        t->body.place.group = 2;
        add_child((Body *)0, &t->body);
        t->step++;
    case 2:
        if (t->age > 200) {
            t->routine = 0;
            break;
        }
        if (t->body.is_hit != 0) {
            if (t->body.hit.group == 1) {
                Thrown *b = (Thrown *)add_task(t, step_0601BCC8);
                b->kind = (void *)0x233ff8;
                b->at[0] = at[0];
                b->at[1] = at[1];
                b->at[2] = at[2];
                b->by[0] = at[3];
                b->by[1] = at[4];
                b->by[2] = at[5];
            }
            t->routine = 0;
            break;
        }
        if (at[1] <= 0) {
            t->routine = 0;
            break;
        }
        if ((at[2] - ram_0607FB70[2]) * (at[5] - ram_0607FB7C[2]) > 0) t->age += 5;
        if (t->age >= t->turns && t->age <= t->lasts) aim_0601BF1C(at, t->fast, t->speed);
        at[0] += at[3];
        at[1] += at[4];
        at[2] += at[5];
        d[0] = at[3] - ram_0607FB7C[0];
        d[1] = at[4] - ram_0607FB7C[1];
        d[2] = at[5] - ram_0607FB7C[2];
        transform_0601F2BC(at, seen, (long *)matrix);
        add_to_layer(&t->body, seen);
        HARMS(&t->body, 2, 17, d)
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_sphere(&t->body, seen, 512);
        draw_moving_at(m, seen);
        next_picture(m);
        show_on_radar(at, 373);
        {
            Ball *b = (Ball *)add_task(t, step_0609CBC4);
            b->at[0] = at[0];
            b->at[1] = at[1];
            b->at[2] = at[2];
            b->speed[0] = at[3] / 2;
            b->speed[1] = at[4] / 2;
            b->speed[2] = at[5] / 2 + ram_0607FB7C[2];
            *(char *)&b->fast = t->age & 7;
        }
        t->age++;
        break;
    }
}

void step_0609CBC4(Puff *t)
{
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060B9034;
        m->moments = p;
        m->count = 8;
        m->left = p->time;
        m->now = 0;
        m->mode = 136;
        m->colour = 0xf03c;
        m->unknown_01 = 0;
        t->step++;
        break;
    case 1:
        t->step++;
        break;
    case 2:
        t->at[0] += t->speed[0];
        t->at[1] += t->speed[1];
        t->at[2] += t->speed[2];
        push_matrix();
        translate_top(t->at);
        draw_moving(m);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
        break;
    }
}

/* a thing that is drawn by how far away it is */
void step_0609CCA8(Scenery *t)
{
    Thing *thing = t->thing;
    long seen[3];
    int i;

    switch (t->step) {
    case 0:
        t->until = thing->until;
        t->step++;
    case 1:
        if (ram_0607CF48.number >= t->until) t->routine = 0;
        push_matrix();
        translate_top(thing->at);
        {
            Matrix *m = top_matrix;

            seen[0] = (*m)[9];
            seen[1] = (*m)[10];
            seen[2] = (*m)[11];
        }
        for (i = 0; seen[2] > ram_060B9074[i]; i++) ;
        rotate_top_xyz(thing->angle);
        {
            long *move;
            long parts, places, depths;

            move = 0;
            parts = 0;
            places = 0;
            depths = 0;
            draw_0602374C(ram_060B9088[i], &move, 0, &parts, &places, &depths);
        }
        pop_matrix();
        break;
    }
}

void step_0609CD88(Task *t)
{
    set_06011412(5, ram_060B9AC4, 5, 0);
    t->routine = 0;
}

void step_0609CDB0(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060B9B68;
        START_MOVING(m, 14, 136, 0xf268)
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
