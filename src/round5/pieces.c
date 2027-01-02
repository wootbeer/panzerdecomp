/* 060905B0, 06091634: what falls off the large flyer's tail and then comes at the dragon: a large piece, and one that swings about its way */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { long x, y, z; } Three;
typedef struct {
    TASK
    Task *parent;
    long at[3], speed[3], unknown_2c[8];        /* 14 */
    Body body;                          /* 4C */
    short turns[3], unknown_d2[3], time, now;   /* CC */
    long age;                           /* DC */
    short flags;                        /* E0 */
    long seen[3];                       /* E4 */
    long way[3], step_by[3], off[3];    /* F0 */
    short up, up_by;                    /* 114 */
    long up_size;
    short across, across_by;            /* 11C */
    long across_size;
    long middle[3];                     /* 124 */
    long under, under_by;               /* 130 */
    short unknown_138, unknown_13a;
    long unknown_13c[3], drawn_at[3];   /* 13C */
    short life, is_hit;                 /* 154 */
} Piece;
typedef struct { TASK long unknown_10, shape, unknown_18, at[3]; } Left;
#define SINE(a) ((struct { long sine[1024], cosine[4096]; } *)0x200000)->sine[(a) & 0xfff]
extern long ram_0607FB84[];
extern char ram_060B59A0[];
void step_0601BCC8(Left *t);
void angles_of(long *v, short *to);
void translate_top_by(long x, long y, long z);
void aim_0601BD8C(long *from, long speed, long *to);
#pragma inline(translate_by)
static void translate_by(Three *v) { translate_top_by(v->x, v->y, v->z); }
#pragma inline(can_hit)
static void can_hit(Body *b, int kind, int power, long *from)
{
    switch (kind) {
    case 0:
        b->place.c = 2;
        break;
    }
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
#define DRAW(shape, move_, depths_) { \
    long *move; \
    long parts, places, depths; \
    move = (long *)move_; \
    parts = 0; \
    places = 0; \
    depths = depths_; \
    draw_0602374C((void *)shape, &move, t->now, &parts, &places, &depths); }
#define IS_SHOWN(size) \
    { \
        Matrix *m = top_matrix; \
 \
        at[0] = (*m)[9]; \
        at[1] = (*m)[10]; \
        at[2] = (*m)[11]; \
    } \
    add_to_layer(&t->body, at); \
    can_hit(&t->body, 0, 25, 0); \
    t->body.is_hit = 0; \
    t->body.tests = 1; \
    set_sphere(&t->body, at, size); \
    transform_0601F224(at, t->seen, ram_0607FD10); \
    add_target(t, t->seen, &t->flags, 0, at); \
    pop_matrix();
/* an angle goes nearer to another */
#define NEARER(a, to) \
    if (a > to) { \
        if (a - to < 11) a = to; \
        else a -= 11; \
    } else if (to - a < 11) a = to; \
    else a += 11;
#define COMES_ON \
    NEARER(t->turns[0], angle[0]) \
    NEARER(t->turns[1], angle[1]) \
    push_matrix(); \
    translate_by((Three *)t->at); \
    rotate_top_x(t->turns[0]); \
    rotate_top_y(t->turns[1]); \
    DRAW(0x281590, 0x280298, 0) \
    IS_SHOWN(0x700) \
    if (++t->now > 36) t->now = 0; \
    if (--t->time == 0) t->step++; \
    break;
extern long ram_0607FD10[];

typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[12]; void *shape; short unknown_60; } Wreck;
extern long ram_060B5990[];
void step_06092A24(Wreck *t);
#define SIGNED(a) (((a) & 0xfff) >= 0x800 ? ((a) & 0xfff) - 0x1000 : ((a) & 0xfff))
/* it blinks while it's hurt */
#define BLINKS if (t->is_hit) t->is_hit = (t->is_hit + 1) & 1;
#define IS_HURT \
            n = t->body.hit.c == 0 ? 6 : 30; \
            if (!t->is_hit) t->is_hit++; \
            if ((t->life -= n) <= 0) { \
                Wreck *p = (Wreck *)add_task(t, step_06092A24); \
 \
                p->shape = ram_060B5990; \
                p->unknown_60 = 1; \
                COPY(p->at, t->at) \
                COPY(p->speed, t->speed) \
                p->speed[2] = ram_0607FB84[0]; \
                t->routine = 0; \
                return; \
            }
#define DRAW_IT(shape, move, now) \
        if (t->is_hit) DRAW_AT(shape, move, now, (long)ram_060B59A0) \
        else DRAW_AT(shape, move, now, 0)
#define DRAW_AT(shape, move_, now, depths_) { \
    long *move; \
    long parts, places, depths; \
    move = (long *)move_; \
    parts = 0; \
    places = 0; \
    depths = depths_; \
    draw_0602374C((void *)shape, &move, now, &parts, &places, &depths); }
#define TURNED \
        push_matrix(); \
        translate_top_by(t->at[0], t->at[1], t->at[2]); \
        rotate_top_x(t->turns[0]);
#define NEXT_PICTURE if (++t->now > 36) t->now = 0;
#define SWAYS \
        t->off[0] = t->across_size * SINE(t->across) >> 16; \
        t->at[0] = t->way[0] + t->off[0]; \
        t->at[1] = t->way[1]; \
        t->at[2] = t->way[2];

#define SEEN_AS(size) \
    { \
        Matrix *m = top_matrix; \
 \
        at[0] = ((Three *)((char *)m + 36))->x; \
        at[1] = ((Three *)((char *)m + 36))->y; \
        at[2] = ((Three *)((char *)m + 36))->z; \
    } \
    add_to_layer(&t->body, at); \
    { \
        Body *b = &t->body; \
 \
        b->place.c = 2; \
        b->place.d = 25; \
        b->place.at[0] = 0; \
        b->place.at[1] = 0; \
        b->place.at[2] = 0; \
    } \
    t->body.is_hit = 0; \
    t->body.tests = 1; \
    set_sphere(&t->body, at, size); \
    transform_0601F224(at, t->seen, ram_0607FD10); \
    add_target(t, t->seen, &t->flags, 0, at); \
    pop_matrix();
/* the first piece: it falls, flies along, and comes at the dragon from the side it's on */
void step_060905B0(Piece *t)
{
    long at[3];
    long by[3];
    short angle[4];
    short n;
    int way;

    switch (t->step) {
    case 0:
        PLAY(25, 127)
        PLAY(31, 127)
        t->time = 10;
        t->turns[0] = 0x238;
        t->unknown_d2[0] = 68;
        t->speed[0] = 0;
        t->speed[1] = -0x300;
        t->speed[2] = ram_0607FB84[0] + 0x300;
        t->body.place.group = 2;
        add_child((char)0, &t->body);
        t->life = 36;
        t->step++;
    case 1:
        BLINKS
        if (t->body.is_hit) {
            IS_HURT
        }
        ADD(t->at, t->speed)
        if (t->turns[0] < t->unknown_d2[0]) t->turns[0] = 0;
        else t->turns[0] -= t->unknown_d2[0];
        TURNED
        DRAW_IT(0x2809ac, 0x2801bc, 0)
        SEEN_AS(0x700)
        if (--t->time == 0) t->step++;
        break;
    case 2:
        t->time = 36;
        t->speed[1] = 0;
        t->speed[2] = ram_0607FB84[0];
        t->step++;
    case 3:
        BLINKS
        if (t->body.is_hit) {
            IS_HURT
        }
        ADD(t->at, t->speed)
        TURNED
        rotate_top_y(t->turns[1]);
        DRAW_IT(0x2809ac, 0x2801bc, t->now)
        SEEN_AS(0x700)
        NEXT_PICTURE
        if (--t->time == 0) t->step++;
        break;
    case 4:
        t->time = 24;
        t->way[0] = t->at[0];
        t->way[1] = t->at[1];
        t->way[2] = t->at[2];
        if (ram_0607FB70[0] > t->at[0]) t->across_size = -0xa00;
        else t->across_size = 0xa00;
        t->across_by = 0x800 / (t->time - 1);
        t->step++;
    case 5:
        BLINKS
        if (t->body.is_hit) {
            if (t->body.hit.group == 0) {
                t->routine = 0;
                return;
            }
            IS_HURT
        }
        t->step_by[0] = (ram_0607FB70[0] - t->way[0]) / t->time;
        t->step_by[1] = (ram_0607FB70[1] - t->way[1]) / t->time;
        t->step_by[2] = (ram_0607FB70[2] - t->way[2]) / t->time;
        angles_of(t->step_by, angle);
        if (SIGNED(angle[1] - t->turns[1]) < 0) {
            if (SIGNED(angle[1] - t->turns[1] + 56) >= 0) t->turns[1] = angle[1];
            else t->turns[1] -= 56;
        } else if (SIGNED(angle[1] - t->turns[1] - 56) <= 0) t->turns[1] = angle[1];
        else t->turns[1] += 56;
        t->step_by[2] += ram_0607FB84[0];
        ADD(t->way, t->step_by)
        t->across += t->across_by;
        SWAYS
        TURNED
        rotate_top_y(t->turns[1]);
        DRAW_IT(0x281590, 0x280298, t->now)
        SEEN_AS(0x700)
        NEXT_PICTURE
        if (--t->time == 0) t->step++;
        break;
    case 6:
        t->time = 100;
        t->step++;
    case 7:
        BLINKS
        if (t->body.is_hit) {
            if (t->body.hit.group == 0) {
                t->routine = 0;
                return;
            }
            IS_HURT
        }
        ADD(t->way, t->step_by)
        if (-t->across + 0x800 < t->across_by) t->across = 0x800;
        else t->across += t->across_by;
        SWAYS
        TURNED
        rotate_top_y(t->turns[1]);
        DRAW_IT(0x281590, 0x280298, t->now)
        SEEN_AS(0x700)
        NEXT_PICTURE
        if (--t->time == 0) t->routine = 0;
        break;
    }
    show_on_radar(t->at, 0x175);
}

void step_06091634(Piece *t)
{
    long by[3];
    short angle[4];
    long at[3];

    switch (t->step) {
    case 0:
        PLAY(25, 127)
        PLAY(31, 127)
        t->turns[0] = 0x238;
        t->speed[0] = 0;
        t->speed[1] = -213;
        t->speed[2] = ram_0607FB84[0] + 0x238;
        t->body.place.group = 2;
        add_child((char)0, &t->body);
        t->life = 36;
        t->step++;
    case 1:
        if (t->body.is_hit) {
            short n = t->body.hit.c == 0 ? 6 : 30;

            if ((t->life -= n) <= 0) {
                t->routine = 0;
                return;
            }
        }
        ADD(t->at, t->speed)
        if (t->turns[0] < 34) t->turns[0] = 0;
        else t->turns[0] += -34;
        push_matrix();
        translate_by((Three *)t->at);
        rotate_top_x(t->turns[0]);
        DRAW(0x2809ac, 0x2801bc, 0)
        IS_SHOWN(0x700)
        if (++t->now > 36) {
            t->step++;
            t->now = 0;
        }
        break;
    case 2:
        t->time = 18;
        t->step++;
    case 3:
        if (t->body.is_hit) {
            t->routine = 0;
            return;
        }
        aim_0601BD8C(t->at, 0x2e0, t->speed);
        ADD(t->at, t->speed)
        by[0] = t->speed[0];
        by[1] = t->speed[1];
        by[2] = t->speed[2];
        if (by[2] < 0) by[2] = -by[2];
        angles_of(by, angle);
        {
            short *up = &angle[0];

            *up = -*up;
        }
        COMES_ON
    case 4:
        t->time = 40;
        t->step++;
    case 5:
        if (t->body.is_hit) {
            t->routine = 0;
            return;
        }
        ADD(t->at, t->speed)
        COMES_ON
    case 6:
        t->routine = 0;
        break;
    }
    show_on_radar(t->at, 0x175);
}

#define LEFT(n) ((left = (n) & 0xfff) >= 0x800 ? left - 0x1000 : left)
#define SWINGS(a, by) if (-a + 0x800 < by) a = 0x800; else a += by;
void step_06091D36(Piece *t)
{
    struct { short x, y, z; } angle;
    long seen[3];
    long *at = seen;
    int left;

    switch (t->step) {
    case 0:
        PLAY(25, 127)
        PLAY(31, 127)
        t->body.place.group = 2;
        add_child((char)0, &t->body);
        t->way[0] = t->at[0];
        t->way[1] = t->at[1];
        t->way[2] = t->at[2];
        t->up_by = 81;
        t->across_by = 81;
        t->up_size = -0xa00;
        t->across_size = 0xa00;
        t->unknown_13a = -122;
        t->under = 0xa00;
        t->under_by = t->under / 30;
        t->way[1] -= t->under;
        t->life = 36;
        t->age = 0;
        t->step++;
    case 1:
        t->step_by[0] = (ram_0607FB70[0] - t->way[0]) / (-t->age + 30);
        t->step_by[1] = (ram_0607FB70[1] - t->way[1]) / (-t->age + 30);
        t->step_by[2] = (ram_0607FB70[2] - t->way[2]) / (-t->age + 30);
        angles_of(t->step_by, (short *)&angle);
        if (LEFT(angle.y - t->turns[1]) < 0) {
            if (LEFT(angle.y - t->turns[1] + 56) >= 0) t->turns[1] = angle.y;
            else t->turns[1] -= 56;
        } else if (LEFT(angle.y - t->turns[1] - 56) <= 0) t->turns[1] = angle.y;
        else t->turns[1] += 56;
        t->step_by[2] += ram_0607FB84[0];
        if (t->age > 16) t->step++;
        break;
    case 2:
        t->step++;
    case 3:
        if (t->age > 60) t->step++;
        break;
    case 4:
        t->routine = 0;
        break;
    }
    ADD(t->way, t->step_by)
    SWINGS(t->across, t->across_by)
    SWINGS(t->up, t->up_by)
    t->off[0] = t->across_size * SINE(t->across) >> 16;
    t->off[1] = t->up_size * SINE(t->up) >> 16;
    t->off[2] = 0;
    t->middle[0] = t->way[0] + t->off[0];
    t->middle[1] = t->way[1] + t->off[1];
    t->middle[2] = t->way[2] + t->off[2];
    t->drawn_at[0] = t->middle[0] + t->unknown_13c[0];
    t->drawn_at[1] = t->middle[1] + t->unknown_13c[1];
    t->drawn_at[2] = t->middle[2] + t->unknown_13c[2];
    if (t->is_hit) t->is_hit = (t->is_hit + 1) & 1;
    if (t->body.is_hit) {
        short n = t->body.hit.c == 0 ? 6 : 30;

        if (!t->is_hit) t->is_hit++;
        if ((t->life -= n) <= 0) {
            Left *p = (Left *)add_task(t, step_0601BCC8);

            p->shape = 0x233ff8;
            COPY(p->at, t->drawn_at)
            t->routine = 0;
            return;
        }
    }
    push_matrix();
    translate_by((Three *)t->drawn_at);
    rotate_top_y(t->turns[1]);
    if (t->is_hit) DRAW(0x280ef4, 0x280298, (long)ram_060B59A0)
    else DRAW(0x280ef4, 0x280298, 0)
    IS_SHOWN(0x500)
    if (++t->now > 36) t->now = 0;
    t->age++;
    show_on_radar(t->at, 0x175);
}
