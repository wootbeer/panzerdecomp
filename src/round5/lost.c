/* 06094EDE: the large flyer turns round, and it loses its three guns; they fall into the sea as one piece; and how it ends */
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

/* how the large flyer ends: it's brought to a place ahead of the dragon, falls along a curve, and is gone in the sea */
typedef struct { long at[3], speed[3]; } Flight;
typedef struct { TASK Task *parent; long unknown_14, at[3], unknown_24[65]; short turns[3]; } Dropper;
typedef struct { TASK Task *parent; long at[3]; } Smoke;
extern long ram_06084BD8, ram_060B6DF0[], ram_060B6E08[];
void set_06011412(short how, void *a, long b, char *from);
void step_06096988(Task *t), step_06093548(Dropper *t), step_06093868(Task *t), step_06093A26(Task *t), step_0609262C(Task *t), step_060927C0(Task *t);
void step_0609BE30(Smoke *t);
void draw_0609690C(Carrier *t);
typedef struct { char unknown_00[0x1b3]; signed char flash; } Ending;
#define PLACES(a) ((long *)(a))[t->picture]
#define TURNS(a) ((short *)(a))[t->picture]
#define ON_THE_CURVE \
    f->at[0] = ram_0607CF48.at[0] + PLACES(0x28a1ac); \
    f->at[1] = ram_0607CF48.at[1] + PLACES(0x28a7f0); \
    f->at[2] = ram_0607CF48.at[2] + PLACES(0x28ae34);
void step_06095E68(Carrier *t)
{
    Flight *f = (Flight *)t->at;

    switch (t->part) {
    case 0:
        t->part++;
        STOP_PLAYING(27)
        PLAY(29, 127)
        PLAY(32, 127)
    case 1:
        COPY(f->at, t->ends_at)
        t->picture = 0;
        t->part++;
    case 2:
        f->speed[0] = (ram_0607CF48.at[0] - f->at[0]) / (75 - t->picture);
        f->speed[1] = (ram_0607CF48.at[1] - f->at[1]) / (75 - t->picture);
        f->speed[2] = (ram_0607CF48.at[2] - f->at[2] - 0x10e00) / (75 - t->picture) + ram_0607FB84[0];
        ADD(f->at, f->speed)
        if (((Ending *)t)->flash) ((Ending *)t)->flash = (((Ending *)t)->flash + 1) & 1;
        push_matrix();
        translate_top_by(f->at[0], f->at[1], f->at[2]);
        rotate_top_z(TURNS(0x28a0fc));
        rotate_top_y(TURNS(0x28a066));
        rotate_top_x(TURNS(0x289fd0));
        draw_060967BC(t);
        pop_matrix();
        if (++*(short *)((char *)t + 0x13e) == 75) t->part++;
        break;
    case 3: {
        Dropper *p;

        t->picture = 0;
        PLAY(28, 127)
        add_task(t, step_06096988);
        p = (Dropper *)add_task(t, step_06093548);
        COPY(p->at, f->at)
        p->turns[0] = t->turns[0];
        p->turns[1] = t->turns[1];
        p->turns[2] = t->turns[2];
        add_task(t, step_06093868);
        add_task(t, step_06093A26);
        add_task(t, step_0609262C);
        add_task(t, step_060927C0);
        t->part++;
    }
    case 4:
        if (t->picture == 139) set_06011412(5, ram_060B6DF0, 10, 0);
        else if (t->picture == 209) set_06011412(5, ram_060B6E08, 10, 0);
        ON_THE_CURVE
        t->turns[0] = TURNS(0x28b478);
        t->turns[1] = TURNS(0x28b79a);
        t->turns[2] = TURNS(0x28babc);
        push_matrix();
        translate_top_by(f->at[0], f->at[1], f->at[2]);
        rotate_top_z(t->turns[2]);
        rotate_top_y(t->turns[1]);
        rotate_top_x(t->turns[0]);
        draw_0609690C(t);
        pop_matrix();
        if (++t->picture == 390) t->part++;
        break;
    case 5: {
        Smoke *p = (Smoke *)add_task(t, step_0609BE30);

        COPY(p->at, f->at)
        t->part++;
    }
    case 6: {
        Spark *p;

        ON_THE_CURVE
        p = (Spark *)add_task(t, step_0609C3D6);
        COPY(p->at, f->at)
        if (++t->picture == 401) t->part++;
        break;
    }
    case 7:
        free_bodies_of(19, (Body **)t->parts);
        PLAY(33, 127)
        t->routine = 0;
        STOP_PLAYING(32)
        if (t->until > 0) ram_06082940->gone++;
        ram_06084BD8 = 1;
        break;
    }
}
