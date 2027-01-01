/* 0609375C: what stands by the way: the further, the simpler */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { long sine[1024], cosine[4096]; } SineTable;
typedef long Spot[3];
typedef struct {
    short n;
    Spot *a;                            /* 04: where the first point was, every so far */
    Spot *at;                           /* 08: where the points are */
    Spot *c;                            /* 0C: by how much the waves move them */
    long *d;                            /* 10: how far it is from each to the next */
    long length;                        /* 14 */
    short wave[3], step[3];             /* 18 */
} Path;
typedef struct { char unknown_00[24]; long depth, width; void *shape; } Model;
typedef struct { long at[3]; short angle[3]; Model **models; long until; } Thing;
typedef struct {
    TASK
    Task *parent;
    Thing *thing;                       /* 14 */
    Model **models;                     /* 18 */
    short until;                        /* 1C */
} Scenery;
#define SINE(a) (((SineTable *)0x200000)->sine[(a) & 4095])
#define SIGNED(a) (((a) & 4095) >= 2048 ? ((a) & 4095) - 4096 : (a) & 4095)
#define BEND(k, is, was) \
    n = SIGNED((is)[k] - (was)[k]); \
    if (n > most) (is)[k] = (was)[k] + most; \
    if (n < -most) (is)[k] = (was)[k] - most;
#define NEXT(i) \
    copy_matrix(ram_06046154, m); \
    translate(p->a[i], m); \
    rotate_y(angle[i][1], m); \
    rotate_x(-angle[i][0], m); \
    translate_z(p->length, m); \
    p->a[(i) + 1][0] = q[9]; \
    p->a[(i) + 1][1] = q[10]; \
    p->a[(i) + 1][2] = q[11];
#define NOT_BELOW(n, x) ((x) < (n) ? (n) : (x))
#define THREE(to, a) { (to)[0] = (a)[3] - (a)[0]; (to)[1] = (a)[4] - (a)[1]; (to)[2] = (a)[5] - (a)[2]; }
#define LENGTH(v) square_root(fixed_mul((v)[0], (v)[0]) + fixed_mul((v)[1], (v)[1]) + fixed_mul((v)[2], (v)[2]))
extern long ram_06046154[12];
int is_in_view(long width, long depth);
long square_root(long x);
void rotate_top_xyz(short *angle);
void rotate_x(short a, long *m);
void rotate_y(short a, long *m);
void share_06023638(void *shape, int colour);
void translate(long *v, long *m);
void translate_z(long z, long *m);
void share_060235B6(void *shape);

void step_0609375C(Scenery *t)
{
    Thing *thing = t->thing;
    long seen[3];
    long far[4] = { 0x9600, 0xfa00, 0x15e00, 0x7fffffff };
    long shade[4] = { 0x9600, 0xfa00, 0x15e00, 0x7fffffff };
    int i, k;

    switch (t->step) {
    case 0:
        t->models = thing->models;
        t->until = ram_0607CF48.number + thing->until;
        t->step++;
    case 1:
        if (ram_0607CF48.number == t->until) t->routine = 0;
        push_matrix();
        translate_top(thing->at);
        {
            Matrix *m = top_matrix;

            seen[0] = (*m)[9];
            seen[1] = (*m)[10];
            seen[2] = (*m)[11];
        }
        for (i = 0; seen[2] > far[i]; i++) ;
        for (k = 0; seen[2] > shade[k]; k++) ;
        if (is_in_view(t->models[i]->width, t->models[i]->depth)) {
            rotate_top_xyz(thing->angle);
            share_06023638(t->models[i]->shape, k << 8);
        }
        pop_matrix();
        break;
    }
}

void step_06093898(Scenery *t)
{
    Thing *thing = t->thing;
    long seen[3];
    long far[4] = { 0x9600, 0xfa00, 0x15e00, 0x7fffffff };
    int i;

    switch (t->step) {
    case 0:
        t->models = thing->models;
        t->until = ram_0607CF48.number + thing->until;
        t->step++;
    case 1:
        if (ram_0607CF48.number == t->until) t->routine = 0;
        push_matrix();
        translate_top(thing->at);
        {
            Matrix *m = top_matrix;

            seen[0] = (*m)[9];
            seen[1] = (*m)[10];
            seen[2] = (*m)[11];
        }
        for (i = 0; seen[2] > far[i]; i++) ;
        if (is_in_view(t->models[i]->width, t->models[i]->depth)) {
            rotate_top_xyz(thing->angle);
            share_060235B6(t->models[i]->shape);
        }
        pop_matrix();
        break;
    }
}

void step_0609399A(Scenery *t)
{
    Thing *thing = t->thing;
    long seen[3];
    long far[4] = { 0x9600, 0xfa00, 0x15e00, 0x7fffffff };
    int i;

    switch (t->step) {
    case 0:
        t->models = thing->models;
        t->until = ram_0607CF48.number + thing->until;
        t->step++;
    case 1:
        if (ram_0607CF48.number == t->until) t->routine = 0;
        push_matrix();
        translate_top(thing->at);
        {
            Matrix *m = top_matrix;

            seen[0] = (*m)[9];
            seen[1] = (*m)[10];
            seen[2] = (*m)[11];
        }
        for (i = 0; seen[2] > far[i]; i++) ;
        if (is_in_view(t->models[i]->width, t->models[i]->depth)) {
            rotate_top_xyz(thing->angle);
            share_060235B6(t->models[i]->shape);
        }
        pop_matrix();
        break;
    }
}

void step_06093A9E(Scenery *t)
{
    Thing *thing = t->thing;
    long seen[3];
    long far[4] = { 0x9600, 0xfa00, 0x15e00, 0x7fffffff };
    int i;

    switch (t->step) {
    case 0:
        t->models = thing->models;
        t->until = ram_0607CF48.number + thing->until;
        t->step++;
    case 1:
        if (ram_0607CF48.number == t->until) t->routine = 0;
        push_matrix();
        translate_top(thing->at);
        {
            Matrix *m = top_matrix;

            seen[0] = (*m)[9];
            seen[1] = (*m)[10];
            seen[2] = (*m)[11];
        }
        for (i = 0; seen[2] > far[i]; i++) ;
        if (is_in_view(t->models[i]->width, t->models[i]->depth)) {
            rotate_top_xyz(thing->angle);
            share_06023388(t->models[i]->shape);
        }
        pop_matrix();
        break;
    }
}
