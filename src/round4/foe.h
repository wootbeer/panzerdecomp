/* What the small enemies of the fourth episode share: each kind has its own beginning, steps, look and end, called by the lists that
   main/puff.c goes through. */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct {
    ENEMY_AT
    short life[1], can_be_shot;            /* 14E */
    short own;                          /* 152 */
    Body body;                          /* 154 */
} Flyer;
typedef struct {
    ENEMY_AT
    short place, wait;                  /* 14E: how far it is along its lists */
} Leader;
/* the same thing where it is left to fall: how it gets faster, and how it turns */
typedef struct {
    char unknown_00[0x9c];
    long pull[3];
    char unknown_a8[0x40];
    long unknown_e8;
    char unknown_ec[22];
    short turn[3], spin[3];             /* 102 */
} Falls;
typedef struct { short a[2]; } Turn;
typedef struct { TASK Task *parent; long at[3], speed[3]; } Burst;
typedef struct {
    TASK
    Task *parent;
    short time, unknown_16;             /* 14 */
    long at[3], by[3], speed;           /* 18 */
    short angle[2];                     /* 34 */
    long unknown_38[6];
    Moving moving;                      /* 50 */
    long unknown_64[3], nearer, unknown_74;     /* 64: how much nearer it is drawn than it is */
    Body body;                          /* 78 */
} Shot;
typedef struct { TASK Task *parent; void *film; long unknown_18, at[3], speed[3]; } Remains;
typedef struct { long sine[0x400], cosine[0x1000]; } SineTable;     /* a turn is 1000h */
#define SINES ((SineTable *)0x200000)
long fixed_mul(long a, long b);
#define START_PUFF(list, n, mode_, colour_) ( \
    p->moving.moments = list, \
    p->moving.count = n, \
    p->moving.left = list->time, \
    p->moving.now = 0, \
    p->moving.mode = mode_, \
    p->moving.colour = colour_, \
    p->moving.unknown_01 = 0)
#define START_FLYER(what, lives, shot, group_) \
    t->angle[0] = 0; \
    t->angle[1] = 0; \
    t->angle[2] = 0; \
    t->shape = (void *)what; \
    t->move = 0; \
    t->unknown_144 = 0; \
    t->now = 0; \
    t->depths = 0; \
    t->life[0] = lives; \
    t->can_be_shot = shot; \
    t->body.place.group = group_; \
    n = add_child(0, &t->body);
#define CAN_BE_HIT(power, size) \
    add_to_layer(&t->body, t->drawn_at); \
    HARMS(&t->body, 4, power, t->from) \
    t->body.is_hit = 0; \
    t->body.tests = 1; \
    set_sphere(&t->body, t->drawn_at, size); \
    add_target(t, t->drawn_at, &t->can_be_shot, 0, t->drawn_at);
/* hit by the dragon or by a shot, it goes the same way */
#define GONE_IF_HIT \
    if (t->body.is_hit != 0) { \
        if (t->body.hit.group == 0) { \
        } else { \
        } \
        GO_ON(t, t->done = 3) \
    }
#define PUFF(type, p, step_, from) \
    p = (type *)add_task(t, step_); \
    p->at[0] = from[0]; \
    p->at[1] = from[1]; \
    p->at[2] = from[2];
#define DRAW { \
    long *move; \
    long parts, places, depths; \
    move = t->move; \
    parts = 0; \
    places = 0; \
    depths = t->depths; \
    draw_0602374C(t->shape, &move, t->now, &parts, &places, &depths); }
void mul_top(long *m);
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void angles_of(long *v, short *angles);
void aim_06015100(long *from, long *to, long *by);
void step_0601B678(Task *t), break_0601B748(Task *t), step_0601B890(Task *t);
extern long ram_0607FD10[], ram_0607FC20[];
