/* 060A233E: six that come together: each has its way, then swings to and fro and shoots. */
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
extern Sound sounds[32];        /* waiting to be played; what -1: no more */
extern short last_sound, first_sound;
#define PLAY(n, loud) if (1) { \
    Sound *s = &sounds[last_sound++]; \
    s->what = n; \
    s->side = 0; \
    s->volume = loud; \
    sounds[last_sound].what = -1; \
}
typedef long Matrix[12];
extern Matrix *top_matrix;
Task *add_task(void *parent, void *routine);
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *at);
void rotate_top_xyz(short *angle);
int is_in_view(long width, long depth);
int share_06023208(void *shape);
int share_06023388(void *shape);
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
typedef struct {
    TASK
    char unknown_14[4];
    long number, state, now;            /* 18 */
    long shoots, wait;                  /* 24 */
    long at[3], speed[3];               /* 2C, 38 */
    char unknown_44[16];
    long pull[3];                       /* 54 */
    char unknown_60[4];
    short angle[3], unknown_6a;         /* 64 */
    long gun[3];                        /* 6C */
    long from[3];                       /* 78: where the group is */
    char unknown_84[44];
    long off[3], by[3], more[3];        /* B0, BC, C8 */
    char unknown_d4[20];
    long flies[1], left[1];             /* E8 */
    Body body;                          /* F0 */
    short can_be_shot, shaken, life[1], unknown_176; /* 170 */
} One;
typedef struct { TASK char unknown_14[4]; long number, count; } Flock;
typedef struct { TASK char unknown_14[84]; long at[3]; } Flash;    /* 68 */
typedef struct { long a, shown, gone; } Counts;
typedef struct { char unknown_00[20]; long at[3]; char unknown_20[24]; long back; } Way;
typedef void (*Doing)(One *);
extern Counts ram_06082940[8];
extern Way ram_0607CF48;
extern long ram_0607FB70[3];
extern Doing ram_060CAD38[6], ram_060CAD50[6];
void step_0601B678(Task *t);
void break_0601B748(Task *t);
void step_0601D070(Task *t);
void fly_060A32A8(One *t);
void draw_060A2B44(One *t);
void angles_of(long *d, short *angle);
void rotate_top_y(short a);
void show_on_radar(long *at, int picture);
#define PUT(t, step_, from) { \
    Puff *p = (Puff *)add_task(t, step_); \
    p->at[0] = (from)[0]; \
    p->at[1] = (from)[1]; \
    p->at[2] = (from)[2]; }
void draw_0602374C(void *shape, void *move, int n, void *parts, void *places, void *depths);
int add_target(void *t, long *at, short *can_be_shot, int n, long *place);
void step_0601C184(Task *t);
void step_060A233E(One *t);

void step_060A233E(One *t)
{
    Flash *f;
    long *hit;
    long d[3];

    switch (t->step) {
    case 0:
        ram_06082940[0].shown++;
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->life[0] = 12;
        t->step++;
    case 1:
        if (t->body.is_hit) {
            hit = t->body.touched;
            switch (t->body.hit.c) {
            case 0:
                t->life[0] -= 6;
                break;
            case 6:
                t->life[0] -= 30;
                break;
            }
            if (t->life[0] <= 0) {
                ram_06082940[0].gone++;
                t->step = 2;
            } else {
                f = (Flash *)add_task(t, step_0601D070);
                f->at[0] = hit[0];
                f->at[1] = hit[1];
                f->at[2] = hit[2];
            }
        }
        fly_060A32A8(t);
        ram_060CAD38[t->number](t);
        ram_060CAD50[t->number](t);
        push_matrix();
        t->gun[0] = t->from[0] + t->at[0];
        t->gun[1] = t->from[1] + t->at[1];
        t->gun[2] = t->from[2] + t->at[2];
        translate_top(t->gun);
        d[0] = ram_0607FB70[0] - t->gun[0];
        d[1] = ram_0607FB70[1] - t->gun[1];
        d[2] = ram_0607FB70[2] - t->gun[2];
        angles_of(d, t->angle);
        rotate_top_y(t->angle[1]);
        draw_060A2B44(t);
        pop_matrix();
        show_on_radar(t->gun, 374);
        if (++t->shaken >= 31) t->shaken = 0;
        if (t->parent->routine == 0) t->routine = 0;
        break;
    case 2:
        PUT(t, step_0601B678, t->gun)
        PUT(t, break_0601B748, t->gun)
        PLAY(20, 127)
        t->step = 4;
        break;
    case 3:
        t->step = 4;
        break;
    case 4:
        ((Flock *)t->parent)->count--;
        t->routine = 0;
        break;
    }
}

void move_060A25AA(One *t)
{
    switch (t->state) {
    case 0:
        t->at[0] = ((long *)0x28e880)[t->now];
        t->at[1] = ((long *)0x28ea10)[t->now];
        t->at[2] = ((long *)0x28eba0)[t->now];
        if (++t->now >= 100) {
            t->now = 0;
            t->state++;
        }
        break;
    case 1:
        t->speed[0] = 12;
        t->speed[1] = 0;
        t->speed[2] = 0;
        t->pull[0] = -7;
        t->pull[1] = 0;
        t->pull[2] = 0;
        t->state++;
    case 2:
        t->speed[0] += t->pull[0];
        t->speed[1] += t->pull[1];
        t->speed[2] += t->pull[2];
        t->at[0] += t->speed[0];
        t->at[1] += t->speed[1];
        t->at[2] += t->speed[2];
        if (t->speed[0] > 192 || t->speed[0] < -192) {
            t->pull[0] *= -1;
            break;
        }
    }
}

void move_060A2696(One *t)
{
    switch (t->state) {
    case 0:
        t->at[0] = ((long *)0x28f690)[t->now];
        t->at[1] = ((long *)0x28f820)[t->now];
        t->at[2] = ((long *)0x28f9b0)[t->now];
        if (++t->now >= 100) {
            t->now = 0;
            t->state++;
        }
        break;
    case 1:
        t->speed[0] = 12;
        t->speed[1] = 0;
        t->speed[2] = 0;
        t->pull[0] = -8;
        t->pull[1] = 0;
        t->pull[2] = 0;
        t->state++;
    case 2:
        t->speed[0] += t->pull[0];
        t->speed[1] += t->pull[1];
        t->speed[2] += t->pull[2];
        t->at[0] += t->speed[0];
        t->at[1] += t->speed[1];
        t->at[2] += t->speed[2];
        if (t->speed[0] > 256 || t->speed[0] < -256) {
            t->pull[0] *= -1;
            break;
        }
    }
}

void move_060A2782(One *t)
{
    switch (t->state) {
    case 0:
        t->at[0] = ((long *)0x28ed30)[t->now];
        t->at[1] = ((long *)0x28eec0)[t->now];
        t->at[2] = ((long *)0x28f050)[t->now];
        if (++t->now >= 100) {
            t->now = 0;
            t->state++;
        }
        break;
    case 1:
        t->speed[0] = -12;
        t->speed[1] = 0;
        t->speed[2] = 0;
        t->pull[0] = 8;
        t->pull[1] = 0;
        t->pull[2] = 0;
        t->state++;
    case 2:
        t->speed[0] += t->pull[0];
        t->speed[1] += t->pull[1];
        t->speed[2] += t->pull[2];
        t->at[0] += t->speed[0];
        t->at[1] += t->speed[1];
        t->at[2] += t->speed[2];
        if (t->speed[0] > 256 || t->speed[0] < -256) {
            t->pull[0] *= -1;
            break;
        }
    }
}

void move_060A286E(One *t)
{
    switch (t->state) {
    case 0:
        t->at[0] = ((long *)0x28f1e0)[t->now];
        t->at[1] = ((long *)0x28f370)[t->now];
        t->at[2] = ((long *)0x28f500)[t->now];
        if (++t->now >= 100) {
            t->now = 0;
            t->state++;
        }
        break;
    case 1:
        t->speed[0] = 12;
        t->speed[1] = 0;
        t->speed[2] = 0;
        t->pull[0] = -5;
        t->pull[1] = 0;
        t->pull[2] = 0;
        t->state++;
    case 2:
        t->speed[0] += t->pull[0];
        t->speed[1] += t->pull[1];
        t->speed[2] += t->pull[2];
        t->at[0] += t->speed[0];
        t->at[1] += t->speed[1];
        t->at[2] += t->speed[2];
        if (t->speed[0] > 153 || t->speed[0] < -153) {
            t->pull[0] *= -1;
            break;
        }
    }
}

void move_060A295A(One *t)
{
    switch (t->state) {
    case 0:
        t->at[0] = ((long *)0x28fb40)[t->now];
        t->at[1] = ((long *)0x28fcd0)[t->now];
        t->at[2] = ((long *)0x28fe60)[t->now];
        if (++t->now >= 100) {
            t->now = 0;
            t->state++;
        }
        break;
    case 1:
        t->speed[0] = -12;
        t->speed[1] = 0;
        t->speed[2] = 0;
        t->pull[0] = 5;
        t->pull[1] = 0;
        t->pull[2] = 0;
        t->state++;
    case 2:
        t->speed[0] += t->pull[0];
        t->speed[1] += t->pull[1];
        t->speed[2] += t->pull[2];
        t->at[0] += t->speed[0];
        t->at[1] += t->speed[1];
        t->at[2] += t->speed[2];
        if (t->speed[0] > 153 || t->speed[0] < -153) {
            t->pull[0] *= -1;
            break;
        }
    }
}

void move_060A2A46(One *t)
{
    switch (t->state) {
    case 0:
        t->at[0] = ((long *)0x28fff0)[t->now];
        t->at[1] = ((long *)0x290180)[t->now];
        t->at[2] = ((long *)0x290310)[t->now];
        if (++t->now >= 100) {
            t->now = 0;
            t->state++;
        }
        break;
    case 1:
        t->speed[0] = -12;
        t->speed[1] = 0;
        t->speed[2] = 0;
        t->pull[0] = 7;
        t->pull[1] = 0;
        t->pull[2] = 0;
        t->state++;
    case 2:
        t->speed[0] += t->pull[0];
        t->speed[1] += t->pull[1];
        t->speed[2] += t->pull[2];
        t->at[0] += t->speed[0];
        t->at[1] += t->speed[1];
        t->at[2] += t->speed[2];
        if (t->speed[0] > 192 || t->speed[0] < -192) {
            t->pull[0] *= -1;
            break;
        }
    }
}

#pragma inline(can_hit)
static void can_hit(Body *b, int kind, int power, long *from)
{
    int how;

    if (kind == 0) how = 4;
    else if (kind == 1) how = 6;
    else if (kind == 2) how = 8;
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

void draw_060A2B44(One *t)
{
    long seen[3];
    long *move;
    long parts, places, depths;
    Matrix *m = top_matrix;

    seen[0] = (*m)[9];
    seen[1] = (*m)[10];
    seen[2] = (*m)[11];
    add_to_layer(&t->body, seen);
    can_hit(&t->body, 0, 30, 0);
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_sphere(&t->body, seen, 1280);
    add_target(t, t->gun, &t->can_be_shot, 0, seen);
    if ((*top_matrix)[11] < 17920) {
        move = (long *)0x28e808;
        parts = 0;
        places = 0;
        depths = 0;
        draw_0602374C((void *)0x28e44c, &move, t->shaken, &parts, &places, &depths);
    } else if (is_in_view(*(long *)0x28e468, *(long *)0x28e464)) share_06023208((void *)0x28e6d4);
}

#define SHOOT(t) { \
    Shot *s = (Shot *)add_task(t, step_0601C184); \
    s->at[0] = t->gun[0]; \
    s->at[1] = t->gun[1]; \
    s->at[2] = t->gun[2]; \
    s->speed = 512; \
    PLAY(22, 127) }

void shoot_060A2C48(One *t)
{
    switch (t->shoots) {
    case 0:
        t->wait = 384;
        t->shoots++;
    case 1:
        if (--t->wait <= 0) {
            t->shoots++;
            t->wait = 8;
            SHOOT(t)
        }
        break;
    case 2:
        if (--t->wait <= 0) {
            t->shoots++;
            SHOOT(t)
        }
        break;
    case 3:
        break;
    }
}

void shoot_060A2D54(One *t)
{
    switch (t->shoots) {
    case 0:
        t->wait = 368;
        t->shoots++;
    case 1:
        if (--t->wait <= 0) {
            t->shoots++;
            t->wait = 8;
            SHOOT(t)
        }
        break;
    case 2:
        if (--t->wait <= 0) {
            t->shoots++;
            SHOOT(t)
        }
        break;
    case 3:
        break;
    }
}

void shoot_060A2E60(One *t)
{
    switch (t->shoots) {
    case 0:
        t->wait = 360;
        t->shoots++;
    case 1:
        if (--t->wait <= 0) {
            t->shoots++;
            t->wait = 8;
            SHOOT(t)
        }
        break;
    case 2:
        if (--t->wait <= 0) {
            t->shoots++;
            SHOOT(t)
        }
        break;
    case 3:
        break;
    }
}

void shoot_060A2F78(One *t)
{
    switch (t->shoots) {
    case 0:
        t->wait = 344;
        t->shoots++;
    case 1:
        if (--t->wait <= 0) {
            t->shoots++;
            t->wait = 8;
            SHOOT(t)
        }
        break;
    case 2:
        if (--t->wait <= 0) {
            t->shoots++;
            SHOOT(t)
        }
        break;
    case 3:
        break;
    }
}

void shoot_060A3084(One *t)
{
    switch (t->shoots) {
    case 0:
        t->wait = 336;
        t->shoots++;
    case 1:
        if (--t->wait <= 0) {
            t->shoots++;
            t->wait = 8;
            SHOOT(t)
        }
        break;
    case 2:
        if (--t->wait <= 0) {
            t->shoots++;
            SHOOT(t)
        }
        break;
    case 3:
        break;
    }
}

void shoot_060A3190(One *t)
{
    switch (t->shoots) {
    case 0:
        t->wait = 320;
        t->shoots++;
    case 1:
        if (--t->wait <= 0) {
            t->shoots++;
            t->wait = 8;
            SHOOT(t)
        }
        break;
    case 2:
        if (--t->wait <= 0) {
            t->shoots++;
            SHOOT(t)
        }
        break;
    case 3:
        break;
    }
}

/* where the group flies: past, then beside the dragon */
void fly_060A32A8(One *t)
{
    Way *w = &ram_0607CF48;
    long back;

    switch (t->flies[0]) {
    case 0:
        t->left[0] = 93;
        t->from[0] = -62720;
        t->from[1] = 42240;
        t->from[2] = -1082880;
        t->flies[0]++;
    case 1:
        if (--t->left[0] <= 0) t->flies[0]++;
        t->from[2] += w->back;
        break;
    case 2:
        t->left[0] = 380;
        t->off[0] = t->from[0] - w->at[0];
        t->off[1] = t->from[1] - w->at[1];
        t->off[2] = t->from[2] - w->at[2];
        t->by[0] = -57;
        t->by[1] = 0;
        t->by[2] = 19;
        t->flies[0]++;
    case 3:
        if (--t->left[0] <= 0) t->flies[0]++;
        if (t->off[0] < -5120 || t->off[0] > 5120) {
            t->by[0] *= -1;
            t->by[2] *= -1;
        }
        t->off[0] += t->by[0];
        t->off[1] += t->by[1];
        t->off[2] += t->by[2];
        t->from[0] = t->off[0] + w->at[0];
        t->from[1] = t->off[1] + w->at[1];
        t->from[2] = t->off[2] + w->at[2];
        break;
    case 4:
        break;
    }
}

void add_060A340A(Flock *t)
{
    One *o;
    int i;

    t->count = 6;
    for (i = 0; i < t->count; i++) {
        o = (One *)add_task(t, step_060A233E);
        o->number = i;
    }
}
