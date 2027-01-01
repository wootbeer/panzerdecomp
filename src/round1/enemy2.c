/* 0609F0EC: more enemies of the first episode, as in enemy.c. */
#include "collide.h"
#include "task.h"
typedef struct { signed char time, unknown_01[7]; } Moment;
typedef struct {
    signed char state, unknown_01, count, left, now, unknown_05;
    unsigned short mode, colour;        /* 06 */
    short unknown_0a;
    Moment *moments;                    /* 0C */
    long unknown_10;
} Moving;
typedef struct {
    long at[3], speed[3], unknown_18[4], pull[3], unknown_34;
} Motion;
#define TASK \
    TaskRoutine routine; \
    Task *next; \
    void *memory; \
    char is_over, step, unknown_0e[2];
typedef struct {                        /* what goes off, or falls */
    TASK
    Task *parent;
    long at[3];                         /* 14 */
    long speed[3];                      /* 20 */
    long unknown_2c[4];
    long pull[3];                       /* 3C */
    long unknown_48;
    short angle[3];                     /* 4C */
    short spin[3];                      /* 52 */
    char unknown_58[12];
    void *shape;                        /* 64 */
} Falling;
typedef struct {                        /* the boat, on its way down */
    TASK
    Task *parent;
    long at[3];                         /* 14 */
    long speed[3];                      /* 20 */
    long unknown_2c[4];
    long pull[3];                       /* 3C */
    long unknown_48;
    short angle[3];                     /* 4C */
    short spin[3];                      /* 52 */
    char unknown_58[16];
    long now;                           /* 68 */
} Sinking;
typedef struct {
    TASK
    Task *parent;
    long at[3];                         /* 14 */
    long speed[3];                      /* 20 */
    char unknown_2c[32];
    Moving moving;                      /* 4C */
} Puff;
typedef struct {                        /* a part of what breaks */
    void *shape;
    long pull[3], speed[3], by[3];      /* 04 */
    short spin[3], angle[3];            /* 28 */
    char kind, unknown_35[3];
} Part;
typedef struct {                        /* what breaks */
    TASK
    Task *parent;
    char unknown_14[12];
    long speed[3];                      /* 20 */
    char unknown_2c[32];
    short angle[3];                     /* 4C */
    char unknown_52[6];
    long at[3];                         /* 58 */
} Breaking;
typedef struct {                        /* a shot, main/shot.c */
    TASK
    Task *parent;
    char unknown_14[8];
    struct { long at[3], step[3]; } flight;     /* 1C */
    char unknown_34[48];
    long speed;                         /* 64 */
} Shot;
#define ENEMY \
    TASK \
    Task *parent; \
    long unknown_14; \
    short flags;                        /* 18: 1: it was hit */ \
    short unknown_1a, unknown_1c, unknown_1e; \
    short hits;                         /* 20 */ \
    char unknown_22[82]; \
    long old_at[3], speed[3];           /* 74 */ \
    long unknown_8c; \
    long from[3];                       /* 90 */ \
    char unknown_9c[84]; \
    long at[3];                         /* F0 */ \
    short angle[3];                     /* FC */ \
    char unknown_102[30]; \
    short swing[3];                     /* 120 */ \
    short unknown_126; \
    void *shape;                        /* 128 */ \
    long *move;                         /* 12C */ \
    long depths;                        /* 130 */ \
    long drawn_at[3];                   /* 134 */ \
    long unknown_140; \
    short unknown_144, unknown_146, now, unknown_14a[3];        /* 144 */ \
    Body *body;                         /* 150 */
typedef struct {
    ENEMY
    long place[3];                      /* 154 */
    short can_be_shot, life[1];
} Ball;
typedef struct {
    ENEMY
    short can_be_shot, unknown_156;     /* 154 */
    long blow[3];                       /* 158: where it was hit */
    short wait, burst;                  /* 164 */
    short until, life;                   /* 168 */
} Flyer;
typedef struct {                        /* one that is only a picture */
    ENEMY
    Moving moving;                      /* 154 */
    char unknown_168[12];
    short can_be_shot;                  /* 174 */
} Spark;
typedef struct {
    ENEMY
    short can_be_shot, unknown_156;     /* 154 */
    long blow[3];
    short life[1], shaken[1];           /* 164 */
} Boat;
typedef struct {
    ENEMY
    short up, out;                      /* 154: from 0 to 9, to 19 */
} Gate;
typedef struct { TaskRoutine routine; long with; } Start;
typedef struct Group {                  /* the first is the one that counts */
    TASK
    Task *parent;
    Start *list;                        /* 14 */
    struct Group *first;                /* 18 */
} Group;
typedef struct { long unknown_00, speed, from[3]; } Aim;
typedef struct { long wait; TaskRoutine routine; long by[3]; } Going_off;
typedef struct {
    TASK
    Task *parent;
    long unknown_14;
    Going_off *list;                    /* 18 */
    long at[3];                         /* 1C */
    short angle[3];                     /* 28 */
    short wait, left;                /* 2E */
} Rocket;
typedef struct { short what; char side, volume; } Sound;
extern Sound sounds[32];        /* waiting to be played; what -1: no more */
extern short last_sound, first_sound;
#define PLAY(n, loud) if (1) { \
    Sound *s = &sounds[last_sound++]; \
    s->what = n; \
    s->side = 0; \
    s->volume = loud; \
    sounds[last_sound].what = -1; \
}
typedef struct { long a, shown, gone; } Counts;
extern Counts ram_06082940[8];          /* of each round */
typedef struct { char unknown_00[48]; long speed[3]; } Way;
extern Way ram_0607CF48;
typedef long Matrix[12];
extern Matrix *top_matrix;
typedef struct { long a, b, c, unknown_0c, d, e; } Going;
extern Going ram_06049F20;
extern Moment ram_060C2D3C[], ram_060C2E14[], ram_060C2BE8[], ram_060C2C90[];
extern Moment ram_060C893C[];
extern Part ram_060C8054, ram_060C950C;
extern Going_off ram_060C95E4[];
extern void *ram_060C9544[], *ram_060C9A4C[], *ram_060C9A9C[];
extern void *ram_060C8044[2], *ram_060C9414[];
extern long ram_060C804C[2], ram_060C94BC[];
Task *add_task(void *parent, void *routine);
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *v);
void rotate_top_x(short a);
void rotate_top_y(short a);
void rotate_top_z(short a);
void rotate_top_xyz(short *angles);
void scale_top_x(long s);
void scale_top_y(long s);
void scale_top_z(long s);
void transform_0601F224(long *v, long *to, long *m);
int draw_moving(Moving *m);
int next_picture(Moving *m);
void share_06023208(void *shape);
void share_06023388(void *shape);
void draw_0602374C(void *shape, long **move, short now, long *parts, long *places, long *depths);
int add_target(void *a, void *b, short *flags, void *d, long *at);
void show_on_radar(long *at, int picture);
char aim_0601BF1C(long *from, long speed, long *to);
void add_part_0609D8E4(Breaking *t, Part *from);
void step_0609D728(Puff *t);
void step_0609D7F2(Puff *t);
void step_0609D6A4(Puff *t);
void step_0609DA20(Falling *t);
void step_0609DB28(Falling *t);

#define START_MOVING(m, n, mode_, colour_) ( \
        m->moments = p, \
        m->count = n, \
        m->left = p->time, \
        m->now = 0, \
        m->mode = mode_, \
        m->colour = colour_, \
        m->unknown_01 = 0);
#define COPY(to, v) { (to)[0] = (v)[0]; (to)[1] = (v)[1]; (to)[2] = (v)[2]; }
#define ADD(to, v) { (to)[0] += (v)[0]; (to)[1] += (v)[1]; (to)[2] += (v)[2]; }
#define DRAW(shape, t) { \
    long *move = 0; \
    long parts = 0, places = 0, depths = (t)->depths; \
    draw_0602374C(shape, &move, 0, &parts, &places, &depths); }
void step_0609CE30(Shot *t);
void step_0609D602(Puff *t);
void step_0609F576(Falling *t);
void step_0609FE6A(Sinking *t);
void step_060A008E(Rocket *t);
void step_0609D6A4(Puff *t);
void break_0609F46C(Flyer *t);
int end_0609F938(Spark *t);
void splash_0609FD60(Boat *t, short n);
#define PUFF(t, step_, where) { \
    Puff *p = (Puff *)add_task(t, step_); \
    p->at[0] = (where)[0]; \
    p->at[1] = (where)[1]; \
    p->at[2] = (where)[2]; }

#define CAN_HIT(t, how, power) { \
    Body *b = t->body; \
    b->place.c = how; \
    b->place.d = power; \
    if (t->from) { \
        b->place.at[0] = t->from[0]; \
        b->place.at[1] = t->from[1]; \
        b->place.at[2] = t->from[2]; \
    } else { \
        b->place.at[0] = 0; \
        b->place.at[1] = 0; \
        b->place.at[2] = 0; \
    } \
    t->body->is_hit = 0; \
    t->body->tests = 1; }

/* called as if it gave something back: otherwise it would be jumped to */
#define FREE_BODY(b) ((int (*)(Body *))free_body)(b)

void shoot_0609F0EC(Flyer *t)
{
    Shot *s = (Shot *)add_task(t, step_0609CE30);

    s->flight.at[0] = t->at[0];
    s->flight.at[1] = t->at[1];
    s->flight.at[2] = t->at[2];
    s->speed = 896;
}

void end_0609F118(Task *t)
{
    t->routine = 0;
}

/* starts what a list says; it is over when the first of them is */
void step_0609F12C(Group *t)
{
    Start *s = t->list;
    Group *b;

    switch (t->step) {
    case 0:
        if (s->routine) {
            t->first = (Group *)add_task(t, s->routine);
            t->first->list = (Start *)s->with;
        } else {
            t->routine = 0;
            break;
        }
        while ((++s)->routine) {
            b = (Group *)add_task(t, s->routine);
            b->list = (Start *)s->with;
        }
        t->step++;
        break;
    case 1:
        if ((t->first->routine != 0) == 1) t->is_over = t->first->is_over;
        else t->routine = 0;
        break;
    }
}

void init_0609F1AC(Flyer *t)
{
    int n;

    ram_06082940[0].shown++;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = 0;
    t->wait = 10;
    t->can_be_shot = 1;
    t->body = new_body();
    t->body->place.group = 2;
    n = add_child(0, t->body);          /* as in main/creature.c */
}

void draw_0609F214(Flyer *t)
{
    long *move;
    long parts, places, depths;
    short a[3];
    Matrix *m;
    int i;
    void **shape = ram_060C8044;

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    push_matrix();
    translate_top(t->at);
    rotate_top_y(a[1]);
    rotate_top_x(a[0]);
    rotate_top_z(a[2]);
    m = top_matrix;
    t->drawn_at[0] = (*m)[9];
    t->drawn_at[1] = (*m)[10];
    t->drawn_at[2] = (*m)[11];
    for (i = 0; t->drawn_at[2] > ram_060C804C[i]; i++, shape++) ;
    t->shape = *shape;
    move = t->move;
    parts = 0;
    places = 0;
    depths = t->depths;
    draw_0602374C(t->shape, &move, t->now, &parts, &places, &depths);
    pop_matrix();
}

void hit_0609F322(Flyer *t)
{
    Puff *p;

    if (t->body->is_hit) {
        if (t->body->hit.group != 0) {
            p = (Puff *)add_task(t, step_0609D7F2);
            p->at[0] = t->at[0];
            p->at[1] = t->at[1];
            p->at[2] = t->at[2];
        }
        {
            long *from = t->body->hit.at;

            t->blow[0] = from[0];
            t->blow[1] = from[1];
            t->blow[2] = from[2];
        }
        break_0609F46C(t);
    }
}

void step_0609F3A0(Flyer *t)
{
    add_to_layer(t->body, t->drawn_at);
    CAN_HIT(t, 4, 32)
    set_sphere(t->body, t->drawn_at, 1280);
    add_target(t, t->drawn_at, &t->can_be_shot, 0, t->drawn_at);
    show_on_radar(t->at, 374);
}

void end_0609F434(Flyer *t)
{
    ((long *)t)[0] = 0;
    free_body(t->body);
}

void break_0609F46C(Flyer *t)
{
    int n;
    Breaking *b = (Breaking *)add_task(t, step_0609F576);

    b->at[0] = t->at[0];
    b->at[1] = t->at[1];
    b->at[2] = t->at[2];
    b->speed[0] = t->blow[0] / 8;
    b->speed[1] = 0;
    b->speed[2] = t->blow[2] / 8;
    b->angle[0] = t->angle[0];
    b->angle[1] = t->angle[1];
    b->angle[2] = t->angle[2];
    ram_06082940[0].gone++;
    t->routine = 0;
    n = FREE_BODY(t->body);
}

void shoot_0609F508(Flyer *t, Aim *a)
{
    Shot *s = (Shot *)add_task(t, step_0609CE30);
    long d[3];

    d[0] = t->at[0] - a->from[0];
    d[1] = t->at[1] - a->from[1];
    d[2] = t->at[2] - a->from[2];
    aim_0601BF1C(d, a->speed, s->flight.step);
    s->speed = a->speed;
    s->flight.at[0] = t->at[0];
    s->flight.at[1] = t->at[1];
    s->flight.at[2] = t->at[2];
    s->step = 1;
}

/* it falls into the water in one piece */
void step_0609F576(Falling *t)
{
    Part *from = &ram_060C8054;
    Motion *m = (Motion *)t->at;
    long *move;
    long parts, places, depths;

    switch (t->step) {
    case 0:
        t->at[0] = ((Breaking *)t)->at[0];
        t->at[1] = ((Breaking *)t)->at[1];
        t->at[2] = ((Breaking *)t)->at[2];
        t->speed[0] += from->speed[0] + ram_0607CF48.speed[0];
        t->speed[1] += from->speed[1];
        t->speed[2] += from->speed[2] + ram_0607CF48.speed[2];
        t->pull[0] = from->pull[0];
        t->pull[1] = from->pull[1];
        t->pull[2] = from->pull[2];
        t->spin[0] = from->spin[0];
        t->spin[1] = from->spin[1];
        t->spin[2] = from->spin[2];
        t->step++;
    case 1:
        m->speed[0] += m->pull[0];
        m->speed[1] += m->pull[1];
        m->speed[2] += m->pull[2];
        m->at[0] += m->speed[0];
        m->at[1] += m->speed[1];
        m->at[2] += m->speed[2];
        t->angle[0] += t->spin[0];
        t->angle[1] += t->spin[1];
        t->angle[2] += t->spin[2];
        break;
    }
    if (m->at[1] > 0) {
        push_matrix();
        translate_top(m->at);
        rotate_top_xyz(t->angle);
        move = 0;
        parts = 0;
        places = 0;
        depths = 0;
        draw_0602374C((void *)0x29989c, &move, 0, &parts, &places, &depths);
        pop_matrix();
    } else {
        PUFF(t, step_0609D6A4, t->at)
        t->routine = 0;
        PLAY(24, 90)
    }
}

/* one that is only a picture */
void init_0609F74C(Spark *t)
{
    Moving *m = &t->moving;
    Moment *p;

    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = 0;
    t->can_be_shot = 1;
    t->body = new_body();
    t->body->place.group = 2;
    add_child(0, t->body);
    p = ram_060C893C;
    m->moments = p;
    m->count = 2;
    m->left = p->time;
    m->now = 0;
    m->mode = 136;
    m->colour = 0xf074;
    m->unknown_01 = 0;
    ram_06082940[0].shown++;
}

void draw_0609F7C0(Spark *t)
{
    Moving *moving = &t->moving;
    Matrix *m;

    push_matrix();
    translate_top(t->at);
    m = top_matrix;
    t->drawn_at[0] = (*m)[9];
    t->drawn_at[1] = (*m)[10];
    t->drawn_at[2] = (*m)[11];
    draw_moving(moving);
    pop_matrix();
    next_picture(moving);
}

void hit_0609F840(Spark *t)
{
    int n;

    if (t->body->is_hit) {
        if (t->body->hit.group != 0) PUFF(t, step_0609D7F2, t->at)
        ram_06082940[0].gone++;
        n = end_0609F938(t);
    }
}

void step_0609F88C(Spark *t)
{
    add_to_layer(t->body, t->drawn_at);
    CAN_HIT(t, 4, 32)
    set_sphere(t->body, t->drawn_at, 512);
    add_target(t, t->drawn_at, &t->can_be_shot, 0, t->drawn_at);
    show_on_radar(t->at, 374);
}

int end_0609F938(Spark *t)
{
    free_body(t->body);
    t->routine = 0;
}

#pragma inline(end_it)
static void end_it(Spark *t)
{
    free_body(t->body);
    t->routine = 0;
}

void break_0609F952(Spark *t)
{
    ram_06082940[0].gone++;
    end_it(t);
}

/* a boat: it goes down */
void init_0609F994(Boat *t)
{
    int n;

    if (t->unknown_1a) ram_06082940[0].shown++;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = 0;
    t->life[0] = 70;
    t->can_be_shot = 1;
    t->body = new_body();
    t->body->place.group = 2;
    n = add_child(0, t->body);
}

void draw_0609FA00(Boat *t)
{
    long *move;
    long parts, places, depths;
    short a[3];
    Matrix *m;

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    if (t->at[1] > 0) {
    push_matrix();
    translate_top(t->at);
    rotate_top_y(a[1]);
    rotate_top_x(a[0]);
    rotate_top_z(a[2]);
    m = top_matrix;
    t->drawn_at[0] = (*m)[9];
    t->drawn_at[1] = (*m)[10];
    t->drawn_at[2] = (*m)[11];
    move = 0;
    parts = 0;
    places = 0;
    depths = t->depths;
    draw_0602374C(ram_060C9414[t->now], &move, 0, &parts, &places, &depths);
    pop_matrix();
    } else {
        splash_0609FD60(t, t->now);
    }
}

void hit_0609FB00(Boat *t)
{
    Puff *p;

    if (t->shaken[0]) {
        if (++t->shaken[0] >= 4) t->shaken[0] = 0;
    }
    if (t->body->is_hit) {
        if ((t->life[0] -= t->body->hit.d) <= 0) {
            long *from;

            if (!(t->flags & 1 ? 1 : 0)) {
                t->hits = 3;
                t->unknown_1e = 0;
                t->flags |= 1;
            }
            from = t->body->hit.at;
            t->blow[0] = from[0];
            t->blow[1] = from[1];
            t->blow[2] = from[2];
        } else {
            p = (Puff *)add_task(t, step_0609D728);
            p->at[0] = t->at[0];
            p->at[1] = t->at[1];
            p->at[2] = t->at[2];
            t->shaken[0] = 1;
        }
    }
}

/* it can be hit as long as it is out of the water */
void step_0609FBB6(Boat *t)
{
    if (t->at[1] > 0) {
        add_to_layer(t->body, t->drawn_at);
        CAN_HIT(t, 4, 32)
        set_sphere(t->body, t->drawn_at, 3840);
        add_target(t, t->drawn_at, &t->can_be_shot, 0, t->drawn_at);
        show_on_radar(t->at, 374);
    } else t->body->is_hit = 0;
}

void end_0609FC90(Boat *t)
{
    ((long *)t)[0] = 0;
    free_body(t->body);
}

void break_0609FCAC(Boat *t)
{
    void *none = 0;
    int n;
    Body *own;
    Breaking *b = (Breaking *)add_task(t, step_0609FE6A);

    b->at[0] = t->at[0];
    b->at[1] = t->at[1];
    b->at[2] = t->at[2];
    b->angle[0] = t->angle[0];
    b->angle[1] = t->angle[1];
    b->angle[2] = t->angle[2];
    b->speed[0] = (long)none;
    b->speed[1] = (long)none;
    b->speed[2] = (long)none;
    PLAY(18, 80)
    ram_06082940[0].gone++;
    t->routine = (TaskRoutine)none;
    own = t->body;
    n = FREE_BODY(own);
}

/* three splashes, where it goes down */
void splash_0609FD60(Boat *t, short n)
{
    Puff *p;

    p = (Puff *)add_task(t, step_0609D602);
    p->at[0] = t->at[0] + ram_060C94BC[n];
    p->at[1] = 0;
    p->at[2] = t->at[2];
    p = (Puff *)add_task(t, step_0609D602);
    p->at[0] = t->at[0] + ram_060C94BC[n];
    p->at[1] = 0;
    p->at[2] = t->at[2] + -1280;
    p = (Puff *)add_task(t, step_0609D602);
    p->at[0] = t->at[0] + ram_060C94BC[n];
    p->at[1] = 0;
    p->at[2] = t->at[2] + 1280;
}

void shoot_0609FDF8(Boat *t)
{
    Rocket *r = (Rocket *)add_task(t, step_060A008E);

    PLAY(22, 80)
    r->at[0] = t->old_at[0];
    r->at[1] = t->old_at[1];
    r->at[2] = t->old_at[2];
    r->angle[0] = t->angle[0];
    r->angle[1] = t->angle[1];
    r->angle[2] = t->angle[2];
}

void step_0609FE6A(Sinking *t)
{
    Part *from = &ram_060C950C;
    Motion *m = (Motion *)t->at;
    long *move;
    long parts, places, depths;

    switch (t->step) {
    case 0:
        t->at[0] = ((Breaking *)t)->at[0];
        t->at[1] = ((Breaking *)t)->at[1];
        t->at[2] = ((Breaking *)t)->at[2];
        t->speed[0] += from->speed[0] + ram_0607CF48.speed[0];
        t->speed[1] += from->speed[1];
        t->speed[2] += from->speed[2] + ram_0607CF48.speed[2];
        t->pull[0] = from->pull[0];
        t->pull[1] = from->pull[1];
        t->pull[2] = from->pull[2];
        t->spin[0] = from->spin[0];
        t->spin[1] = from->spin[1];
        t->spin[2] = from->spin[2];
        t->step++;
    case 1:
        m->speed[0] += m->pull[0];
        m->speed[1] += m->pull[1];
        m->speed[2] += m->pull[2];
        m->at[0] += m->speed[0];
        m->at[1] += m->speed[1];
        m->at[2] += m->speed[2];
        t->angle[0] += t->spin[0];
        t->angle[1] += t->spin[1];
        t->angle[2] += t->spin[2];
        break;
    }
    if (m->at[1] > 0) {
        push_matrix();
        translate_top(m->at);
        rotate_top_y(t->angle[1]);
        rotate_top_x(t->angle[0]);
        rotate_top_z(t->angle[2]);
        move = 0;
        parts = 0;
        places = 0;
        depths = 0;
        draw_0602374C(ram_060C9544[t->now], &move, 0, &parts, &places, &depths);
        pop_matrix();
    } else {
        Rocket *r = (Rocket *)add_task(t, step_060A008E);

        r->at[0] = m->at[0];
        r->at[1] = m->at[1];
        r->at[2] = m->at[2];
        r->angle[0] = t->angle[0];
        r->angle[1] = t->angle[1];
        r->angle[2] = t->angle[2];
        t->routine = 0;
        PLAY(24, 90)
    }
    if (++t->now >= 20) t->now = 0;
}

/* one thing after the other, as its list has it */
void step_060A008E(Rocket *t)
{
    Going_off *g;
    Puff *p;

    switch (t->step) {
    case 0:
        t->left = 20;
        t->list = ram_060C95E4;
        t->step++;
    case 1:
        while (t->wait <= 0) {
            g = t->list;
            p = (Puff *)add_task(t, g->routine);
            p->at[0] = t->at[0] + g->by[0];
            p->at[1] = t->at[1];
            p->at[2] = t->at[2] + g->by[2];
            if (--t->left <= 0) {
                t->step++;
                break;
            }
            t->list++;
            t->wait = t->list->wait;
        }
        t->wait--;
        break;
    case 2:
        t->routine = 0;
        break;
    }
}

void one_more_060A013E(void)
{
    ram_06049F20.a++;
}

void one_less_060A0148(void)
{
    ram_06049F20.a--;
}

void shoot_060A0158(Flyer *t)
{
    Shot *s = (Shot *)add_task(t, step_0609CE30);

    s->flight.at[0] = t->at[0];
    s->flight.at[1] = t->at[1];
    s->flight.at[2] = t->at[2];
    s->speed = 640;
}

/* it opens and closes */
void init_060A0190(Gate *t)
{
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = 0;
    t->body = new_body();
    t->body->place.group = 2;
    add_child(0, t->body);
    t->out = 0;
    t->up = 0;
}

void draw_060A01E8(Gate *t)
{
    short a[3];
    Matrix *m;

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    push_matrix();
    translate_top(t->at);
    rotate_top_y(a[1]);
    rotate_top_x(a[0]);
    rotate_top_z(a[2]);
    m = top_matrix;
    t->drawn_at[0] = (*m)[9];
    t->drawn_at[1] = (*m)[10];
    t->drawn_at[2] = (*m)[11];
    DRAW(ram_060C9A4C[t->out], t)
    DRAW(ram_060C9A9C[t->up], t)
    pop_matrix();
}

void move_060A0316(Gate *t)
{
    if (t->now < 20) t->out = t->now;
    else if (t->now < 30) t->up = t->now - 20;
    else if (t->now < 40) t->up = 39 - t->now;
    else if (t->now < 60) t->out = 59 - t->now;
}

void nothing_060A0388(void)
{
}

void step_060A038C(Gate *t)
{
    int n;

    t->body->is_hit = 0;
    if (t->up > 3) {
        add_to_layer(t->body, t->drawn_at);
        CAN_HIT(t, 4, 32)
        set_sphere(t->body, t->drawn_at, 5120);
        n;
    }
}

void end_060A0424(Gate *t)
{
    free_body(t->body);
    t->routine = 0;
}

void break_060A043E(Gate *t)
{
    PUFF(t, step_0609D7F2, t->at)
    free_body(t->body);
    t->routine = 0;
}
