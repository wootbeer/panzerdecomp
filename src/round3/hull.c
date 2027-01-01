/* 0609E854: a thing that is drawn by how far away it is; and a model whose every face can be hit */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { char unknown_00[24]; long depth, width; void *shape; } Model;
typedef struct { long at[3]; short angle[3], unknown_12; Model **models; long until; } Thing;
typedef struct { TASK Task *parent; Thing *thing; Model **models; long unknown_1c, until; } Scenery;
typedef struct {                        /* a model's corners and faces */
    void *unknown_00;
    short (*points)[3];                 /* 04 */
    unsigned short count, unknown_0a;
    short (*faces)[4];                  /* 0C */
} Mesh;
typedef struct { long at[3]; short angle[3], unknown_12; Mesh *mesh; } Part;
typedef struct { Part **parts; short time; } Shell;     /* 0: the last */
typedef struct {                        /* a body for each face */
    TASK
    Task *parent;
    Shell *shell;                       /* 14 */
    Body *bodies[64];                   /* 18 */
    long before;                        /* 118 */
    short wait, count, left, parts;     /* 11C */
} Hull;
typedef struct { char unknown_00[64]; long at[3]; } Gun;
typedef struct { TASK Task *parent; Moving moving; long unknown_28[3], at[3]; } Puff;
typedef struct { char unknown_00[7]; signed char now; } Song;
extern Song *song;
typedef struct { long a[6]; short b[3], unknown_1e; long c[4]; } State;
extern short ram_060BC4A0[];            /* what is heard, for each part of the music; -1: nothing */
extern long ram_0607CF4C;
extern Moment ram_060BC4F4[], ram_060BC568[];
int is_in_view(long width, long depth);
void rotate_top_xyz(short *angle);
void rotate_top_zyx(short *angle);
void share_06023638(void *shape, int colour);
void translate_top_by(long x, long y, long z);
void set_triangle(Body *b, Vector p0, Vector p1, Vector p2);
int draw_moving_at(Moving *m, long *at);
void triangles_0609ED0C(Hull *t, Mesh *m);
void flash_0609EEC2(Task *t, Gun *g);
void step_0609EFB6(Puff *t);

void step_0609E854(Scenery *t)
{
    Thing *thing = t->thing;
    long seen[3];
    long far[5] = { 0xc800, 0x12c00, 0x15e00, 0x17c00, 0x7fffffff };       /* 060BC468 */
    long shade[4] = { 0x7800, 0xf000, 0x16800, 0x7fffffff };              /* 060BC47C */
    int i, k;

    switch (t->step) {
    case 0:
        t->models = thing->models;
        t->unknown_1c = ram_0607CF48.number;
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

void copy_0609EB0C(State *from, State *to)
{
    to->a[0] = from->a[0];
    to->a[1] = from->a[1];
    to->a[2] = from->a[2];
    to->a[3] = from->a[3];
    to->a[4] = from->a[4];
    to->a[5] = from->a[5];
    to->b[0] = from->b[0];
    to->b[1] = from->b[1];
    to->b[2] = from->b[2];
    to->c[0] = from->c[0];
    to->c[1] = from->c[1];
    to->c[2] = from->c[2];
    to->c[3] = from->c[3];
}

void step_0609EB42(Hull *t)
{
    Shell *s = t->shell;
    int i, n;

    switch (t->step) {
    case 0:
        t->before = ram_0607CF4C;
        t->wait = s->time;
        for (i = 0; s->parts[i]; i++) {
            t->parts++;
            n = s->parts[i]->mesh->count;
            if ((t->count += n) >= 64) {
                t->count -= n;
                t->parts--;
                break;
            }
        }
        new_bodies(t->count, t->bodies);
        i = t->count;
        while (--i >= 0) {
            t->bodies[i]->place.group = 5;
            add_child(0, t->bodies[i]);
        }
        t->step++;
    case 1:
        if (t->before > ram_0607CF4C) {
            if (--t->wait <= 0) {
                free_bodies_of(t->count, t->bodies);
                t->routine = 0;
            }
        }
        t->before = ram_0607CF4C;
        i = t->count;
        while (--i >= 0) {
            if (t->bodies[i]->is_hit) {
                flash_0609EEC2((Task *)t, (Gun *)t->bodies[i]);
                t->bodies[i]->is_hit = 0;
            }
        }
        n = t->parts;
        t->left = t->count;
        while (--n >= 0) {
            push_matrix();
            translate_top(s->parts[n]->at);
            rotate_top_zyx(s->parts[n]->angle);
            triangles_0609ED0C(t, s->parts[n]->mesh);
            pop_matrix();
        }
        break;
    }
}

#define SEEN(at) { \
    Matrix *m = top_matrix; \
    (at)[0] = (*m)[9]; \
    (at)[1] = (*m)[10]; \
    (at)[2] = (*m)[11]; }
#pragma inline(translate, can_hit)
static void translate(short *v)
{
    translate_top_by(v[0], v[1], v[2]);
}
#define POINT_AT(a, at) { \
    short *c0 = a; \
    push_matrix(); \
    translate(c0); \
    SEEN(at) \
    pop_matrix(); }
static void can_hit(Body *b, int how, int power, long *from)
{
    b->place.c = how;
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

void triangles_0609ED0C(Hull *t, Mesh *m)
{
    long a[3], b[3], c[3];
    int n = m->count;

    while (--n >= 0) {
        short *face = m->faces[n];

        POINT_AT(m->points[face[0]], a)
        POINT_AT(m->points[face[1]], b)
        POINT_AT(m->points[face[3]], c)
        if (--t->left >= 0) {
            Body *x = t->bodies[t->left];

            add_to_layer(x, a);
            can_hit(x, 0, 0, 0);
            x->is_hit = 0;
            x->tests = 1;
            set_triangle(x, a, b, c);
        }
    }
}

void flash_0609EEC2(Task *t, Gun *g)
{
    long *at = g->at;
    long unused[3];
    Puff *p;

    if (ram_060BC4A0[song->now] >= 0) PLAY(ram_060BC4A0[song->now], 127)
    p = (Puff *)add_task(t, step_0609EFB6);
    p->at[0] = at[0];
    p->at[1] = at[1];
    p->at[2] = at[2] - 1280;
}

void step_0609EF30(Puff *t)
{
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060BC4F4;
        START_MOVING(m, 8, 136, 0xf260)
        t->step++;
    case 1:
        draw_moving_at(m, t->at);
        if (next_picture(m) & 1) t->routine = 0;
    }
}

void step_0609EFB6(Puff *t)
{
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060BC568;
        START_MOVING(m, 5, 136, 0xf238)
        t->step++;
    case 1:
        draw_moving_at(m, t->at);
        if (next_picture(m) & 1) t->routine = 0;
    }
}
