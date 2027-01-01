/* 06096BF6: the large one of three joints with a side of five on each hand (foe1.c draws it): what it starts with, its sixteen bodies, and the
   eight places that can be aimed at */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "jointed.h"
extern Vector ram_060B28D4, ram_060B28E4, ram_060B28F4, ram_060B2904, ram_060B2914, ram_060B2924, ram_060B2934, ram_060B2944, ram_060B2954, ram_060B2964, ram_060B2974, ram_060B2984, ram_060B2994, ram_060B29A4, ram_060B29B4;
extern long ram_060B28E0, ram_060B28F0, ram_060B2900, ram_060B2910, ram_060B2920, ram_060B2930, ram_060B2940, ram_060B2950, ram_060B2960, ram_060B2970, ram_060B2980, ram_060B2990, ram_060B29A0, ram_060B29B0, ram_060B29C0;
extern short ram_060B2AB4[4][3];
void transform_0601F2BC(long *v, long *to, Matrix *m);
void translate_top_short(short *at);
long fixed_mul(long a, long b), fixed_div(long a, long b);
long square_root(long a);
typedef struct { TASK Task *parent; Moving moving; long unknown_28[3], at[3]; } Along;
void step_0609721E(Along *t), step_060972B6(Along *t);
extern long text_x, text_y;
extern char *ram_060B2A78[16];
void print_line(char *text);
void new_bodies(int n, Body **to);

/* how the dragon is gone to from a place at a speed; 0 if it is there */
int aim_06096BF6(long *from, long speed, long *by)
{
    long x, y, z, far, time;

    x = ram_0607FB70[0] - from[0];
    y = ram_0607FB70[1] - from[1];
    z = ram_0607FB70[2] - from[2];
    far = square_root(fixed_mul(x, x) + fixed_mul(y, y) + fixed_mul(z, z));
    time = fixed_div(far, speed) + 0xffff & 0xffff0000;
    if (time == 0) return 0;
    by[0] = fixed_div(x, time);
    by[1] = fixed_div(y, time);
    by[2] = fixed_div(z, time);
    return 1;
}

void init_06096CA8(Jointed *t)
{
    int i;
    long *at = t->at;

    at[0] = 0x70800;
    at[1] = -0x15c000;
    at[2] = -0x145000;
    t->angle[0] = 0;
    t->angle[1] = 0x400;
    t->angle[2] = 0;
    t->unknown_68 = 0;
    t->frame = 0;
    t->act = 0;
    t->unknown_72 = 0;
    t->time = 0;
    t->unknown_70 = 0;
    t->unknown_74 = 0;
    t->side_a = 0;
    t->side_b = 0;
    t->unknown_73 = 0;
    t->lives[0] = 40;
    t->lives[1] = 30;
    t->lives[2] = 30;
    t->colour = 0xffff;
    t->is_a = 1;
    t->is_b = 1;
    t->is_c = 1;
    t->is_d = 1;
    t->is_e = 1;
    t->is_f = 0;
    t->is_g = 0;
    t->lost_tail = 0;
    t->lost_side = 0;
    t->lost_other = 0;
    t->hit_a = 0;
    t->hit_b = 0;
    t->hit_c = 0;
    t->is_h = 1;
    t->is_gone = 0;
    t->is_closed = 1;
    t->is_i = 0;
    i = 0;
    do t->can_be_shot[i] = 1;
    while (++i < 7);
}

void start_06097964(Jointed *t)
{
    int i;

    new_bodies(17, t->bodies);
    i = 0;
    do {
        t->bodies[i]->place.group = 2;
        add_child(0, t->bodies[i]);
    } while (++i <= 15);
    t->bodies[16]->place.group = 4;
    add_child(0, t->bodies[16]);
    add_child(t->bodies[0], t->bodies[1]);
    add_child(t->bodies[0], t->bodies[2]);
    add_child(t->bodies[0], t->bodies[3]);
    add_child(t->bodies[0], t->bodies[4]);
    add_child(t->bodies[0], t->bodies[5]);
    add_child(t->bodies[0], t->bodies[6]);
    add_child(t->bodies[0], t->bodies[7]);
    add_child(t->bodies[8], t->bodies[9]);
    add_child(t->bodies[10], t->bodies[11]);
    add_child(t->bodies[12], t->bodies[13]);
    add_child(t->bodies[14], t->bodies[15]);
}

#define BALL(n, how, power, size) \
    HARMS(t->bodies[n], how, power, (long *)0) \
    t->bodies[n]->is_hit = 0; \
    t->bodies[n]->tests = 1; \
    set_sphere(t->bodies[n], at, size);
#define PUT(n, ball, size, how, power) \
    transform_0601F2BC(ram_##ball, at, m); \
    BALL(n, how, power, ram_##size)
#define PUT_IN(n, ball, size, how, power) \
    transform_0601F2BC(ram_##ball, at, m); \
    add_to_layer(t->bodies[n], at); \
    BALL(n, how, power, ram_##size)
void touch_06097AB0(Jointed *t)
{
    long at[3];

    if (!t->is_gone) {
        Matrix *m = top_matrix;

        at[0] = (*m)[9];
        at[1] = (*m)[10];
        at[2] = (*m)[11];
        add_to_layer(t->bodies[0], at);
        BALL(0, 7, 0, 0x3200)
    }
}

void touch_06097B34(Jointed *t)
{
    long at[3];

    if (!t->is_gone) {
        Matrix *m = top_matrix;

        PUT(1, 060B28D4, 060B28E0, 7, 10)
        PUT(2, 060B28E4, 060B28F0, 7, 10)
    }
}

void touch_06097BFC(Jointed *t)
{
    long at[3];

    if (!t->is_gone) {
        Matrix *m = top_matrix;

        PUT(3, 060B28F4, 060B2900, 7, 10)
        PUT(4, 060B2904, 060B2910, 7, 10)
        PUT(5, 060B2914, 060B2920, 7, 10)
    }
}

void touch_06097D10(Jointed *t)
{
    long at[3];

    if (!t->is_gone) {
        Matrix *m = top_matrix;

        PUT(6, 060B29A4, 060B29B0, 7, 10)
        PUT(7, 060B29B4, 060B29C0, 7, 10)
    }
}

void touch_06097DD8(Jointed *t)
{
    long at[3];

    if (!t->is_gone) {
        Matrix *m = top_matrix;

        PUT_IN(8, 060B2924, 060B2930, 7, 0)
        PUT(9, 060B2934, 060B2940, 7, 10)
    }
}

void touch_06097EAC(Jointed *t)
{
    long at[3];

    if (!t->is_gone) {
        Matrix *m = top_matrix;

        PUT_IN(10, 060B2944, 060B2950, 7, 0)
        PUT(11, 060B2954, 060B2960, 7, 20)
    }
}

void touch_06097F80(Jointed *t)
{
    long at[3];

    if (!t->is_gone) {
        Matrix *m = top_matrix;

        PUT_IN(12, 060B2964, 060B2970, 7, 0)
        PUT(13, 060B2974, 060B2980, 7, 10)
    }
}

void touch_06098054(Jointed *t)
{
    long at[3];

    if (!t->is_gone) {
        Matrix *m = top_matrix;

        PUT_IN(14, 060B2984, 060B2990, 7, 0)
        PUT(15, 060B2994, 060B29A0, 7, 20)
    }
}

void hit_06098170(Jointed *t), hit_060983E6(Jointed *t), hit_060986B8(Jointed *t), show_06098990(Jointed *t);
void hit_06098128(Jointed *t)
{
    if (!t->is_gone) {
        if (!t->hit_a) hit_06098170(t);
        if (!t->hit_b) hit_060983E6(t);
        if (!t->hit_c) hit_060986B8(t);
        show_06098990(t);
    }
}

#define PUFF_AT(step_, n) { \
    Along *p = (Along *)add_task(t, step_); \
    long *from = b[n]->touched; \
 \
    p->at[0] = from[0]; \
    p->at[1] = from[1]; \
    p->at[2] = from[2]; \
}
/* it does nothing to it: only the sound of it, if it isn't an ordinary shot */
#define NO_HARM(n) \
    switch (b[n]->hit.c) { \
    case 0: \
        break; \
    case 6: \
        PLAY(21, 127) \
        break; \
    } \
    PUFF_AT(step_0609721E, n)
#define HIT_TAIL(n) \
    if (b[n]->is_hit == 1 && b[n]->hit.group == 1) { \
        if ((t->hit_b == 1 || t->hit_c == 1) && !t->is_h) { \
            switch (b[n]->hit.c) { \
            case 0: \
                t->lives[0]--; \
                break; \
            case 6: \
                t->lives[0] -= 5; \
                break; \
            } \
            t->lost_tail = 1; \
            PUFF_AT(step_060972B6, n) \
            PLAY(22, 127) \
        } else { \
            NO_HARM(n) \
        } \
    }
void hit_06098170(Jointed *t)
{
    Body **b = t->bodies;

    t->lost_tail = 0;
    HIT_TAIL(6)
    HIT_TAIL(7)
}

#define HIT_SIDE(joint, n, life, lost) \
    if (b[joint]->is_hit == 1) { \
    if (b[n]->is_hit == 1 && b[n]->hit.group == 1) { \
        if (!t->is_h) { \
            switch (b[n]->hit.c) { \
            case 0: \
                life--; \
                lost = 1; \
                PUFF_AT(step_060972B6, n) \
                PLAY(22, 127) \
                break; \
            case 6: \
                PUFF_AT(step_0609721E, n) \
                PLAY(21, 127) \
                break; \
            } \
        } else { \
            NO_HARM(n) \
        } \
    }}
void hit_060983E6(Jointed *t)
{
    Body **b = t->bodies;

    t->lost_side = 0;
    HIT_SIDE(8, 9, t->lives[1], t->lost_side)
    HIT_SIDE(10, 11, t->lives[1], t->lost_side)
}

void hit_060986B8(Jointed *t)
{
    Body **b = t->bodies;

    t->lost_other = 0;
    HIT_SIDE(12, 13, t->lives[2], t->lost_other)
    HIT_SIDE(14, 15, t->lives[2], t->lost_other)
}

/* a puff where the middle was hit, and with some shots a sound */
void show_06098990(Jointed *t)
{
    Body **b = t->bodies;
    int i;

    if (b[0]->is_hit == 1) {
        for (i = 1; i < 6; i++) {
            if (b[i]->is_hit == 1) {
                NO_HARM(i)
            }
        }
    }
}

/* for whoever made the game: which of the bodies was hit, by name */
void tell_06098A64(Jointed *t)
{
    Body **b = t->bodies;
    int i;

    if (b[0]->is_hit == 1) {
        for (i = 0; i < 7; i++) {
            if (b[i + 1]->is_hit == 1) {
                text_x = 2;
                text_y = 20;
                print_line(ram_060B2A78[i]);
            }
        }
    }
    for (i = 8; i < 16; i += 2) {
        if (b[i]->is_hit == 1 && b[i + 1]->is_hit == 1) {
            text_x = 2;
            text_y = 20;
            print_line(ram_060B2A78[i]);
        }
    }
}

#define AIM(n) { \
    Matrix *m = top_matrix; \
    long unused[3]; \
 \
    t->seen[n][0] = (*m)[9]; \
    t->seen[n][1] = (*m)[10]; \
    t->seen[n][2] = (*m)[11]; \
    add_target(t, t->seen[n], &t->can_be_shot[n], 0, t->seen[n]); \
}
void aim_06098B18(Jointed *t)
{
    if (t->is_closed == 1) return;
    AIM(0)
}

void aim_06098B78(Jointed *t)
{
    if (t->is_closed == 1) return;
    AIM(1)
}

#define AIM_AT(n) \
    if (t->is_closed == 1) return; \
    push_matrix(); \
    translate_top_short(ram_060B2AB4[n - 2]); \
    AIM(n) \
    pop_matrix();
void aim_06098BEA(Jointed *t)
{
    AIM_AT(2)
}

void aim_06098C80(Jointed *t)
{
    AIM_AT(3)
}

void aim_06098CFA(Jointed *t)
{
    AIM_AT(4)
}

void aim_06098D90(Jointed *t)
{
    AIM_AT(5)
}

void aim_06098E2C(Jointed *t)
{
    if (t->is_closed == 1) return;
    AIM(6)
}
