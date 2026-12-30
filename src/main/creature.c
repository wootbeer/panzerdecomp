/* 0601EF00: what flies along a path of its own, and can be hit. */
#include "collide.h"
#include "task.h"

typedef struct {
    signed char time, unknown_01[7];
} Moment;

typedef struct {
    signed char state, unknown_01, count, left, now, unknown_05;
    unsigned short mode, colour;        /* 06 */
    short unknown_0a;
    Moment *moments;                    /* 0C */
    long unknown_10;
} Moving;

typedef struct { long *x, *y, *z; } Paths;
typedef struct { long x, y, z; } Point;

typedef struct {
    TaskRoutine routine;
    char unknown_04[20];
    short flags;                        /* 18: 1: it was hit */
    short unknown_1a, unknown_1c, unknown_1e;
    short hits;                         /* 20 */
    char unknown_22[110];
    long from[3];                       /* 90 */
    char unknown_9c[84];
    long at[3];                         /* F0 */
    char unknown_fc[44];
    Paths *unknown_128, *paths;
    long unknown_130;
    long middle[3];                     /* 134: of the sphere that can be hit */
    long unknown_140;
    short unknown_144, length, now;     /* 144 */
    char unknown_14a[6];
    Moving moving;                      /* 150 */
    char unknown_164[12];
    Body body;                          /* 170 */
} Creature;

extern Moment ram_06045CC4[], ram_06045D34[];
typedef struct { long unknown[5]; } Twenty;
extern Twenty ram_06045E34[40];
extern long ram_0607FBF0[];

int next_picture(Moving *m);
void draw_moving_nearer(Moving *m, long depth);
void push_matrix(void);
void pop_matrix(void);
void copy_matrix(long *from, long *to);
void translate(long *v, long *m);
void mul_top(long *m);
void translate_top(long *v);
void add_06015C7C(Task *t, void *a);
void draw_shown(Task *t);
void show_on_radar(long *at, int n);

/* the moments are a local of whoever starts it */
#define START_MOVING(m, p, n, mode_, colour_) { \
    (m).moments = p; \
    REST_OF_MOVING(m, p, n, mode_, colour_) }
#define REST_OF_MOVING(m, p, n, mode_, colour_) \
    (m).count = n; \
    (m).left = p->time; \
    (m).now = 0; \
    (m).mode = mode_; \
    (m).colour = colour_; \
    (m).unknown_01 = 0;

void init_0601EF00(Creature *t)
{
    int n;
    Moment *p;

    t->unknown_128 = (Paths *)0x234788;
    t->paths = (Paths *)0x234858;
    t->unknown_144 = 0;
    t->now = 0;
    t->length = 30;
    t->unknown_130 = 0;
    p = ram_06045CC4;
    START_MOVING(t->moving, p, 4, 136, 0xf168);
    t->body.place.group = 2;
    n = add_child(0, &t->body);         /* it gives nothing back; without this it would be jumped to */
}

void step_0601EF6C(Creature *t)
{
    Body *b;

    add_to_layer(&t->body, t->middle);
    b = &t->body;
    b->place.c = 9;
    b->place.d = 32;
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
    set_sphere(&t->body, t->middle, 1024);
    show_on_radar(t->at, 373);
}

#pragma inline(take_hit)
static void take_hit(Creature *t)
{
    if (t->body.is_hit != 0) {
        switch (t->body.hit.group) {
        case 0:
            if (!(t->flags & 1 ? 1 : 0)) {
                t->hits++;
                t->unknown_1e = 0;
                t->flags |= 1;
                return;
            }
            break;
        case 1:
            break;
        }
    }
}

void hit_0601F002(Creature *t)
{
    take_hit(t);
}

void end_0601F03E(Task *t)
{
    t->routine = 0;
}

#pragma inline(set_path)
static void set_path(Creature *t)
{
    REST_OF_MOVING(t->moving, ram_06045D34, 8, 136, 0xf17c)
    t->paths = (Paths *)0x236868;
    t->length = 40 - t->unknown_1a;
}

void init_0601F05C(Creature *t)
{
    t->moving.moments = ram_06045D34;
    set_path(t);
}

void move_0601F09A(Creature *t)
{
    t->at[0] = t->paths->x[t->now];
    t->at[1] = t->paths->y[t->now];
    t->at[2] = t->paths->z[t->now];
    if (++t->now >= t->length) t->now = t->length;
}

void add_0601F118(Task *t)
{
    Twenty *all = ram_06045E34, *e = all;

    do {
        add_06015C7C(t, e);
        e++;
        add_06015C7C(t, e);
        e++;
    } while (e < all + 40);
}

void draw_0601F14E(Creature *t)
{
    push_matrix();
    translate_top(t->at);
    draw_moving_nearer(&t->moving, 0);
    next_picture(&t->moving);
    pop_matrix();
    draw_shown((Task *)t);
}

void draw_0601F1A8(Creature *t)
{
    long m[12];

    copy_matrix(ram_0607FBF0, m);
    translate(t->at, m);
    push_matrix();
    mul_top(m);
    draw_moving_nearer(&t->moving, 0);
    next_picture(&t->moving);
    pop_matrix();
    draw_shown((Task *)t);
}
