/* 060922B8: small ones that fly along a curve before the dragon and leave puffs behind */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "carrier.h"
extern long ram_060B5ABC[], ram_060B5BA0[];
typedef struct { TASK Task *parent; Moving moving; } Moved;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[8]; Moving moving; long unknown_60[3], kind; } Puff;
typedef struct { long by[3]; short wait, unknown_0e; } Throw;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[8], own[3], wait; Throw *list; short left; } Thrower;
typedef struct {
    TASK
    Task *parent;
    long unknown_14, at[3], speed[3], unknown_30[62];   /* 14 */
    short turns[3], unknown_12e[8], picture;            /* 128 */
    char unknown_140[16];
    short can_be_shot;                                  /* 150 */
    char unknown_152[46];
    long place[3];                                      /* 180 */
    char unknown_18c[6];
    short flags;                                        /* 192 */
} Flyer;
extern Moment ram_060B5E8C[], ram_060B61BC[], ram_060B623C[], ram_060B62BC[], ram_060B633C[];
extern Throw ram_060B6940[];
extern long ram_0607FB84[], ram_0607FD10[], ram_060B5C10[], ram_060B6A4C[], ram_06046154[];
extern void (*ram_060B6DD0[4])();
#define BEGIN(p) \
    m->moments = p; \
    m->count = 16; \
    m->left = p->time; \
    m->now = 0;
#define SINES ((struct { long sine[1024], cosine[4096]; } *)0x200000)
int draw_moving_at(Moving *m, long *at);
void translate_top_by(long x, long y, long z);
void transform_0601F2BC(long *v, long *to, Matrix *m);
long *set_matrix(long *m);
void step_06092A24(Thrower *t);
void step_06092B7C(Puff *t);
long size_0609330A(long depth);

/* where the large flyer can be hit, this frame */
void place_060922B8(Carrier *t)
{
    Matrix *m = top_matrix;
    long at[3];
    int i;

    transform_0601F2BC(ram_060B5ABC, at, m);
    add_to_layer(t->parts[0].body, at);
    HARMS(t->parts[0].body, 7, 30, (long *)0)
    t->parts[0].body->is_hit = 0;
    t->parts[0].body->tests = 1;
    set_sphere(t->parts[0].body, at, ram_060B5BA0[0]);
    for (i = 1; i < 19; i++) {
        transform_0601F2BC((long *)((char *)ram_060B5ABC + (unsigned char)((unsigned char)i * 12)), at, m);
        HARMS(t->parts[i].body, 7, 30, (long *)0)
        t->parts[i].body->is_hit = 0;
        t->parts[i].body->tests = 1;
        set_sphere(t->parts[i].body, at, ram_060B5BA0[i]);
    }
}

void see_060925C4(Flyer *t)
{
    long at[3];

    if (t->can_be_shot) {
        transform_0601F2BC(ram_060B5C10, at, top_matrix);
        transform_0601F224(at, t->place, ram_0607FD10);
        add_target(t, t->place, &t->flags, 0, at);
    }
}

void step_06092884(Moved *t)
{
    Moving *m = &t->moving;
    Flyer *parent = (Flyer *)t->parent;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060B5E8C;
        START_MOVING(m, 14, 136, 0xf40c)
        t->step++;
    case 1:
        draw_moving_at(m, (long *)((char *)parent + 52));
        if (next_picture(m) & 1) {
            t->routine = 0;
            break;
        }
    }
}

void step_06092A24(Thrower *t)
{
    Puff *p;

    if (t->left <= 0) {
        t->routine = 0;
        return;
    }
    while (t->wait == 0) {
        p = (Puff *)add_task(t, step_06092B7C);
        p->at[0] = t->at[0] + t->list->by[0];
        p->at[1] = t->at[1] + t->list->by[1];
        p->at[2] = t->at[2] + t->list->by[2];
        p->speed[0] = t->speed[0];
        p->speed[1] = t->speed[1];
        p->speed[2] = t->speed[2];
        if (--t->left <= 0) break;
        t->list++;
        t->wait = t->list->wait;
    }
    t->wait--;
}

void step_06092AAC(Thrower *t)
{
    long at[3];
    Puff *p;

    if (t->left <= 0) {
        t->routine = 0;
        return;
    }
    while (t->wait == 0) {
        p = (Puff *)add_task(t, step_06092B7C);
        at[0] = t->own[0] + t->list->by[0];
        at[1] = t->own[1] + t->list->by[1];
        at[2] = t->own[2] + t->list->by[2];
        transform_0601F224(at, p->at, ram_0607FD10);
        p->speed[0] = t->speed[0];
        p->speed[1] = t->speed[1];
        p->speed[2] = t->speed[2];
        if (--t->left <= 0) break;
        t->list++;
        t->wait = t->list->wait;
    }
    t->wait--;
}

void step_06092B7C(Puff *t)
{
    Moving *m = &t->moving;
    Moment *p;
    long unused[3];

    switch (t->step) {
    case 0:
        switch (t->kind) {
        case 0:
            p = ram_060B61BC;
            BEGIN(p)
            break;
        case 1:
            p = ram_060B623C;
            BEGIN(p)
            break;
        case 2:
            p = ram_060B62BC;
            BEGIN(p)
            break;
        case 3:
            p = ram_060B633C;
            BEGIN(p)
            break;
        }
        m->mode = 136;
        m->colour = 0xf0b8;
        m->unknown_01 = 0;
        t->step++;
    case 1:
        t->at[0] += t->speed[0];
        t->at[1] += t->speed[1];
        t->at[2] += t->speed[2];
        push_matrix();
        translate_top(t->at);
        draw_moving_nearer(m, -0xa00);
        pop_matrix();
        if (next_picture(m) & 1) {
            t->routine = 0;
            break;
        }
    }
}

/* how fast it goes along with the dragon, turned from a to b */
void aim_06093278(Motion *m, short a, short b)
{
    m->speed[0] = -((SINES->sine[b & 0xfff] - SINES->sine[a & 0xfff]) * 0x8200) / 0x10000;
    m->speed[1] = 0;
    m->speed[2] = -((SINES->cosine[b & 0xfff] - SINES->cosine[a & 0xfff]) * 0x8200) / 0x10000;
    m->speed[0] += ram_0607FB7C[0];
    m->speed[2] += ram_0607FB7C[2];
}

/* a shade by how far away it is */
long size_0609330A(long depth)
{
    if (depth < 0xc800) return 0xc631;
    else if (depth < 0xe100) return 0xca52;
    else if (depth < 0x10400) return 0xce73;
    else if (depth < 0x13100) return 0xd294;
    else if (depth < 0x16800) return 0xd6b5;
    else if (depth < 0x1a900) return 0xdad6;
    else if (depth < 0x1f400) return 0xdef7;
    else if (depth < 0x24900) return 0xe318;
    else if (depth < 0x2a300) return 0xe739;
    else if (depth < 0x30700) return 0xeb5a;
    else if (depth < 0x37500) return 0xef7b;
    else return 0xf39c;
}

/* the same, and redder the nearer its end is */
int shade_060933F2(long depth, short left)
{
    char red, green, blue;

    if (depth < 0xc800) red = green = blue = 17;
    else if (depth < 0xe100) red = green = blue = 18;
    else if (depth < 0x10400) red = green = blue = 19;
    else if (depth < 0x13100) red = green = blue = 20;
    else if (depth < 0x16800) red = green = blue = 21;
    else if (depth < 0x1a900) red = green = blue = 22;
    else if (depth < 0x1f400) red = green = blue = 23;
    else if (depth < 0x24900) red = green = blue = 24;
    else if (depth < 0x2a300) red = green = blue = 25;
    else if (depth < 0x30700) red = green = blue = 26;
    else if (depth < 0x37500) red = green = blue = 27;
    else {
        green = blue = 28;
        red = 28;
    }
    if (left == 0) {
        red = 8;
        green = blue = 0;
    } else if (left < 30) {
        green -= 15;
        blue -= 15;
    } else if (left < 60) {
        green -= 12;
        blue -= 12;
    } else if (left < 90) {
        green -= 9;
        blue -= 9;
    } else if (left < 120) {
        green -= 6;
        blue -= 6;
    } else if (left < 150) {
        green -= 3;
        blue -= 3;
    }
    return (unsigned short)(blue << 10 | green << 5 | red | 0x8000);
}
