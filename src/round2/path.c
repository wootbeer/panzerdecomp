/* 06098150: a thing that is drawn by how far away it is; and lines of points, such as a worm: each point follows the one before it, and waves run
   along the line */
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
extern long ram_06046154[12];
int is_in_view(long width, long depth);
void rotate_top_xyz(short *angle);
void share_06023638(void *shape, int colour);
void *get_memory(void *t, int n);
void angles_of(long *v, short *angle);
long square_root(long x);
long fixed_mul(long a, long b);
long fixed_div(long a, long b);
void translate(long *v, long *m);
void translate_z(long z, long *m);
void rotate_x(short a, long *m);
void rotate_y(short a, long *m);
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

int get_path_06098EFC(void *t, Path *p);
void step_06098150(Scenery *t)
{
    Thing *thing = t->thing;
    long seen[3];
    long far[5] = { 0xc800, 0x12c00, 0x19000, 0x1c200, 0x7fffffff };       /* 060B7E5C */
    long shade[4] = { 0x19000, 0x1f400, 0x25800, 0x7fffffff };              /* 060B7E70 */
    int i, k;

    switch (t->step) {
    case 0:
        t->models = thing->models;
        t->until = thing->until;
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

int init_path_06098EF4(void *t, Path *p, int n, long length)
{
    p->n = n;
    p->length = length;
    return get_path_06098EFC(t, p);
}

int get_path_06098EFC(void *t, Path *p)
{
    p->a = get_memory(t, (p->n + 1) * 12);
    p->at = get_memory(t, (p->n + 1) * 12);
    p->c = get_memory(t, (p->n + 1) * 12);
    p->d = get_memory(t, (p->n + 1) * 4);
    if (p->a == 0 || p->at == 0 || p->c == 0 || p->d == 0) return 0;
    return 1;
}

/* the first point goes to `at`, and the others after it */
void place_06098F7C(Path *p, long *at)
{
    int i;
    long v[3], length, part;

    v[0] = at[0] - p->a[0][0];
    v[1] = at[1] - p->a[0][1];
    v[2] = at[2] - p->a[0][2];
    length = LENGTH(v);
    if (length >= p->length) {
        for (i = p->n; i > 0; i--) {
            p->a[i][0] = p->a[i - 1][0];
            p->a[i][1] = p->a[i - 1][1];
            p->a[i][2] = p->a[i - 1][2];
            p->d[i] = p->d[i - 1];
        }
        p->a[0][0] = at[0];
        p->a[0][1] = at[1];
        p->a[0][2] = at[2];
        p->d[0] = length;
        length = 0;
    }
    part = fixed_div(length, p->d[0]);
    p->at[0][0] = at[0] + p->c[0][0];
    p->at[0][1] = at[1] + p->c[0][1];
    p->at[0][2] = at[2] + p->c[0][2];
    for (i = 1; i <= p->n; i++) {
        p->at[i][0] = fixed_mul(p->a[i - 1][0] - p->a[i][0], part) + p->a[i][0] + p->c[i][0];
        p->at[i][1] = fixed_mul(p->a[i - 1][1] - p->a[i][1], part) + p->a[i][1] + p->c[i][1];
        p->at[i][2] = fixed_mul(p->a[i - 1][2] - p->a[i][2], part) + p->a[i][2] + p->c[i][2];
    }
}

/* which way each part points, and how long it is */
void bend_060991A2(Path *p, short (*angle)[3], long *length)
{
    long v[3];
    int i;

    for (i = 0; i < p->n; i++) {
        THREE(v, p->at[i])
        angles_of(v, angle[i]);
        length[i] = fixed_div(LENGTH(v), p->length);
    }
}

/* the same for a line that can't bend by more than `most` from one part to the next */
void follow_0609928C(Path *p, short (*angle)[3], long *at, short *first, short most)
{
    long v[3], m[12], *q = m;
    short n;
    int i;

    p->a[0][0] = at[0];
    p->a[0][1] = at[1];
    p->a[0][2] = at[2];
    THREE(v, p->a[0])
    angles_of(v, angle[0]);
    BEND(0, angle[0], first)
    BEND(1, angle[0], first)
    copy_matrix(ram_06046154, m);
    translate(p->a[0], m);
    rotate_y(angle[0][1], m);
    rotate_x(-angle[0][0], m);
    translate_z(p->length, m);
    p->a[1][0] = q[9];
    p->a[1][1] = q[10];
    p->a[1][2] = q[11];
    for (i = 1; i < p->n; i++) {
        THREE(v, p->a[i])
        angles_of(v, angle[i]);
        BEND(0, angle[i], angle[i - 1])
        BEND(1, angle[i], angle[i - 1])
        NEXT(i)
    }
    fixed_div((long)&q, p->d[0]);
    for (i = 0; i <= p->n; i++) {
        p->at[i][0] = p->a[i][0] + p->c[i][0];
        p->at[i][1] = p->a[i][1] + p->c[i][1];
        p->at[i][2] = p->a[i][2] + p->c[i][2];
    }
    for (i = 0; i < p->n; i++) {
        THREE(v, p->at[i])
        angles_of(v, angle[i]);
    }
}

/* the waves: how far they move each point sideways, up and along */
void go_060996CC(Path *p, Spot *table, short *angle)
{
    short wave[3];
    long v[3], m[12];
    int i;

    if (1) { COPY(wave, p->wave) }
    for (i = 0; i < p->n + 1; i++) {
        v[0] = fixed_mul(table[i][0], SINE(wave[0]));
        v[1] = NOT_BELOW(0, fixed_mul(table[i][1], SINE(wave[1])));
        v[2] = fixed_mul(table[i][2], SINE(wave[2]));
        copy_matrix(ram_06046154, m);
        rotate_y(angle[1], m);
        rotate_x(angle[0], m);
        transform_0601F224(v, p->c[i], m);
        ADD(wave, p->step)
    }
}
