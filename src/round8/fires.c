/* 06093BA2: what can be hit of a large thing that is built of triangles and boxes */
#include "collide.h"
#include "task.h"
#define TASK \
    TaskRoutine routine; \
    Task *next; \
    void *memory; \
    char is_over, step, unknown_0e[2]; \
    Task *parent;
typedef struct { TASK long at[3]; } Puff;  /* 14 */
typedef struct {                        /* a shot */
    TASK
    void *kind;                         /* 14 */
    char unknown_18[4];
    long at[3], by[3];                  /* 1C, 28 */
    char unknown_34[48];
    long speed;                         /* 64 */
} Shot;
typedef struct { short what; char side, volume; } Sound;
#define PLAY(n, loud) if (1) { \
    Sound *s = &sounds[last_sound++]; \
    s->what = n; \
    s->side = 0; \
    s->volume = loud; \
    sounds[last_sound].what = -1; \
}
typedef long Matrix[12];
typedef struct {
    TASK
    char unknown_14[84];
    long at[3];                         /* 68 */
} Flash;
typedef struct { char unknown_00[64]; long at[3]; } Gun;
typedef struct { long after, x, z; short what, unknown_0e; } Fire;
typedef struct { long after, x, z; } Splash;
typedef struct {                        /* goes through a list */
    TASK
    long unknown_14;
    Fire *next_one;                     /* 18 */
    short wait, left;                   /* 1C */
} Firing;
typedef struct {
    TASK
    long unknown_14;
    Splash *next_one;                   /* 18 */
    short wait, left;                   /* 1C */
} Splashing;
typedef struct {
    TASK
    long at[3], high;                   /* 14, 20 */
    char unknown_24[12];
    short what, sound;                  /* 30: what is heard, -1: nothing */
} Barrel;
typedef struct {
    long after;
    void *routine;
    long size, at[3];                   /* 08, 0C */
    short angle[3], unknown_1e;         /* 18 */
} Coming;
typedef struct {
    TASK
    Coming *list, *next_one;            /* 14 */
    long size, at[3];                   /* 1C, 20 */
    short angle[3];                     /* 2C */
    short wait, left, now;              /* 32, 34, 36 */
} Flying;
typedef struct { long *x, *y, *z; short *turn_x, *turn_y, *turn_z; } Path;
typedef struct { Path a, b, c; } Paths;  /* of the three parts */
typedef struct { TASK char unknown_14[4]; long left; } Waiting;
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
    Shell *shell;                       /* 14 */
    Body *bodies[64];                   /* 18 */
    long before;                        /* 118 */
    short wait, count, left, parts;     /* 11C */
} Hull;
typedef struct { char unknown_00[72]; short flags, life; long unknown_4c, place[3]; } Way;
typedef struct { long a, b, c, unknown_0c, d, e; } Going;
typedef struct { TASK char unknown_14[16]; long left; } Ending;  /* 24 */
Task *add_task(void *parent, void *routine);
extern Matrix *top_matrix;
extern Sound sounds[32];
extern long ram_0607CF4C;
extern short last_sound;
void boxes_060940F4(Hull *t, Mesh *m);
void flash_060942D0(Task *t, Gun *g);
void pop_matrix(void);
void push_matrix(void);
void rotate_top_zyx(short *angle);
void set_box(Body *b, Vector from, Vector to, long width);
void set_triangle(Body *b, Vector p0, Vector p1, Vector p2);
void step_0601D070(Task *t);
void translate_top(long *at);
void translate_top_by(long x, long y, long z);
void triangles_06093F3A(Hull *t, Mesh *m);
extern long ram_06084BD8;
#define SEEN(at) { \
    Matrix *m = top_matrix; \
    (at)[0] = (*m)[9]; \
    (at)[1] = (*m)[10]; \
    (at)[2] = (*m)[11]; }
#pragma inline(translate, translate_middle, can_hit)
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
static void translate_middle(short *v, short *w)
{
    translate_top_by((v[0] + w[0]) / 2, (v[1] + w[1]) / 2, (v[2] + w[2]) / 2);
}
#define MIDDLE_AT(a, b, at) { \
    short *c0 = a, *c1 = b; \
    push_matrix(); \
    translate_middle(c0, c1); \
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
/* what is made of triangles: of each four corners the first two and the last */
void step_06093BA2(Hull *t)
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
                flash_060942D0((Task *)t, (Gun *)t->bodies[i]);
                t->bodies[i]->is_hit = 0;
            }
        }
        n = t->parts;
        t->left = t->count;
        while (--n >= 0) {
            push_matrix();
            translate_top(s->parts[n]->at);
            rotate_top_zyx(s->parts[n]->angle);
            triangles_06093F3A(t, s->parts[n]->mesh);
            pop_matrix();
        }
        break;
    }
}

/* the same with boxes, across each face */
void step_06093D6E(Hull *t)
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
                flash_060942D0((Task *)t, (Gun *)t->bodies[i]);
                t->bodies[i]->is_hit = 0;
            }
        }
        n = t->parts;
        t->left = t->count;
        while (--n >= 0) {
            push_matrix();
            translate_top(s->parts[n]->at);
            rotate_top_zyx(s->parts[n]->angle);
            boxes_060940F4(t, s->parts[n]->mesh);
            pop_matrix();
        }
        break;
    }
}

void triangles_06093F3A(Hull *t, Mesh *m)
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
            can_hit(x, 1, 10, 0);
            x->is_hit = 0;
            x->tests = 1;
            set_triangle(x, a, b, c);
        }
    }
}

void boxes_060940F4(Hull *t, Mesh *m)
{
    long from[3], to[3];
    int n = m->count;

    while (--n >= 0) {
        short *face = m->faces[n];

        MIDDLE_AT(m->points[face[0]], m->points[face[1]], from)
        MIDDLE_AT(m->points[face[2]], m->points[face[3]], to)
        if (--t->left >= 0) {
            Body *x = t->bodies[t->left];

            add_to_layer(x, from);
            can_hit(x, 1, 10, 0);
            x->is_hit = 0;
            x->tests = 1;
            set_box(x, from, to, 1280);
        }
    }
}

void flash_060942D0(Task *t, Gun *g)
{
    Flash *f = (Flash *)add_task(t, step_0601D070);
    long *at = g->at;

    f->at[0] = at[0];
    f->at[1] = at[1];
    f->at[2] = at[2] + -2560;
    PLAY(19, 80)
}

void set_0609434C(Task *t)
{
    ram_06084BD8 = 1;
    t->routine = 0;
}
