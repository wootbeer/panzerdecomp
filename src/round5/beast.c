/* 060A2F34: a beast of 28 parts, in seven fours: what it does, and which of them was hit */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { long at[3]; short round; } Plan;
typedef struct { long at[3], speed[3], unknown_18[4], push[3]; } Flight;
typedef struct {
    TASK
    Task *parent;
    Plan *plan;                         /* 14 */
    long unknown_18[5];
    Flight flight;                      /* 2C */
    long unknown_60;
    short turns[3], unknown_6a;         /* 64 */
    Body *parts[4], *limbs[6][4];       /* 6C, 7C */
    long place[3], unknown_e8[18], time;        /* DC */
    short now, life[1];                 /* 134, 136 */
    short flags[1], flags_of[6];        /* 138: of each four */
} Beast;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[8]; short turn[3]; } Smoke;
typedef struct { long by[3]; } Spot;
extern char ram_060C2260[];             /* Spots, twelve bytes each */
#define SPOT(n) ((Spot *)(ram_060C2260 + (char)((char)(n) * 12)))
void step_060A4E7E(Beast *t), aim_060A5CA8(Beast *t), draw_060A3A4C(Beast *t);
int hit_060A367C(Beast *t, long *to);
void step_0609BE30(Smoke *t), step_0609BEC8(Smoke *t), step_0609C254(Smoke *t), step_0609C3D6(Smoke *t), break_0601B748(Smoke *t);
void step_060901F4(Task *t);
#define STOP_PLAYING(n) { \
    Sound *s = &sounds[first_sound--]; \
    s->what = n; \
    s->side = 2; \
    s->volume = 0; \
    sounds[first_sound].what = -1; \
}
#pragma inline(any)
static int any(long *v) { return (v[0] + v[1] + v[2]) & 15; }
#define IS_SHOWN \
    push_matrix(); \
    translate_top(f->at); \
    rotate_top_y(t->turns[1]); \
    draw_060A3A4C(t); \
    pop_matrix();

void step_060A2F34(Beast *t)
{
    Plan *plan = t->plan;
    Flight *f = &t->flight;
    long at[3], unused[6];
    int i, k;

    switch (t->step) {
    case 0:
        ram_06082940->shown++;
        PLAY(23, 127)
        COPY(f->at, plan->at)
        t->turns[1] = -0x800;
        new_bodies(4, t->parts);
        t->parts[0]->place.group = 2;
        add_child((char)0, t->parts[0]);
        t->flags[0] |= 1;
        for (i = 0; i < 6; i++) {
            new_bodies(4, t->limbs[i]);
            t->limbs[i][0]->place.group = 2;
            add_child((char)0, t->limbs[i][0]);
            t->flags_of[i] |= 1;
        }
        for (k = 1; k < 4; k++) {
            add_child(*t->parts, *(t->parts + k));
            t->parts[k]->is_hit = 0;
        }
        for (i = 0; i < 6; i++) {
            for (k = 1; k < 4; k++) {
                add_child(*t->limbs[i], *(t->limbs[i] + k));
                t->limbs[i][k]->is_hit = 0;
                t->parts[i]->is_hit = 0;        /* (k must have been meant) */
            }
        }
        t->time = 0;
        t->now = 0;
        t->life[0] = 720;
        t->unknown_6a = 0;
        t->step++;
    case 1:
        if (ram_0607CF48.number == plan->round) {
            t->step = 5;
            break;
        }
        step_060A4E7E(t);
        aim_060A5CA8(t);
        switch (hit_060A367C(t, at)) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (t->life[0] > 0) {
                Smoke *p;

                PLAY(18, 127)
                p = (Smoke *)add_task(t, step_0609BEC8);
                COPY(p->at, at)
                p->speed[0] = 0;
                p->speed[1] = 0;
                p->speed[2] = 0;
                p = (Smoke *)add_task(t, break_0601B748);
                COPY(p->at, at)
            } else t->step = 2;
            break;
        }
        IS_SHOWN
        show_on_radar(f->at, 0x177);
        if (++t->now >= 60) t->now = 0;
        break;
    case 2: {
        Smoke *p;

        ram_06082940->gone++;
        t->flags[0] |= 2;
        t->flags_of[0] |= 2;
        t->flags_of[1] |= 2;
        t->flags_of[2] |= 2;
        t->flags_of[3] |= 2;
        t->flags_of[4] |= 2;
        t->flags_of[5] |= 2;
        p = (Smoke *)add_task(t, step_0609BE30);
        COPY(p->at, f->at)
        COPY(p->speed, f->speed)
        PLAY(19, 127)
        t->time = 0;
        f->push[0] = 0;
        f->push[1] = -6;
        f->push[2] = 0;
        t->time = 0;
        t->step++;
    }
    case 3:
        if (f->at[1] < 0) {
            t->time = 0;
            t->step++;
        }
        ADD(f->speed, f->push)
        ADD(f->at, f->speed)
        if (++t->time >= 6) {
            Smoke *p = (Smoke *)add_task(t, step_0609C254);

            COPY(p->at, f->at)
            p->turn[0] = any(f->at) * 261;
            t->time = 0;
        }
        IS_SHOWN
        break;
    case 4:
        if (++t->time <= 4) {
            Smoke *p = (Smoke *)add_task(t, step_0609C3D6);

            p->at[0] = f->at[0] + SPOT(t->time)->by[0];
            p->at[1] = 0;
            p->at[2] = f->at[2] + SPOT(t->time)->by[2];
            PLAY(20, 127)
        } else t->step++;
        break;
    case 5:
        free_bodies_of(4, t->parts);
        for (i = 0; i < 6; i++) free_bodies_of(4, t->limbs[i]);
        STOP_PLAYING(23)
        t->routine = 0;
        add_task(t, step_060901F4);
        break;
    }
}

/* the limb that was hit, from 1, or 0, and where */
#define HIT(n, them) \
    if (them[0]->is_hit) { \
        for (i = 1; i < 4; i++) { \
            if (them[i]->is_hit) { \
                switch (them[i]->hit.c) { \
                case 0: \
                    t->life[0] -= 6; \
                    break; \
                case 6: \
                    t->life[0] -= 12; \
                    break; \
                } \
                at = them[i]->touched; \
                which = n; \
                break; \
            } \
        } \
    }
int hit_060A367C(Beast *t, long *to)
{
    long *at;
    int i, which = 0;

    if (ram_0607CF48.number <= 81) return 0;
    HIT(1, t->parts)
    HIT(5, t->limbs[3])
    HIT(6, t->limbs[4])
    HIT(2, t->limbs[0])
    HIT(3, t->limbs[1])
    HIT(4, t->limbs[2])
    HIT(7, t->limbs[5])
    if (which) transform_0601F224(at, to, ram_0607FCE0);
    return which;
}
