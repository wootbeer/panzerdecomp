/* 060923F2: a large one, and the small ones that come out of it */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct {
    ENEMY_AT
    short life, can_be_shot;            /* 14E */
    short unknown_152;
    Body body;                          /* 154 */
} Small;
typedef struct {
    TASK
    Task *parent;
    void *look;                         /* 14 */
    long unknown_18;
    long at[3], by[3];                  /* 1C */
    long speed;                         /* 34 */
    short angle[2];                     /* 38 */
} Shot;
typedef struct { long sine[0x400], cosine[0x1000]; } SineTable;     /* a turn is 1000h */
#define SINES ((SineTable *)0x200000)
/* the same product, called through a pointer: that alone exchanges the registers of its address and the table's */
#define MULTIPLY ((long (*)(long, long))fixed_mul)
#define START_SHOT(multiply, step, size, x, y) \
    s = (Shot *)add_task(t, step); \
    s->at[0] = t->at[0]; \
    s->at[1] = t->at[1]; \
    s->at[2] = t->at[2]; \
    s->speed = size; \
    s->angle[0] = x; \
    s->angle[1] = y; \
    s->by[1] = multiply(s->speed, SINES->sine[s->angle[0] & 4095]); \
    n = multiply(s->speed, SINES->cosine[s->angle[0] & 4095]); \
    s->by[0] = multiply(n, SINES->sine[s->angle[1] & 4095]); \
    s->by[2] = multiply(n, SINES->cosine[s->angle[1] & 4095]); \
    s->by[0] += ram_0607CF48.speed[0]; \
    s->by[1] += ram_0607CF48.speed[1]; \
    s->by[2] += ram_0607CF48.speed[2];
#define SMALL_CAN_HIT(how, power) { \
    Body *b; \
    b = &t->body; \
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
    t->body.is_hit = 0; \
    t->body.tests = 1; }
#define COME_FROM_PARENT \
    t->old_at[0] = ((Small *)t->parent)->old_at[0]; \
    t->old_at[1] = ((Small *)t->parent)->old_at[1]; \
    t->old_at[2] = ((Small *)t->parent)->old_at[2];
typedef struct {
    ENEMY_AT
    short size;                         /* 14E */
    short own[2], unknown_154, can_be_shot;     /* 150 */
    Body body;                          /* 158 */
} Egg;
typedef struct {
    TASK
    Task *parent;
    long at[3], speed[3];               /* 14 */
    long unknown_2c[8];
    Moving moving;                      /* 4C */
    long unknown_60[3], nearer;         /* 60 */
} Puff;
#define START_PUFF(list, n, mode_, colour_) ( \
    p->moving.moments = list, \
    p->moving.count = n, \
    p->moving.left = list->time, \
    p->moving.now = 0, \
    p->moving.mode = mode_, \
    p->moving.colour = colour_, \
    p->moving.unknown_01 = 0)
extern char ram_060B45B8[];
extern char ram_060B45CC[];
extern char ram_060B45E0[];
extern char ram_060B45F4[];
extern long ram_060B4608[4][3];
extern short ram_060B4464[4][2];
void add_06092F84(void *t, long *at, long *speed);
void add_06092FF8(void *t);
void angles_of(long *v, short *angles);
void step_0601B890(Task *t);
void step_0601BFFC(Task *t);
extern char ram_060B3898[];
extern Moment ram_060B469C[], ram_060B47B4[];
void step_0601B678(Task *t), break_0601B748(Task *t), step_0601B890(Task *t), step_0601BFFC(Task *t);
void step_060931DA(Puff *t), step_06093062(Puff *t);

/* the large one itself goes ahead of the dragon, along lists of its own */
typedef struct {
    ENEMY_AT
    short place, wait;                  /* 14E */
} Leader;
#define AHEAD_X ((long *)0x282f00)
#define AHEAD_Y ((long *)0x283130)
#define AHEAD_Z ((long *)0x283360)
#define AHEAD_LEAN ((short *)0x283590)
void init_060923D0(Leader *t)
{
    t->shape = (void *)0x2821d8;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = 0;
    t->place = 0;
    t->wait = 0;
}

void wait_060923F2(Egg *t)
{
    if (++t->own[0] >= t->time) {
        GO_ON(t, t->done++)
    }
}

void step_06092434(Leader *t)
{
    Motion *m = (Motion *)t->old_at;

    m->at[0] = ram_0607FB70[0] + AHEAD_X[t->place];
    m->at[1] = ram_0607FB70[1] + AHEAD_Y[t->place];
    m->at[2] = ram_0607FB70[2] + AHEAD_Z[t->place];
    push_matrix();
    translate_top(m->at);
    rotate_top_z((short)-AHEAD_LEAN[t->place]);
    rotate_top_y(0x800);
    {
        long *move;
        long parts, places, depths;

        move = t->move;
        parts = 0;
        places = 0;
        depths = t->depths;
        draw_0602374C(t->shape, &move, t->now, &parts, &places, &depths);
    }
    pop_matrix();
    if (++t->place >= 140) t->place = 139;
}

void init_0609252C(Egg *t)
{
    int n;

    t->shape = 0;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->unknown_146 = 60;
    t->depths = 0;
    t->size = 256;
    t->own[0] = 0;
    t->can_be_shot = 1;
    t->body.place.group = 2;
    n = add_child(0, &t->body);
}

void step_0609257C(Egg *t)
{
    add_to_layer(&t->body, t->drawn_at);
    SMALL_CAN_HIT(4, 32)
    set_sphere(&t->body, t->drawn_at, 2560);
    t->can_be_shot &= ~4;
    add_target(t, t->drawn_at, &t->can_be_shot, 0, t->drawn_at);
    show_on_radar(t->at, 375);
}

void hit_06092624(Egg *t)
{
    if (t->body.is_hit != 0) {
        switch (t->body.hit.group) {
        case 0:
            break;
        case 1:
            switch (t->body.hit.c) {
            case 0:
                break;
            case 6:
                t->move = (long *)0x285ac0;
                t->unknown_146 = 30;
                t->now = 0;
                t->drawn |= 8;
                PLAY(31, 127)
                break;
            }
            break;
        }
    }
    if (t->move == (long *)0x285ac0 && t->now >= 29) {
        t->move = (long *)0x2852ec;
        t->unknown_146 = 60;
        t->now = 0;
        t->drawn &= ~8;
    }
}

void break_060926FC(Egg *t)
{
    Motion *m = (Motion *)t->old_at;
    Puff *p;

    p = (Puff *)add_task(t, step_0601B678);
    p->at[0] = m->at[0];
    p->at[1] = m->at[1];
    p->at[2] = m->at[2];
    p = (Puff *)add_task(t, break_0601B748);
    p->at[0] = m->at[0];
    p->at[1] = m->at[1];
    p->at[2] = m->at[2];
    PLAY(16, 127)
    t->routine = 0;
}

/* up and down, once in 32 pictures */
void swing_06092788(Small *t)
{
    short a = ((t->age + t->time * 2) & 31) << 12 >> 5;

    *(long *)&t->unknown_102[22] = fixed_mul(1280, SINES->sine[a & 4095]);
    t->swing[0] = fixed_mul(113, SINES->sine[a & 4095]);
}

void go_060927EE(Small *t)
{
    GO_ON(t, t->done = 3)
}

void shoot_06092824(Small *t)
{
    Shot *s;
    long n;

    START_SHOT(MULTIPLY, step_0601B890, 1280, -t->angle[0], t->angle[1])
    s->look = ram_060B3898;
    PLAY(32, 127)
}

/* at the dragon */
void shoot_06092944(Small *t)
{
    Shot *s;
    long n;
    long d[3];
    short a[3];

    d[0] = ram_0607FB70[0] - t->at[0];
    d[1] = ram_0607FB70[1] - t->at[1];
    d[2] = ram_0607FB70[2] - t->at[2];
    angles_of(d, a);
    START_SHOT(fixed_mul, step_0601BFFC, 1280, a[0], a[1])
    PLAY(32, 127)
}

/* past the dragon, on one of four sides */
void shoot_06092A94(Small *t, long i)
{
    Shot *s;
    long n;
    long d[3];
    short a[3];

    d[0] = ram_0607FB70[0] - t->at[0];
    d[1] = ram_0607FB70[1] - t->at[1];
    d[2] = ram_0607FB70[2] - t->at[2];
    angles_of(d, a);
    a[0] += ram_060B4464[i & 3][0];
    a[1] += ram_060B4464[i & 3][1];
    START_SHOT(fixed_mul, step_0601BFFC, 1024, a[0], a[1])
    PLAY(32, 127)
}

void puff_06092C1A(Small *t)
{
    add_06092FF8(t);
}

void add_06092C1E(Task *t, long i)
{
    switch (i) {
    case 0:
        add_06015C7C(t, ram_060B45B8);
        break;
    case 1:
        add_06015C7C(t, ram_060B45CC);
        break;
    case 2:
        add_06015C7C(t, ram_060B45E0);
        break;
    case 3:
        add_06015C7C(t, ram_060B45F4);
        break;
    }
}

void init_06092C70(Small *t)
{
    t->shape = (void *)0x2849d8;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->unknown_146 = 0;
    t->depths = 0;
    t->life = 1;
    t->can_be_shot = 1;
    t->body.place.group = 2;
    add_child(0, &t->body);
    COME_FROM_PARENT
    PLAY(29, 127)
}

void step_06092D20(Small *t)
{
    if (t->body.is_hit == 0) {
        add_to_layer(&t->body, t->drawn_at);
        SMALL_CAN_HIT(4, 10)
        set_sphere(&t->body, t->drawn_at, 1280);
        show_on_radar(t->at, 374);
    }
    if (t->at[1] <= 0) GO_ON(t, t->done = 2)
}

void hit_06092DE4(Small *t)
{
    if (t->body.is_hit != 0) {
        switch (t->body.hit.group) {
        case 0:
            GO_ON(t, t->done++)
            break;
        case 1:
            switch (t->body.hit.c) {
            case 0:
                GO_ON(t, t->done++)
                break;
            case 6:
                GO_ON(t, t->done++)
                break;
            }
            break;
        }
    }
}

/* smoke behind it every second picture */
void trail_06092E86(Small *t)
{
    if (t->unknown_1e > 6 && !(t->age & 1)) add_06092F84(t, t->at, 0);
}

/* turned away from the way it goes */
void turn_06092EAA(Small *t)
{
    long d[3];
    struct { short x, y, z; } a;

    d[0] = t->speed[0] - ram_0607CF48.speed[0];
    d[1] = t->speed[1] - ram_0607CF48.speed[1];
    d[2] = t->speed[2] - ram_0607CF48.speed[2];
    angles_of(d, (short *)&a);
    t->angle[0] = 0;
    t->angle[1] = a.y;
    t->angle[2] = 0;
}

void break_06092F0C(Small *t)
{
    long *v = ram_060B4608[0];

    add_06092F84(t, t->at, v);
    add_06092F84(t, t->at, v + 3);
    add_06092F84(t, t->at, v + 6);
    add_06092F84(t, t->at, v + 9);
    PLAY(30, 127)
    t->routine = 0;
}

void add_06092F84(void *t, long *at, long *speed)
{
    Puff *p = (Puff *)add_task(t, step_060931DA);

    START_PUFF(ram_060B469C, 10, 136, 0xf238);
    p->speed[0] = ram_0607CF48.speed[0];
    p->speed[1] = ram_0607CF48.speed[1];
    p->speed[2] = ram_0607CF48.speed[2];
    p->at[0] = at[0];
    p->at[1] = at[1];
    p->at[2] = at[2];
    p->nearer = 0;
}

void add_06092FF8(void *t)
{
    Puff *p = (Puff *)add_task(t, step_06093062);

    START_PUFF(ram_060B47B4, 20, 139, 0xf258);
    p->nearer = -2560;
    PLAY(28, 127)
}
