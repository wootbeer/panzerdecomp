/* 06098058: smaller ones that fly: a light, two that go over the water, and a rider with what it rides on */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct {
    ENEMY_AT
    char unknown_14e[2];
    Moving moving;                      /* 150 */
    char unknown_164[12];
    short own[2];                       /* 170 */
} Light;
typedef struct {
    ENEMY_AT
    short life, can_be_shot;            /* 14E */
    short unknown_152;
    Body body;                          /* 154 */
    short own[2];                       /* 1D4: what a kind keeps for itself: how it swings, how long it has been there */
} Flyer;
typedef struct { TASK Task *parent; long unknown_14, at[3]; } Puff;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[4], pull[3], unknown_48[3]; void *shape; } Piece;
typedef struct { char unknown_00[348]; long state; long matrix[12]; } Mount;
typedef struct { long sine[0x400], cosine[0x1000]; } SineTable;     /* a turn is 1000h */
#define SINES ((SineTable *)0x200000)->sine
typedef struct { long unknown_00[8]; void *piece; } Shape;
extern Moment ram_060B7E4C[];
extern Shape *ram_060BADA4[], *ram_060BADF4[], *ram_060BAE94[], *ram_060BAE44[];
extern long ram_060BAEE4[3], ram_0607FD10[12];
void step_06090F48(Task *t);
void step_060910DA(Task *t);
void step_06091184(Task *t);
void step_0609127A(Task *t);
void push_this_matrix(long *m);
void angles_of(long *v, short *angles);

void init_06098058(Light *t)
{
    Moving *m = &t->moving;
    Moment *p = ram_060B7E4C;

    START_MOVING(m, 2, 136, 0xf0ec)
    t->own[1] = 0;
}

void step_06098080(Light *t)
{
    if (++t->own[1] >= t->time) GO_ON(t, t->done++)
}

void draw_060980C8(Light *t)
{
    Moving *m = &t->moving;

    push_matrix();
    translate_top(t->at);
    draw_moving(m);
    next_picture(m);
    pop_matrix();
}

void swing_060980FC(Light *t)
{
    *(long *)&t->unknown_102[22] = SINES[t->own[0] & 4095] * 1536 >> 16;
    t->own[0] += 227;
}

#define START_FLYER \
    t->move = 0; \
    t->unknown_144 = 0; \
    t->now = 0; \
    t->depths = 0; \
    t->life = 1; \
    t->can_be_shot = 1; \
    t->own[0] = 0; \
    t->own[1] = 0;
#define FLYER_CAN_HIT(power) { \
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
    set_sphere(&t->body, t->drawn_at, 1024); \
    add_target(t, t->drawn_at, &t->can_be_shot, 0, t->drawn_at); \
    show_on_radar(t->at, 374); }
#define FLYER_HIT if (t->body.is_hit != 0 && t->body.hit.group == 1) GO_ON(t, t->done = 4)
#define PIECE(a, up, s) \
    p = (Piece *)add_task(t, step_06091184); \
    p->at[0] = t->at[0]; \
    p->at[1] = t->at[1]; \
    p->at[2] = t->at[2]; \
    p->speed[0] = (hit[0] >> 2) + ram_0607CF48.speed[0] a; \
    p->speed[1] = up; \
    p->speed[2] = (hit[2] >> 2) + ram_0607CF48.speed[2] a; \
    p->pull[1] = -48; \
    p->shape = (void *)s;
#define DRAW_FLYER(shapes) { \
    long *move; \
    long parts, places, depths; \
    Matrix *m; \
    m = top_matrix; \
    t->drawn_at[0] = (*m)[9]; \
    t->drawn_at[1] = (*m)[10]; \
    t->drawn_at[2] = (*m)[11]; \
    move = 0; \
    parts = 0; \
    places = 0; \
    depths = 0; \
    draw_0602374C(shapes[t->now], &move, 0, &parts, &places, &depths); \
    pop_matrix(); }

void init_06098288(Flyer *t)
{
    int n;

    t->shape = (void *)0x2a2bc8;
    START_FLYER
    ram_06082940->shown++;
    t->body.place.group = 2;
    n = add_child(0, &t->body);
}

void step_060982DE(Flyer *t)
{
    if (++t->own[1] >= t->time) GO_ON(t, t->done++)
}

void step_0609832C(Flyer *t)
{
    FLYER_CAN_HIT(30)
}

void hit_060983DC(Flyer *t)
{
    FLYER_HIT
}

void break_06098416(Flyer *t)
{
    long *hit;
    Puff *b;
    Piece *p;

    b = (Puff *)add_task(t, step_06090F48);
    PLAY(18, 127)
    b->at[0] = t->at[0];
    b->at[1] = t->at[1];
    b->at[2] = t->at[2];
    hit = t->body.hit.at;
    PIECE(, 768, 0x2a2b98)
    PIECE(+ 256, 640, 0x2a2ba8)
    PIECE(- 256, 640, 0x2a2bb8)
    ram_06082940->gone++;
    t->routine = 0;
}

void swing_060985A0(Flyer *t)
{
    *(long *)&t->unknown_102[22] = SINES[t->own[0] & 4095] * 256 >> 16;
    t->own[0] += 170;
}

int is_passed_060985C6(Flyer *t)
{
    if (t->at[2] >= ram_0607FB70[2]) return 1;
    return 0;
}

void nothing_060985F0(Flyer *t)
{
}

void init_060985F4(Flyer *t)
{
    int n;

    START_FLYER
    ram_06082940->shown++;
    t->body.place.group = 2;
    n = add_child(0, &t->body);
}

void step_06098644(Flyer *t)
{
    if (++t->own[1] >= t->time) GO_ON(t, t->done++)
}

void step_06098690(Flyer *t)
{
    FLYER_CAN_HIT(30)
}

void hit_06098740(Flyer *t)
{
    FLYER_HIT
}

void draw_0609877A(Flyer *t)
{
    short a[3];

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    push_matrix();
    translate_top(t->at);
    rotate_top_y(a[1]);
    rotate_top_x(a[0]);
    rotate_top_z(a[2]);
    DRAW_FLYER(ram_060BADA4)
}

void draw_06098864(Flyer *t)
{
    short a[3];

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    push_matrix();
    translate_top(t->at);
    rotate_top_y(a[1]);
    rotate_top_x(a[0]);
    rotate_top_z(a[2]);
    DRAW_FLYER(ram_060BADF4)
}

void swing_0609894C(Flyer *t)
{
    *(long *)&t->unknown_102[22] = SINES[t->own[0] & 4095] * 768 >> 16;
    t->own[0] += 68;
}

void break_06098978(Flyer *t)
{
    Puff *b;

    b = (Puff *)add_task(t, step_06090F48);
    PLAY(18, 127)
    b->at[0] = t->at[0];
    b->at[1] = t->at[1];
    b->at[2] = t->at[2];
    ram_06082940->gone++;
    t->routine = 0;
}

/* three splashes round the place */
void splash_060989F0(Flyer *t)
{
    Puff *b;

    b = (Puff *)add_task(t, step_060910DA);
    b->at[0] = t->at[0] - 256;
    b->at[1] = t->at[1];
    b->at[2] = t->at[2];
    b = (Puff *)add_task(t, step_060910DA);
    b->at[0] = t->at[0];
    b->at[1] = t->at[1];
    b->at[2] = t->at[2] - 512;
    b = (Puff *)add_task(t, step_060910DA);
    b->at[0] = t->at[0] + 256;
    b->at[1] = t->at[1];
    b->at[2] = t->at[2] + 512;
}

int is_down_06098A64(Flyer *t)
{
    if (t->at[1] <= 0) return 1;
    return 0;
}

void nothing_06098A8C(Flyer *t)
{
}

void init_06098A90(Flyer *t)
{
    int n;

    START_FLYER
    t->body.place.group = 2;
    n = add_child(0, &t->body);
}

void step_06098AD8(Flyer *t)
{
    FLYER_CAN_HIT(20)
}

void hit_06098B78(Flyer *t)
{
    FLYER_HIT
}

/* the one that rides: where its mount is */
void draw_06098BCC(Flyer *t)
{
    push_this_matrix(((Mount *)t->parent)->matrix);
    translate_top(ram_060BAEE4);
    DRAW_FLYER(ram_060BAE94)
}

void draw_06098C60(Flyer *t)
{
    short a[3];

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    push_matrix();
    translate_top(t->at);
    rotate_top_y(a[1]);
    rotate_top_x(a[0]);
    rotate_top_z(a[2]);
    DRAW_FLYER(ram_060BAE44)
}

void place_06098D48(Flyer *t)
{
    transform_0601F224(t->old_at, t->drawn_at, ram_0607FD10);
}

void break_06098D5C(Flyer *t)
{
    Place *hit;
    Piece *p;

    PLAY(18, 127)
    hit = &t->body.hit;
    p = (Piece *)add_task(t, step_0609127A);
    p->at[0] = t->at[0];
    p->at[1] = t->at[1];
    p->at[2] = t->at[2];
    p->speed[0] = (hit->at[0] >> 3) + ram_0607CF48.speed[0];
    p->speed[1] = 768;
    p->speed[2] = (hit->at[2] >> 3) + ram_0607CF48.speed[2];
    p->pull[1] = -60;
    p->shape = ram_060BAE44[t->now]->piece;
    t->routine = 0;
}

int follow_06098E1C(Flyer *t)
{
    if (((Mount *)t->parent)->state == 1) {
        GO_ON(t, t->done++)
        return 1;
    }
    if (((Mount *)t->parent)->state == 2) GO_ON(t, t->done = 3)
    return 0;
}

int is_time_06098E80(Flyer *t)
{
    if (ram_0607CF48.number >= 28) return 1;
    return 0;
}

/* turned to the dragon */
void turn_06098E9A(Flyer *t)
{
    long d[3];
    struct { short x, y, z; } a;

    d[0] = ram_0607FB70[0] - t->at[0];
    d[1] = ram_0607FB70[1] - t->at[1];
    d[2] = ram_0607FB70[2] - t->at[2];
    angles_of(d, (short *)&a);
    t->swing[1] = a.y;
}

void nothing_06098EE2(Flyer *t)
{
}

/* a path through the places of a list: what it needs of memory */
typedef struct { short n; long (*a)[3], (*b)[3], (*c)[3]; long *d; void *places; } Path;
extern void *get_memory(void *t, long size);
int get_path_06098EFC(void *t, Path *p);
int init_path_06098EF4(void *t, Path *p, short n, void *places)
{
    p->n = n;
    p->places = places;
    return get_path_06098EFC(t, p);
}

int get_path_06098EFC(void *t, Path *p)
{
    p->a = get_memory(t, (p->n + 1) * 12);
    p->b = get_memory(t, (p->n + 1) * 12);
    p->c = get_memory(t, (p->n + 1) * 12);
    p->d = get_memory(t, (p->n + 1) * 4);
    if (!p->a || !p->b || !p->c || !p->d) return 0;
    return 1;
}
