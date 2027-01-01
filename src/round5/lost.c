/* 06094EDE: the large flyer turns round, and it loses its three guns; they fall into the sea as one piece */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "carrier.h"
typedef struct {
    TASK
    Task *parent;
    long at[3], speed[3], unknown_2c[4], fall[2], unknown_44[2], old[3];      /* 14 */
    short roll[3], turns[3], faster[3], turning[3], unknown_70;         /* 58 */
    signed char left_a, left_b, left_c;       /* 72 */
} Lost;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[17], far; } Near;
typedef struct { TASK Task *parent; long at[3]; } Spark;
extern long ram_0607FB84[];
void translate_top_by(long x, long y, long z);
void step_060982A2(Lost *t);
void step_06092C7A(Near *t);
void step_0609C3D6(Spark *t);
void draw_06096470(Carrier *t);
void draw_060967BC(Carrier *t);
void draw_06096AE0(Lost *t);
void place_060922B8(Carrier *t);

#define TURNS_BACK \
    ADD(t->at, t->speed) \
    if (t->turns[0] + 568 < t->unknown_12e) t->turns[0] = -568; \
    else t->turns[0] -= t->unknown_12e; \
    if (t->turns[1] < t->turning) t->turns[1] = 0; \
    else t->turns[1] -= t->turning; \
    push_matrix(); \
    { \
        long *at = t->at; \
 \
        translate_top_by(at[0], at[1], at[2]); \
    } \
    rotate_top_y(t->turns[1]); \
    rotate_top_x(t->turns[0]);
#define STOP_PLAYING(n) { \
    Sound *s = &sounds[first_sound--]; \
    s->what = n; \
    s->side = 2; \
    s->volume = 0; \
    sounds[first_sound].what = -1; \
}

void turn_06094EDE(Carrier *t)
{
    switch (t->part) {
    case 0:
        t->speed[0] = 0;
        t->speed[1] = 0;
        t->speed[2] = ram_0607FB7C[2];
        t->turns[0] = 0;
        t->unknown_12e = 0;
        t->turning = 0;
        t->part++;
    case 1:
        if (ram_0607CF48.number != 156) break;
        t->part++;
    case 2:
        t->wait = 36;
        t->speed[0] = 0;
        t->speed[1] = 0;
        t->speed[2] = 7680 / t->wait + ram_0607FB7C[2];
        t->unknown_12e = 4;
        t->turning = 12;
        t->part++;
    case 3:
        if (--t->wait == 0) t->part++;
        break;
    case 4:
        t->wait = 36;
        t->speed[2] = ram_0607FB7C[2];
        t->part++;
    case 5:
        if (--t->wait == 0) t->part++;
        break;
    case 6:
        t->wait = 36;
        t->speed[1] = 5120 / t->wait;
        t->speed[2] = -17920 / t->wait + ram_0607FB7C[2];
        STOP_PLAYING(21)
        PLAY(27, 127)
        t->part++;
    case 7:
        if (--t->wait == 0) {
            t->step++;
            t->part = 0;
        }
        break;
    }
    TURNS_BACK
    draw_06096470(t);
    place_060922B8(t);
    pop_matrix();
}

void lose_06095184(Carrier *t)
{
    switch (t->part) {
    case 0: {
        Lost *p;

        t->wait = 53;
        t->speed[1] = 0;
        t->speed[2] = ram_0607FB84[0];
        t->part++;
        p = (Lost *)add_task(t, step_060982A2);
        COPY(p->at, t->at)
        COPY(p->speed, t->speed)
        p->turns[0] = t->turns[0];
        p->turns[1] = t->turns[1];
        p->turns[2] = t->turns[2];
        p->left_a = t->left_a;
        p->left_b = t->left_b;
        p->left_c = t->left_c;
    }
    case 1:
        if (--t->wait == 0) t->part++;
        break;
    case 2:
        t->wait = 20;
        t->part++;
    case 3:
        if (--t->wait == 0) {
            t->part = 0;
            t->step++;
            break;
        }
    }
    TURNS_BACK
    draw_060967BC(t);
    place_060922B8(t);
    pop_matrix();
}

void step_060982A2(Lost *t)
{
    switch (t->step) {
    case 0:
        t->faster[1] = -7;
        t->fall[1] = 64;
        break;
    case 1:
        break;
    }
    t->turning[1] += t->faster[1];
    t->roll[0] += t->turning[1];
    t->speed[0] = fixed_mul(t->speed[0], 0xe666);
    t->speed[1] -= t->fall[1];
    ADD(t->at, t->speed)
    if (t->at[1] < 0) {
        Near *p = (Near *)add_task(t, step_06092C7A);
        Spark *a, *b, *c;

        p->far = 0x50000;
        COPY(p->at, t->old)
        p->at[0] -= 5120;
        p->at[1] = 0;
        a = (Spark *)add_task(t, step_0609C3D6);
        b = (Spark *)add_task(t, step_0609C3D6);
        c = (Spark *)add_task(t, step_0609C3D6);
        COPY(a->at, t->at)
        b->at[0] = t->at[0] + 2560;
        b->at[1] = t->at[1];
        b->at[2] = t->at[2] + 2560;
        c->at[0] = t->at[0] - 2560;
        c->at[1] = t->at[1];
        c->at[2] = t->at[2] - 2560;
        PLAY(20, 127)
        t->routine = 0;
        return;
    }
    COPY(t->old, t->at)
    push_matrix();
    {
        long *at = t->at;

        translate_top_by(at[0], at[1], at[2]);
    }
    rotate_top_y(t->turns[1]);
    rotate_top_x(t->turns[0]);
    draw_06096AE0(t);
    pop_matrix();
}
