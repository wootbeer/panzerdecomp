/* 0609933C: a boss's look round, and which of its parts were hit just now. */
#include "collide.h"
#include "task.h"
#define TASK \
    TaskRoutine routine; \
    Task *next; \
    void *memory; \
    char is_over, step, unknown_0e[2];
typedef struct { TASK Task *parent; long time; } Look;
typedef struct { char unknown_00[72]; short flags, life; long unknown_4c[2], depth; } Way;
extern Way ram_0607CF48;
extern long ram_060B7970[], ram_06084BD8;
extern char ram_060B7E88[];
void set_06011412(short how, void *a, long b, char *from);
typedef struct {                        /* the bodies of all its parts */
    TASK
    char unknown_10[36];
    Body *a[13];                        /* 34: the first of each group is for all of it */
    Body *b[24];                        /* 68 */
    Body *c[3];                         /* C8 */
    Body *d, *e;                        /* D4 */
} Parts;
typedef struct {
    unsigned long is_there : 1, is_hit : 1, unknown_00 : 30;
    char unknown_04[18];
    char which, unknown_17;             /* 16 */
} Group;
typedef struct {
    TASK
    Parts *parent;
    char unknown_14[100];
    Group a, b, c, d, e;                /* 78, 90, A8, C0, D8 */
} Boss;
void find_hit_a(Boss *t);
void find_hit_b(Boss *t);
void find_hit_c(Boss *t);
void find_hit_d(Boss *t);
void find_hit_e(Boss *t);

void step_0609933C(Look *t)
{
    Way *w = &ram_0607CF48;

    t->time++;
    switch (t->step) {
    case 0:
        set_06011412(5, ram_060B7E88, 2, 0);
        t->step++;
    case 1:
        if (t->time < 30) break;
        w->flags |= 8;
        t->time = 0;
        t->step++;
    case 2:
        if (t->time >= 160) {
            w->flags &= -9;
            ram_06084BD8 = 1;
            t->routine = 0;
        }
        w->depth = ram_060B7970[t->time] - ram_060B7970[0];
        break;
    }
}

void find_hits(Boss *t)
{
    long none = 0;

    t->a.is_hit = none;
    t->b.is_hit = none;
    t->c.is_hit = none;
    t->d.is_hit = none;
    t->e.is_hit = none;
    if (t->parent->a[none]->is_hit) {
        if (t->a.is_there == 1) find_hit_a(t);
        if (t->parent->b[0]->is_hit) {
            if (t->b.is_there == 1) find_hit_b(t);
            if (t->c.is_there == 1) find_hit_c(t);
            if (t->d.is_there == 1) find_hit_d(t);
            if (t->e.is_there == 1) find_hit_e(t);
        }
    }
}

void find_hit_a(Boss *t)
{
    int i;

    i = 1;
    do {
        if (t->parent->a[i]->is_hit) {
            t->a.is_hit = 1;
            t->a.which = i;
        }
        i++;
    } while (i < 13);
}

void find_hit_b(Boss *t)
{
    int i;

    i = 1;
    do {
        if (t->parent->b[i]->is_hit) {
            t->b.is_hit = 1;
            t->b.which = i;
        }
        i++;
    } while (i < 24);
}

/* how a part of the second group is hurt */
int kind_of_part(int n)
{
    switch (n) {
    case 1:
    case 2:
    case 20:
    case 21:
    case 23:
        return 0;
    case 3:
    case 4:
    case 5:
    case 6:
    case 13:
    case 17:
    case 18:
    case 19:
    case 22:
        return 1;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 14:
    case 15:
    case 16:
        return 2;
    }
}

void find_hit_c(Boss *t)
{
    int i;

    if (t->parent->c[0]->is_hit) {
        i = 1;
        do {
            if (t->parent->c[i]->is_hit) {
                t->c.is_hit = 1;
                t->c.which = i;
            }
            i++;
        } while (i < 3);
    }
}

void find_hit_d(Boss *t)
{
    if (t->parent->d->is_hit) {
        t->d.is_hit = 1;
        t->d.which = 0;
    }
}

void find_hit_e(Boss *t)
{
    if (t->parent->e->is_hit) {
        t->e.is_hit = 1;
        t->e.which = 1;
    }
}
