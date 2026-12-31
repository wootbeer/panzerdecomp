/* 06096FF8: a worm of five parts. Its head is what can be hit; it comes along a path, throws things and goes to pieces */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#define PARTS 5
typedef struct { short n; long (*a)[3], (*at)[3], (*c)[3]; long *d; long length; } Path;
typedef struct {
    ENEMY_AT
    char unknown_14e[3];                /* 14E */
    char life;                          /* 151 */
    short can_be_shot[PARTS];           /* 152 */
    char unknown_15c[12];
    short what, what_before, unknown_16c, count;        /* 168 */
    char unknown_170[4];
    Path path;                          /* 174 */
    char unknown_18c[12];
    long (*drawn)[3];                   /* 198 */
    Body *bodies[PARTS];                /* 19C */
    char unknown_1b0[20];
    char size[PARTS], unknown_1c9[5];   /* 1C4: 16 is as it was made */
    char unseen[PARTS], unknown_1d3[5]; /* 1CE */
    short started;                      /* 1D8 */
} Worm;
typedef struct { long at[3], speed[3], how_fast; } Thing;
typedef struct {                        /* what it throws */
    TASK
    Task *parent;
    Thing motion;                       /* 14 */
    char unknown_30[32];
    short angle[3], count;              /* 50 */
    long unknown_58;
    Body body;                          /* 5C */
} Thrown;
typedef struct {
    TASK
    Task *parent;
    long at[3], speed[3], unknown_2c[4], pull[3], unknown_48;   /* 14 */
    void *shape;                        /* 4C */
    short angle[3];                     /* 50 */
} Part;
extern char ram_060B752C[], ram_060B7540[], ram_060B7554[], ram_060B2004[];
extern short ram_060B6D40[16];
extern long ram_060B7B14[PARTS];
extern void *ram_060B7B34[PARTS];
void add_06092AAC(void *t, long *at);
void hurt_06092EA4(Worm *t, long *at, Place *hit);
void shoot_06092FD0(Worm *t, long *at);
void step_060951EA(Task *t);
void aim_06015100(long *from, long *to, long *by);
void angles_of(long *v, short *angles);
void transform_0601F2BC(long *v, long *to, Matrix *m);
int init_path_06098EF4(void *t, Path *p, short n, long length);
void *get_memory(void *t, int n);
void step_060970DE(Thrown *t);
short damage_060976EA(Body *b);
void break_06097DFC(Worm *t);

void set_06096FF8(Worm *t)
{
    t->unknown_14e[0] = 1;
}

void do_06097000(Worm *t, int what)
{
    t->what = what;
    if (t->what_before != t->what) {
        t->what_before = t->what;
        t->count = 0;
    }
}

void shoot_06097024(Worm *t)
{
    long v[3];

    v[0] = t->at[0];
    v[1] = t->at[1] - 2560;
    v[2] = t->at[2];
    shoot_06092FD0(t, t->at);
}

/* from the end of its tail */
void throw_0609706A(Worm *t)
{
    Path *p = &t->path;
    Thrown *n = (Thrown *)add_task(t, step_060970DE);
    int k;

    n->motion.at[0] = p->at[p->n - 1][0];
    n->motion.at[1] = p->at[p->n - 1][1];
    n->motion.at[2] = p->at[p->n - 1][2];
    n->motion.at[1] -= 2560;
    n->body.place.group = 2;
    k = add_child(0, &n->body);
}

void step_060970DE(Thrown *t)
{
    Thing *f = &t->motion;
    long before;
    short colour[2];
    long drawn[3];
    long *to = drawn;

    t->count++;
    before = f->at[1];
    switch (t->step) {
    case 0:
        t->angle[0] = 1024;
        f->speed[0] = 0;
        f->speed[1] = 1280;
        f->speed[2] = 0;
        ADD(f->at, f->speed)
        if (before <= 0 && f->at[1] > 0) add_06092AAC(t, f->at);
        if (t->count > 2) {
            short a[3];
            long by[3];

            COPY(by, ram_0607CF48.speed)
            f->how_fast = 1920;
            aim_06015100(f->at, ram_0607FB70, by);
            angles_of(f->speed, a);
            t->angle[0] = -a[0];
            t->angle[1] = a[1];
            t->step++;
        }
        break;
    case 1:
        ADD(f->at, f->speed)
        if (before <= 0 && f->at[1] > 0) add_06092AAC(t, f->at);
        if (t->count > 100) {
            t->routine = 0;
            return;
        }
        break;
    }
    colour[0] = colour[1] = ram_060B6D40[t->count & 15];
    if (f->at[1] > 1280) {
        Matrix *m;
        Body *b;
        long *move;
        long parts, places, depths;

        push_matrix();
        translate_top(f->at);
        m = top_matrix;
        to[0] = (*m)[9];
        to[1] = (*m)[10];
        to[2] = (*m)[11];
        rotate_top_y(t->angle[1]);
        rotate_top_x(t->angle[0]);
        move = 0;
        parts = 0;
        places = 0;
        depths = (long)colour;
        draw_0602374C(ram_060B2004, &move, 0, &parts, &places, &depths);
        pop_matrix();
        add_to_layer(&t->body, to);
        b = &t->body;
        b->place.c = 1;
        b->place.d = 32;
        b->place.at[0] = 0;
        b->place.at[1] = 0;
        b->place.at[2] = 0;
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_sphere(&t->body, to, 512);
    }
}

int is_time_060972FC(Worm *t, long speed, short n)
{
    if (t->at[1] <= 0) {
        if (ram_0607CF48.number >= t->started + n) return 1;
        t->speed[1] = speed;
    }
    return 0;
}

void add_06097322(Worm *t)
{
    add_06015C7C(t, ram_060B752C);
    add_06015C7C(t, ram_060B7540);
    add_06015C7C(t, ram_060B7554);
}

void init_06097360(Worm *t)
{
    int i;

    if (!init_path_06098EF4(t, &t->path, 5, 1748)) t->routine = 0;
    for (i = 5; i >= 0; i--) {
        t->path.a[i][0] = 0;
        t->path.a[i][1] = 0;
        t->path.a[i][2] = 0;
        t->path.c[i][0] = 0;
        t->path.c[i][1] = 0;
        t->path.c[i][2] = 0;
    }
    t->drawn = get_memory(t, PARTS * 12);
    i = 4;
    do {
        t->can_be_shot[i] = 1;
        t->unseen[i] = 0;
        t->bodies[i] = new_body();
        t->drawn[i][2] = 0x271000;
        t->size[i] = 16;
        t->bodies[i]->place.group = 2;
        add_child(0, t->bodies[i]);
    } while (--i >= 0);
    t->life = 1;
    t->started = ram_0607CF48.number;
    ram_06082940->shown++;
}

void step_060974E2(Worm *t)
{
    Path *p = &t->path;
    Body *b;
    int i;

    i = p->n;
    while (--i >= 0) {
        if (t->size[i] > 16) {
            if (t->size[i] - 16 < 2) t->size[i] = 16;
            else t->size[i] -= 2;
        } else {
            if (16 - t->size[i] < 2) t->size[i] = 16;
            else t->size[i] += 2;
        }
    }
    b = t->bodies[0];
    if (b->is_hit) {
        b->is_hit = 0;
        t->life = t->life - damage_060976EA(b);
        hurt_06092EA4(t, b->touched, &b->hit);
        for (i = p->n - 1; i >= 0; i--) t->size[i] = 31 - i * 2 < 16 ? 16 : 31 - i * 2;
    }
    if (t->life < 0) {
        PLAY(25, 127)
        GO_ON(t, t->done = 3)
    }
}

void step_06097648(Worm *t)
{
    Body *b, *q;

    if (!(t->unseen[0] & 1 ? 1 : 0)) {
        long v[3];

        v[0] = t->path.at[0][0];
        v[1] = 0;
        v[2] = t->path.at[0][2];
        transform_0601F2BC(v, t->drawn[0], top_matrix);
    }
    add_target(t, t->drawn[0], t->can_be_shot, 0, t->drawn[0]);
    q = t->bodies[0];
    add_to_layer(q, t->drawn[0]);
    b = q;
    b->place.c = 6;
    b->place.d = 30;
    b->place.at[0] = 0;
    b->place.at[1] = 0;
    b->place.at[2] = 0;
    q->is_hit = 0;
    q->tests = 1;
    set_sphere(q, t->drawn[0], 1280);
    show_on_radar(t->at, 374);
}

short damage_060976EA(Body *b)
{
    short n;

    if (b->hit.group == 1) {
        switch (b->hit.c) {
        case 0: case 1: case 2: case 3: case 4: case 5:
            n = 1;
            break;
        case 6: case 7: case 8: case 9: case 10: case 11:
            n = 2;
            break;
        case 12: case 13: case 14: case 15: case 16: case 17:
            n = 0;
            break;
        }
    } else n = 100;
    return n;
}

void die_0609776E(Worm *t)
{
    ram_06082940->gone++;
    break_06097DFC(t);
    GO_ON(t, t->done = 2)
}

void end_060977A8(Worm *t)
{
    int i;

    for (i = 4; i >= 0; i--) FREE_BODY(t->bodies[i]);
    t->routine = 0;
}

void break_06097DFC(Worm *t)
{
    int i;

    i = 0;
    do {
        Part *p = (Part *)add_task(t, step_060951EA);

        p->unknown_0e[0] = i;
        p->at[0] = t->path.at[i][0];
        p->at[1] = t->path.at[i][1];
        p->at[2] = t->path.at[i][2];
        p->speed[0] = ram_060B7B14[i];
        p->speed[1] = 640;
        p->speed[2] = ram_0607FB7C[2] - 640;
        p->pull[0] = 0;
        p->pull[1] = -60;
        p->pull[2] = 0;
        p->angle[0] = i * 341;
        p->angle[1] = i * 341;
        p->angle[2] = i * 341;
        p->shape = ram_060B7B34[i];
    } while (++i < PARTS);
}
