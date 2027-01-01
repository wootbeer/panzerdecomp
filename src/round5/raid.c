/* 060ABDDA: what shoots twice, and three times, at the dragon while it goes by */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { TASK Task *parent; long unknown_14[2], at[3], speed[3], unknown_34[12], pace, unknown_68[33], unknown_ec, unknown_f0; } Shot;
typedef struct { TASK Task *parent; long unknown_14, which; } Small;
typedef struct { TASK Task *parent; long at[3]; } Puff;
typedef struct { TASK Task *parent; long unknown_14[2], at[3]; } Falling;
typedef struct {
    TASK
    Task *parent;
    long unknown_14[3], phase, left, shot, phase_b, left_b, shot_b, unknown_38[26], from[3], from_b[3], unknown_b8[27];
    short unknown_124;
    char which;                         /* 126 */
} Gunner;
void step_0601CD10(Shot *t);
void step_0601C79C(Shot *t);
void step_060A27C4(Small *t);
void step_0609C3D6(Puff *t);

void nothing_060ABDDA(void)
{
}

void shoot_060ABDDE(Gunner *t)
{
    Shot *s;

    if (t->shot < 2) {
        switch (t->phase) {
        case 0:
            t->left = 109;
            t->phase++;
        case 1:
            if (--t->left <= 0) t->phase++;
            break;
        case 2:
            PLAY(17, 127)
            s = (Shot *)add_task(t, step_0601CD10);
            s->pace = 320;
            s->unknown_ec = 0;
            s->unknown_f0 = 24;
            s->at[0] = t->from[0];
            s->at[1] = t->from[1];
            s->at[2] = t->from[2];
            t->left = 80;
            t->phase = 1;
            t->shot++;
            break;
        }
    }
}

/* one shot to where the dragon is going to be */
#define SEND(a, b, c) \
    s = (Shot *)add_task(t, step_0601C79C); \
    s->speed[0] = (ram_0607FB70[0] - t->from_b[0]) / a; \
    s->speed[1] = (ram_0607FB70[1] - t->from_b[1]) / b; \
    s->speed[2] = (ram_0607FB70[2] - t->from_b[2]) / c + ram_0607FB7C[2]; \
    s->at[0] = t->from_b[0]; \
    s->at[1] = t->from_b[1]; \
    s->at[2] = t->from_b[2];

void shoot_060ABE8A(Gunner *t)
{
    Shot *s;

    if (t->shot_b < 3) {
        switch (t->phase_b) {
        case 0:
            t->left_b = 109;
            t->phase_b++;
        case 1:
            if (--t->left_b <= 0) t->phase_b++;
            break;
        case 2:
            PLAY(17, 127)
            SEND(20, 20, 30)
            t->left_b = 4;
            t->phase_b++;
            break;
        case 3:
            if (--t->left_b <= 0) t->phase_b++;
            break;
        case 4:
            PLAY(17, 127)
            SEND(22, 18, 15)
            t->left_b = 4;
            t->phase_b++;
            break;
        case 5:
            if (--t->left_b <= 0) t->phase_b++;
            break;
        case 6:
            PLAY(17, 127)
            add_task(t, step_0601C79C);
            SEND(20, 20, 20)
            t->left_b = 4;
            t->phase_b++;
            break;
        case 7:
            if (--t->left_b <= 0) t->phase_b++;
            break;
        case 8:
            PLAY(17, 127)
            add_task(t, step_0601C79C);
            SEND(20, 21, 30)
            t->left_b = 4;
            t->phase_b++;
            break;
        case 9:
            if (--t->left_b <= 0) t->phase_b++;
            break;
        case 10:
            PLAY(17, 127)
            add_task(t, step_0601C79C);
            SEND(19, 20, 25)
            t->left_b = 4;
            t->phase_b = 1;
            t->shot_b++;
            break;
        }
    }
}

void add_one_060AC26A(Gunner *t)
{
    if (t->which == 13) { Small *p = (Small *)add_task(t, step_060A27C4); }
}

void shoot_060AC282(Gunner *t)
{
    shoot_060ABDDE(t);
    shoot_060ABE8A(t);
}

void add_five_060AC29C(Task *t)
{
    int n;
    Small *p;

    for (n = 0; n < 5; n++) {
        p = (Small *)add_task(t, step_060A27C4);
        p->which = n;
    }
}

int has_landed_060AC2D0(Falling *t)
{
    Puff *p;
    int n;

    if (t->at[1] <= 0) {
        p = (Puff *)add_task(t, step_0609C3D6);
        p->at[0] = t->at[0];
        p->at[1] = 0;
        p->at[2] = t->at[2];
        PLAY(20, 127)
        t->routine = 0;
        n = 1;
    } else n = 0;
    return n;
}
