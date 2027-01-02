/* 0609DF30: what lies over the sea and moves with it, and the last small enemy, which can be heard while it is there */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { char unknown_00[32]; short bgon; char unknown_22[202]; short ccctl; char unknown_ee[26]; short ccrna; } Registers;
extern Registers *registers;
extern char which, changed;
typedef struct { TASK Task *parent; long unknown_14, x, y, second_x, second_y; short now, second; } Haze;
typedef struct {
    ENEMY_AT
    short life, can_be_shot;            /* 14E */
    short unknown_152;
    Body body;                          /* 154 */
    short count;                        /* 1D4 */
} Hummer;
typedef struct { TASK Task *parent; long unknown_14, at[3]; } Puff;
typedef struct { TASK Task *parent; char unknown_14[32]; long at[3]; } Splash;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[4], pull[3], unknown_48[3]; void *shape; } Piece;
extern short ram_060BB56C[16];
extern long ram_0604BF20[];             /* how many can be heard, of each sound that goes on */
void set_plane_place(long x, long y);
void step_06090F48(Task *t);
void step_0609100C(Task *t);
void step_0609127A(Task *t);
#define PLACE_PLANE(n, v) which = n; place_plane(v); which = 4;
#pragma inline(place_plane)
static void place_plane(long *v)
{
    set_plane_place(v[0], v[1]);
}
#define STOP(n) { \
    Sound *s = &sounds[first_sound--]; \
    s->what = n; \
    s->side = 2; \
    s->volume = 0; \
    sounds[first_sound].what = -1; \
}

/* two planes that go apart, while one gets fainter and the other comes */
void step_0609DF30(Haze *t)
{
    switch (t->step) {
    case 0:
        t->y = 0;
        t->second_y = 0;
        t->now = 0;
        t->second = 7;
        t->step++;
        break;
    case 1:
        break;
    }
    t->x += 0x80000;
    PLACE_PLANE(0, &t->x)
    t->second_x -= 0x110000;
    PLACE_PLANE(1, &t->second_x)
    registers->ccrna = ram_060BB56C[t->now] | ram_060BB56C[t->second] << 8;
    t->now = t->now + 1 & 15;
    t->second = t->second + 1 & 15;
}

void show_0609E004(Task *t)
{
    registers->ccctl = registers->ccctl & ~0x100, changed = 1;
    registers->bgon |= 1; changed = 1;
    registers->bgon |= 2; changed = 1;
    t->routine = 0;
}

void hide_0609E046(Task *t)
{
    registers->ccctl = registers->ccctl & ~0x100 | (1 ? 0x100 : 0), changed = 1;
    registers->bgon &= ~1, changed = 1;
    registers->bgon &= ~2, changed = 1;
    t->routine = 0;
}

void nothing_0609E094(Task *t)
{
}

void init_0609E098(Hummer *t)
{
    int n;

    t->shape = (void *)0x2eb1c8;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = 0;
    t->life = 1;
    t->can_be_shot = 1;
    t->body.place.group = 2;
    n = add_child(0, &t->body);
    t->count = 0;
    ram_06082940->shown++;
}

void step_0609E100(Hummer *t)
{
    if (++t->count >= t->time) {
        if (ram_0604BF20[0] == 0) PLAY(24, 127)
        ram_0604BF20[0]++;
        GO_ON(t, t->done++)
    }
}

#define HUMMER_CAN_HIT(power, size) { \
    Body *b; \
    add_to_layer(&t->body, t->drawn_at); \
    b = &t->body; \
    b->place.c = 4; \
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
    t->body.tests = 1; \
    set_sphere(&t->body, t->drawn_at, size); \
    add_target(t, t->drawn_at, &t->can_be_shot, 0, t->drawn_at); \
    show_on_radar(t->at, 374); }
#define HUMMER_HIT if (t->body.is_hit != 0 && t->body.hit.group == 1) GO_ON(t, t->done = 4)

void step_0609E184(Hummer *t)
{
    HUMMER_CAN_HIT(10, 1792)
}

void hit_0609E234(Hummer *t)
{
    HUMMER_HIT
}

#define PIECE(a, b, up, s) \
    p = (Piece *)add_task(t, step_0609127A); \
    p->at[0] = t->at[0]; \
    p->at[1] = t->at[1]; \
    p->at[2] = t->at[2]; \
    p->speed[0] = (hit[0] >> 2) + ram_0607CF48.speed[0] a; \
    p->speed[1] = up; \
    p->speed[2] = (hit[2] >> 2) + ram_0607CF48.speed[2] b; \
    p->pull[1] = -48; \
    p->shape = (void *)s;
void break_0609E26E(Hummer *t)
{
    long *hit;
    Puff *b;
    Piece *p;

    b = (Puff *)add_task(t, step_06090F48);
    PLAY(20, 127)
    if (--ram_0604BF20[0] == 0) STOP(24)
    b->at[0] = t->at[0];
    b->at[1] = t->at[1];
    b->at[2] = t->at[2];
    hit = t->body.hit.at;
    PIECE(, , 768, 0x2eb178)
    PIECE(+ 256, + 256, 640, 0x2eb188)
    PIECE(- 256, - 256, 640, 0x2eb198)
    PIECE(- 128, + 128, 640, 0x2eb1a8)
    PIECE(+ 128, - 128, 640, 0x2eb1b8)
    ram_06082940->gone++;
    t->routine = 0;
}

void go_0609E4D8(Hummer *t)
{
    if (--ram_0604BF20[0] == 0) STOP(24)
    t->routine = 0;
}

void splash_0609E514(Hummer *t)
{
    Splash *s = (Splash *)add_task(t, step_0609100C);

    s->at[0] = t->at[0];
    s->at[1] = t->at[1];
    s->at[2] = t->at[2];
}

int is_down_0609E550(Hummer *t)
{
    if (t->at[1] <= 0) return 1;
    return 0;
}

void fall_0609E562(Hummer *t)
{
    t->speed[1] += 204;
}

void nothing_0609E570(Hummer *t)
{
}
