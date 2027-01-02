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
    long leg, left, unknown_20[3];      /* 18: how it flies */
    Flight flight;                      /* 2C */
    long unknown_60;
    short turns[3], swing;              /* 64 */
    Body *parts[4], *limbs[6][4];       /* 6C, 7C */
    long place[3], seen[6][3], time;    /* DC */
    short now, life[1];                 /* 134, 136 */
    short flags[1], flags_of[6], unknown_146;  /* 138: of each four */
    long is_broken[6];                  /* 148 */
} Beast;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[8]; short turn[3]; } Smoke;
typedef struct { long by[3]; } Spot;
extern long ram_0607FB84[];
extern char ram_060C2260[];             /* Spots, twelve bytes each */
#define SPOT(n) ((Spot *)(ram_060C2260 + (char)((char)(n) * 12)))
void step_060A4E7E(Beast *t), step_060A5CA8(Beast *t), draw_060A3A4C(Beast *t);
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
        t->swing = 0;
        t->step++;
    case 1:
        if (ram_0607CF48.number == plan->round) {
            t->step = 5;
            break;
        }
        step_060A4E7E(t);
        step_060A5CA8(t);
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

typedef struct { long at[3], size; } Round;
typedef struct { long x, y, z; } Seen;
extern Round ram_060C229C[], ram_060C22DC[], ram_060C231C[], ram_060C235C[];
extern long ram_0607FD10[];
void share_06023408(void *shape, long shade);
int is_in_view(long width, long depth);
short shade_0609C96A(long depth), shade_060A64CE(long depth);
#define PUTS_BALL(part, ball) \
    if (1) { \
        Body *b; \
\
        (b = part)->place.c = 6; \
        b->place.d = 0; \
        b->place.at[0] = 0; \
        b->place.at[1] = 0; \
        b->place.at[2] = 0; \
    } \
    part->is_hit = 0; \
    part->tests = 1; \
    if (1) set_sphere(part, (long *)&seen, ball.size);
#define NUMBER(at) (*(long *)(at))
#define TURN(at) (*(short *)(at))
#define FAR \
        far = ((Seen *)((char *)top_matrix + 36))->z + -0x6400; \
        if (far < 0) far = 0;
#define LIMB(n, way, form, balls, least) \
    push_matrix(); \
    translate_top_x(((long *)way)[t->now]); \
    translate_top_y(NUMBER(form)); \
    translate_top_z(NUMBER(form + 4)); \
    rotate_top_z(TURN(form + 12)); \
    rotate_top_y(TURN(form + 10)); \
    rotate_top_x(TURN(form + 8)); \
    m = top_matrix; \
    transform_0601F2BC(balls[0].at, (long *)&seen, m); \
    add_to_layer(t->limbs[n][0], (long *)&seen); \
    PUTS_BALL(t->limbs[n][0], balls[0]) \
    for (i = 1; i < 4; i++) { \
        transform_0601F2BC(balls[i].at, (long *)&seen, m); \
        PUTS_BALL(((Body **)(t->limbs + n))[i], balls[i]) \
    } \
    if (1) { \
    t->seen[n][0] = seen.x; \
    t->seen[n][1] = seen.y; \
    t->seen[n][2] = seen.z; \
    } \
    add_target(t, (long *)(t->seen + n), &t->flags_of[n], 0, (long *)&seen); \
    if (is_in_view(NUMBER(form + 20), NUMBER(form + 16))) { \
        FAR \
        if (t->is_broken[n] != 1 && t->life[0] < least) { \
            Smoke *p; \
            Seen to; \
\
            transform_0601F224((long *)&seen, (long *)&to, ram_0607FD10); \
            p = (Smoke *)add_task(t, step_0609BE30); \
            if (1) { \
            p->at[0] = to.x; \
            p->at[1] = to.y; \
            p->at[2] = to.z; \
            } \
            p->speed[0] = 0; \
            p->speed[1] = 0; \
            p->speed[2] = ram_0607FB84[0]; \
            PLAY(19, 127) \
            t->is_broken[n] = 1; \
        } \
        if (t->is_broken[n]) shade = shade_060A64CE(far); \
        else shade = shade_0609C96A(far); \
        share_06023408(*(void **)(form + 24), shade); \
    } \
    pop_matrix();

/* its body and its six limbs: where each can be hit, and how each is drawn; a limb smokes and is shaded differently once the beast has lost enough */
void draw_060A3A4C(Beast *t)
{
    void *m;
    Seen seen;
    long far;
    int i;
    short shade;

    m = top_matrix;
    transform_0601F2BC(ram_060C229C[0].at, (long *)&seen, m);
    add_to_layer(t->parts[0], (long *)&seen);
    PUTS_BALL(t->parts[0], ram_060C229C[0])
    for (i = 1; i < 4; i++) {
        transform_0601F2BC(ram_060C229C[i].at, (long *)&seen, m);
        PUTS_BALL((*(t->parts + i)), ram_060C229C[i])
        (*(t->parts + i))->is_hit = 0;
    }
    if (1) { 
    t->place[0] = seen.x;
    t->place[1] = seen.y;
    t->place[2] = seen.z;
    }
    add_target(t, t->place, t->flags, 0, (long *)&seen);
    if (is_in_view(NUMBER(0x29f6a8), NUMBER(0x29f6a4))) {
        FAR
        share_06023408(*(void **)0x29f6ac, shade_0609C96A(far));
    }
    LIMB(3, 0x29fa90, 0x29f6c0, ram_060C231C, 120)
    LIMB(4, 0x29fb80, 0x29f6ec, ram_060C22DC, 220)
    LIMB(0, 0x29f7c0, 0x29f718, ram_060C22DC, 320)
    LIMB(1, 0x29f8b0, 0x29f744, ram_060C231C, 420)
    LIMB(2, 0x29f9a0, 0x29f770, ram_060C235C, 520)
    LIMB(5, 0x29fc70, 0x29f79c, ram_060C235C, 620)
}

#define NEXT_LEG \
        if (--t->left <= 0) t->leg++;
#define GOES_ON \
        f->at[0] += f->speed[0]; \
        f->at[1] += f->speed[1]; \
        f->at[2] += f->speed[2]; \
        break;
#define SWINGS \
        NEXT_LEG \
        f->speed[0] += f->push[0]; \
        f->speed[1] += f->push[1]; \
        f->speed[2] += f->push[2]; \
        f->at[0] += f->speed[0]; \
        f->at[1] += f->speed[1]; \
        f->at[2] += f->speed[2]; \
        t->swing += 39; \
        f->at[1] = 0x8c00 + (((long *)0x200000)[t->swing & 0xfff] * 0x2800 >> 16); \
        break;

/* the way it flies, in nineteen legs: it comes down, turns, and swings up and down over the same round twice before it leaves */
void step_060A4E7E(Beast *t)
{
    Flight *f = &t->flight;

    switch (t->leg) {
    case 0:
        f->speed[0] = 0;
        f->speed[1] = -699;
        f->speed[2] = -2099;
        t->left = 36;
        t->leg++;
    case 1:
        NEXT_LEG
        GOES_ON
    case 2:
        f->speed[1] = -385;
        f->speed[2] = -1750;
        t->left = 73;
        t->leg++;
    case 3:
        NEXT_LEG
        GOES_ON
    case 4:
        t->left = 36;
        t->leg++;
    case 5:
        NEXT_LEG
        t->turns[1] += 55;
        break;
    case 6:
        f->speed[0] = 274;
        f->speed[1] = 0;
        f->speed[2] = ram_0607FB84[0] + -914;
        f->push[0] = 4;
        f->push[1] = 0;
        f->push[2] = 16;
        t->left = 56;
        t->leg++;
    case 7:
        SWINGS
    case 8:
        f->speed[0] = 768;
        f->speed[2] = ram_0607FB84[0];
        f->push[0] = -19;
        f->push[2] = 32;
        t->left = 40;
        t->leg++;
    case 9:
        SWINGS
    case 10:
        f->speed[0] = 0;
        f->speed[2] = ram_0607FB84[0] + 1280;
        f->push[0] = -19;
        f->push[2] = -32;
        t->left = 40;
        t->leg++;
    case 11:
        SWINGS
    case 12:
        f->speed[0] = -640;
        f->speed[2] = ram_0607FB84[0];
        f->push[0] = 6;
        f->push[2] = -22;
        t->left = 48;
        t->leg++;
    case 13:
        SWINGS
    case 14:
        f->speed[0] = -274;
        f->speed[2] = ram_0607FB84[0] + -914;
        f->push[0] = -4;
        f->push[2] = 16;
        t->left = 56;
        t->leg++;
    case 15:
        SWINGS
    case 16:
        f->speed[0] = -768;
        f->speed[2] = ram_0607FB84[0];
        f->push[0] = 19;
        f->push[2] = 32;
        t->left = 40;
        t->leg++;
    case 17:
        SWINGS
    case 18:
        f->speed[0] = 0;
        f->speed[2] = ram_0607FB84[0] + 1280;
        f->push[0] = 19;
        f->push[2] = -32;
        t->left = 40;
        t->leg++;
    case 19:
        SWINGS
    case 20:
        f->speed[0] = 640;
        f->speed[2] = ram_0607FB84[0];
        f->push[0] = -6;
        f->push[2] = -22;
        t->left = 48;
        t->leg++;
    case 21:
        SWINGS
    case 22:
        f->speed[0] = 274;
        f->speed[2] = ram_0607FB84[0] + -914;
        f->push[0] = 4;
        f->push[2] = 16;
        t->left = 56;
        t->leg++;
    case 23:
        SWINGS
    case 24:
        f->speed[0] = 768;
        f->speed[2] = ram_0607FB84[0];
        f->push[0] = -19;
        f->push[2] = 32;
        t->left = 40;
        t->leg++;
    case 25:
        SWINGS
    case 26:
        f->speed[0] = 0;
        f->speed[2] = ram_0607FB84[0] + 1280;
        f->push[0] = -19;
        f->push[2] = -32;
        t->left = 40;
        t->leg++;
    case 27:
        SWINGS
    case 28:
        f->speed[0] = -1160;
        f->speed[2] = ram_0607FB84[0];
        f->push[0] = 9;
        f->push[2] = 9;
        t->left = 128;
        t->leg++;
    case 29:
        SWINGS
    case 30:
        f->speed[0] = 0;
        f->speed[2] = ram_0607FB84[0] + 1024;
        f->push[0] = 10;
        f->push[2] = -10;
        t->left = 100;
        t->leg++;
    case 31:
        SWINGS
    case 32:
        f->speed[0] = 1024;
        f->speed[2] = ram_0607FB84[0];
        f->push[0] = -10;
        t->left = 100;
        t->leg++;
    case 33:
        SWINGS
    case 34:
        f->speed[0] = -200;
        f->speed[2] = ram_0607FB84[0] + -800;
        f->push[0] = -3;
        f->push[2] = 0;
        t->left = 128;
        t->leg++;
    case 35:
        SWINGS
    case 36:
        f->speed[0] = -768;
        f->speed[2] = ram_0607FB84[0] + -2560;
        t->left = 200;
        t->leg++;
    case 37:
        GOES_ON
    }
}
