/* 060904F0-060917F8: what of the third episode's boss can be hit, and what can be aimed at */
#include "body.h"
#include "collide.h"
typedef struct { long at[3], size; } Spot;
extern Spot ram_060B78E4[], ram_060B78F4[], ram_060B7904[], ram_060B7934[], ram_060B7944[], ram_060B7954[], ram_060B7964[], ram_060B7994[], ram_060B79A4[], ram_060B79D4[], ram_060B79E4[], ram_060B7A14[], ram_060B7A24[];
extern long ram_060B7A34[3], ram_060B7A40[3], ram_060B7A4C[3];
extern long difficulty, ram_0608235C;      /* the buttons */
/* one ball: nothing has hit it yet, and it harms with what the boss has */
#define BALL(i, n) \
    HARMS(place[i], 7, t->power, (long *)0) \
    place[i]->is_hit = 0; \
    place[i]->tests = 1; \
    set_sphere(place[i], at, n->size);
#define SPOT(n) \
    push_matrix(); \
    translate_top(n->at); \
    WHERE(at)
/* what was shot can be shot again after 100 pictures */
#define AGAIN(flag, wait) \
    if (flag & 4) { \
        if (++wait > 100) { \
            wait = 0; \
            flag &= ~4; \
        } \
    }

void init_060904F0(Boss *t)
{
    t->left = 2000;
    t->right = 1400;
    t->life = 600;
    switch (difficulty) {
    case 0:
        t->power = 16;
        break;
    case 1:
        t->power = 16;
        break;
    case 2:
        t->power = 32;
        break;
    }
}

void see_06090538(Boss *t, Body **place)
{
    long at[3];

    SPOT(ram_060B78E4)
    BALL(0, ram_060B78E4)
    add_to_layer(place[0], at);
    pop_matrix();
    SPOT(ram_060B78F4)
    BALL(1, ram_060B78F4)
    transform_0601F224(at, t->seen_0, ram_0607FD10);
    if (t->can_be_shot & 1) {
        add_target(t, t->seen_0, &t->flags_0, 0, at);
        add_target(t, t->seen_0, &t->flags_2, 0, at);
    }
    pop_matrix();
    SPOT(ram_060B7904)
    BALL(2, ram_060B7904)
    transform_0601F224(at, t->seen_1, ram_0607FD10);
    if (t->can_be_shot & 1) add_target(t, t->seen_1, &t->flags_1, 0, at);
    pop_matrix();
    AGAIN(t->flags_0, t->wait_0)
    AGAIN(t->flags_1, t->wait_1)
}

void nothing_060907BA(Boss *t, Body **place)
{
}

void nothing_060907BE(Boss *t, Body **place)
{
}

void see_060907C4(Boss *t, Body **place)
{
    long at[3];

    SPOT(ram_060B7934)
    BALL(11, ram_060B7934)
    add_to_layer(place[11], at);
    pop_matrix();
    SPOT(ram_060B7944)
    BALL(12, ram_060B7944)
    transform_0601F224(at, t->seen_2, ram_0607FD10);
    if (t->can_be_shot & 2) {
        add_target(t, t->seen_2, &t->flags_3, 0, at);
        add_target(t, t->seen_2, &t->flags_5, 0, at);
    }
    pop_matrix();
    SPOT(ram_060B7954)
    BALL(13, ram_060B7954)
    transform_0601F224(at, t->seen_3, ram_0607FD10);
    if (t->can_be_shot & 2) add_target(t, t->seen_3, &t->flags_4, 0, at);
    pop_matrix();
    AGAIN(t->flags_3, t->wait_3)
    AGAIN(t->flags_4, t->wait_4)
}

void see_06090A48(Boss *t, Body **place)
{
    long at[3];

    SPOT(ram_060B7964)
    BALL(14, ram_060B7964)
    add_to_layer(place[14], at);
    transform_0601F224(at, t->seen_4, ram_0607FD10);
    if (t->can_be_shot & 4) {
        add_target(t, t->seen_4, &t->flags_6, 0, at);
        add_target(t, t->seen_4, &t->flags_7, 0, at);
        add_target(t, t->seen_4, &t->flags_8, 0, at);
    }
    pop_matrix();
    AGAIN(t->flags_6, t->wait_6)
}

void mark_06090B78(Boss *t, Body **place)
{
}

void mark_06090B7C(Boss *t, Body **place)
{
    long at[3];

    SPOT(ram_060B7994)
    BALL(17, ram_060B7994)
    pop_matrix();
}

void mark_06090C14(Boss *t, Body **place)
{
    long at[3];

    SPOT(ram_060B79A4)
    BALL(18, ram_060B79A4)
    pop_matrix();
}

void mark_06090C90(Boss *t, Body **place)
{
}

void mark_06090CB0(Boss *t, Body **place)
{
    long at[3];

    SPOT(ram_060B79D4)
    BALL(21, ram_060B79D4)
    pop_matrix();
}

void mark_06090D48(Boss *t, Body **place)
{
    long at[3];

    SPOT(ram_060B79E4)
    BALL(22, ram_060B79E4)
    pop_matrix();
}

void mark_06090DC4(Boss *t, Body **place)
{
}

void mark_06090DE4(Boss *t, Body **place)
{
    long at[3];

    SPOT(ram_060B7A14)
    BALL(25, ram_060B7A14)
    pop_matrix();
}

void mark_06090E7C(Boss *t, Body **place)
{
    long at[3];

    SPOT(ram_060B7A24)
    BALL(26, ram_060B7A24)
    pop_matrix();
}

void hit_06090F14(Body *b, char power)
{
    long a[3], c[3], d[3], middle[3];

    push_matrix();
    translate_top(ram_060B7A34);
    WHERE(a)
    pop_matrix();
    push_matrix();
    translate_top(ram_060B7A40);
    WHERE(c)
    pop_matrix();
    push_matrix();
    translate_top(ram_060B7A4C);
    WHERE(d)
    pop_matrix();
    middle[0] = (c[0] + d[0]) / 2;
    middle[1] = (c[1] + d[1]) / 2;
    middle[2] = (c[2] + d[2]) / 2;
    add_to_layer(b, d);
    HARMS(b, 7, power, (long *)0)
    b->is_hit = 0;
    b->tests = 1;
    set_triangle(b, a, c, d);
}

typedef struct { TASK Task *parent; long at[3], speed[3]; long unknown_2c[2]; long where[2], still; long turn[2]; long unknown_48[9]; short number; } Spark;
void step_06091E2E();
void step_06092024();
void start_060916CE(Spark *p, long *at, int n);
extern long ram_060B7A70[16][3], ram_060B7B30[16][3];
extern Matrix ram_0607FCE0;
void sparks_06091668(Boss *t, Body *b);
void splash_060915F2(Boss *t, Body *b);
/* this one was hit: it takes something from what is left, and lights up for a moment */
#define WEAKEN(n, rest, bit, lamp) \
    place[n]->is_hit = 0; \
    if (t->unknown_175) { \
        if ((rest -= place[n]->hit.d) < 0) rest = 0; \
        if (t->unknown_1ea & bit && !lamp) lamp++; \
    }
#define WINK(lamp) if (lamp) lamp = (lamp + 1) & 3;
/* here a shot does nothing */
#define SPLASHES(n) \
    if (place[n]->is_hit) { \
        Body **b; \
\
        splash_060915F2(t, *(b = &place[n])); \
        (*b)->is_hit = 0; \
    }

/* what the shots did: its two sides and its front lose strength, the other parts don't */
void hit_06091056(Boss *t, Body **place)
{
    WINK(t->lit)
    if (place[1]->is_hit) {
        WEAKEN(1, t->left, 1, t->lit)
        sparks_06091668(t, place[1]);
        PLAY(21, 80)
    } else if (place[2]->is_hit) {
        WEAKEN(2, t->left, 1, t->lit)
        sparks_06091668(t, place[2]);
        PLAY(21, 80)
    }
    WINK(t->other_lit)
    if (place[12]->is_hit) {
        WEAKEN(12, t->right, 2, t->other_lit)
        sparks_06091668(t, place[12]);
        PLAY(21, 80)
    } else if (place[13]->is_hit) {
        WEAKEN(13, t->right, 2, t->other_lit)
        sparks_06091668(t, place[13]);
        PLAY(21, 80)
    }
    WINK(t->third_lit)
    if (place[14]->is_hit) {
        WEAKEN(14, t->life, 4, t->third_lit)
        PLAY(21, 80)
    }
    SPLASHES(3)
    else SPLASHES(4)
    else SPLASHES(5)
    else SPLASHES(6)
    else SPLASHES(7)
    else SPLASHES(8)
    else SPLASHES(9)
    else SPLASHES(10)
    else SPLASHES(16)
    else SPLASHES(17)
    else SPLASHES(18)
    else SPLASHES(20)
    else SPLASHES(21)
    else SPLASHES(22)
    else SPLASHES(24)
    else SPLASHES(25)
    else SPLASHES(26)
    place[0]->is_hit = 0;
    place[11]->is_hit = 0;
    place[15]->is_hit = 0;
    place[19]->is_hit = 0;
    place[23]->is_hit = 0;
}

void splash_060915F2(Boss *t, Body *b)
{
    if (b->hit.group == 1) {
        int how = b->hit.c;

        if (how == 0 || how == 6) {
            Spark *p = (Spark *)add_task(t, step_06091E2E);
            long *at = b->touched;

            p->where[0] = at[0];
            p->where[1] = at[1];
            p->still = at[2];
            PLAY(26, 127)
        }
    }
}

void sparks_06091668(Boss *t, Body *b)
{
    long *from = b->touched, at[3];
    int i;

    transform_0601F224(from, at, ram_0607FCE0);
    if (at[1] > 0x12c00) {
        for (i = 0; i < 8; i++) start_060916CE((Spark *)add_task(t, step_06092024), at, i);
    }
}

void start_060916CE(Spark *p, long *at, int n)
{
    p->at[0] = at[0];
    p->at[1] = at[1];
    p->at[2] = at[2];
    p->speed[0] = ram_060B7A70[(unsigned char)n][0];
    p->speed[1] = ram_060B7A70[(unsigned char)n][1];
    p->speed[2] = ram_060B7A70[(unsigned char)n][2];
    p->still = 0;
    p->turn[0] = ram_060B7B30[(unsigned char)n][1];
    p->turn[1] = 0;
    p->number = n;
}

/* the eyes in front, on the sides and behind can't be shot any more */
void close_06091730(Boss *t)
{
    t->can_be_shot &= 254;
    t->flags_0 = 2;
    t->flags_1 = 2;
    t->flags_2 = 2;
}

void close_0609174C(Boss *t)
{
    t->can_be_shot &= 253;
    t->flags_3 = 2;
    t->flags_4 = 2;
    t->flags_5 = 2;
}

void close_06091768(Boss *t)
{
    t->can_be_shot &= 251;
    t->flags_6 = 2;
    t->flags_7 = 2;
    t->flags_8 = 2;
}

/* the last of the parts that was hit, or -1; the first of each group doesn't count */
int which_0609178C(Body **place)
{
    int i, n = -1;

    for (i = 26; i >= 0; i--) {
        if (i != 0 && i != 11 && i != 15 && i != 19 && i != 23 && place[i]->is_hit) {
            n = i;
            break;
        }
    }
    if (n == -1) ;              /* looked at, and nothing done */
    return n;
}

void hurry_060917CC(void)
{
    if (ram_0607CF48.number < 109 && ram_0608235C & 0x4000) {
        ram_0607CF48.flags |= 1;
        ram_0607CF48.life = 109;
    }
}

void nothing_060917F8(void)
{
}
