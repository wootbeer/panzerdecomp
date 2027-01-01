/* 060963A4: the large flyer: how strong it still is, and how it is drawn */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "carrier.h"
typedef struct { TASK Carrier *carrier; char unknown_14[296]; short wait; } Watch;
typedef struct { char unknown_00[8]; long left, full; } Strength;
extern Strength ram_06082930;
extern short ram_060B6E50[];            /* the shades of what was hit */
void translate_top_by(long x, long y, long z);
void translate_top_y(long y);
void translate_top_z(long z);
void share_06023408(void *shape, unsigned short shade);
int size_0609330A(long depth);
int shade_060933F2(long depth, short left);
#define DEPTH (*(long *)((char *)top_matrix + 44))

void step_060963A4(Watch *t)
{
    Carrier *c = t->carrier;
    short left;

    if (c->routine == 0) {
        t->routine = 0;
        return;
    }
    switch (t->step) {
    case 0:
        ram_06082930.full = ram_06082930.left = 450;
        t->step++;
        break;
    case 1:
        left = c->left_a + c->left_b + c->left_c;
        ram_06082930.left = left;
        if (left <= 0) t->step++;
        break;
    case 2:
        if (c->step >= 5) {
            t->wait = 80;
            t->step++;
        }
        break;
    case 3:
        if (--t->wait <= 0) t->step++;
        break;
    case 4:
        ram_06082930.full = ram_06082930.left = c->until;
        t->step++;
        break;
    case 5:
        ram_06082930.left = c->until;
        break;
    }
}

#define GUN(n, move, angle, shape, n_left) \
    push_matrix(); \
    move; \
    rotate_top_y(angle); \
    if (t->hit[n]) shade = ram_060B6E50[t->hit[n] - 1]; \
    else shade = shade_060933F2(DEPTH, t->n_left); \
    share_06023408((void *)shape, shade); \
    pop_matrix();

void draw_06096470(Carrier *t)
{
    unsigned short shade;

    push_matrix();
    shade = size_0609330A(DEPTH);
    share_06023408((void *)0x28fe0c, shade);
    share_06023408((void *)0x28fe1c, shade);
    share_06023408((void *)0x28fe2c, shade);
    share_06023408((void *)0x28fe3c, shade);
    if (t->hit[3]) shade = ram_060B6E50[t->hit[3] - 1];
    share_06023408(*(void **)t->others, shade);
    push_matrix();
    translate_top_by(0xf66, -0x414e, -0x28e5);
    rotate_top_z(-5);
    rotate_top_y(-327);
    rotate_top_x(369);
    scale_top_y(0xff3b);
    scale_top_z(0x100c4);
    share_06023408((void *)0x28fe8c, size_0609330A(DEPTH));
    pop_matrix();
    GUN(1, translate_top_by(-0x380, 0x1c8d, -0x2b13), t->gun_turns[0], 0x28fe5c, left_b)
    GUN(2, translate_top_y(0x106a); translate_top_z(-0x2413), t->gun_turns[2], 0x28fe6c, left_c)
    GUN(0, translate_top_y(0x27b0); translate_top_z(-0x2493), t->gun_turns[1], 0x28fe7c, left_a)
    push_matrix();
    translate_top_by(-0x800, -0x2dc2, 0x1ba4);
    rotate_top_y(t->top_turn);
    scale_top_y(t->size);
    share_06023408(*(void **)t->shapes, size_0609330A(DEPTH));
    pop_matrix();
    pop_matrix();
}

void draw_060966E8(Carrier *t)
{
    unsigned short shade;

    push_matrix();
    shade = size_0609330A(DEPTH);
    share_06023408((void *)0x28fe0c, shade);
    share_06023408((void *)0x28fe1c, shade);
    share_06023408((void *)0x28fe2c, shade);
    push_matrix();
    translate_top_by(0xf66, -0x414e, -0x28e5);
    rotate_top_z(-5);
    rotate_top_y(-327);
    rotate_top_x(369);
    scale_top_y(0xff3b);
    scale_top_z(0x100c4);
    share_06023408((void *)0x28fe8c, size_0609330A(DEPTH));
    pop_matrix();
    pop_matrix();
}

/* its guns are gone */
void draw_060967BC(Carrier *t)
{
    unsigned short shade;

    push_matrix();
    shade = size_0609330A(DEPTH);
    share_06023408((void *)0x28fe0c, shade);
    share_06023408((void *)0x28fe1c, shade);
    share_06023408((void *)0x28fe2c, shade);
    share_06023408((void *)0x28fe3c, shade);
    if (t->hit[3]) shade = ram_060B6E50[t->hit[3] - 1];
    share_06023408(*(void **)t->others, shade);
    push_matrix();
    translate_top_by(0xf66, -0x414e, -0x28e5);
    rotate_top_z(-5);
    rotate_top_y(-327);
    rotate_top_x(369);
    scale_top_y(0xff3b);
    scale_top_z(0x100c4);
    share_06023408((void *)0x28fe8c, size_0609330A(DEPTH));
    pop_matrix();
    push_matrix();
    translate_top_by(-0x800, -0x2dc2, 0x1ba4);
    rotate_top_y(t->top_turn);
    scale_top_y(t->size);
    share_06023408(*(void **)t->shapes, size_0609330A(DEPTH));
    pop_matrix();
    pop_matrix();
}

/* what it loses flies along a curve */
typedef struct { TASK Task *parent; char unknown_14[298]; short picture; } Lost;
#define PLACES(a) ((long *)(a))[t->picture]
#define TURNS(a) ((short *)(a))[t->picture]
void step_06096988(Lost *t)
{
    switch (t->step) {
    case 0:
        t->picture = 0;
        t->step++;
    case 1:
        push_matrix();
        translate_top_by(ram_0607CF48.at[0] + PLACES(0x28ff2c), ram_0607CF48.at[1] + PLACES(0x290574),
            ram_0607CF48.at[2] + PLACES(0x290bbc));
        rotate_top_z(TURNS(0x29184c));
        rotate_top_y(TURNS(0x291528));
        rotate_top_x(TURNS(0x291204));
        share_06023408((void *)0x28fe8c, size_0609330A(DEPTH));
        pop_matrix();
        if (++t->picture == 401) t->step++;
        break;
    case 2:
        t->routine = 0;
        break;
    }
}

void draw_0609690C(Carrier *t)
{
    unsigned short shade;

    push_matrix();
    shade = size_0609330A(DEPTH);
    share_06023408((void *)0x28fe0c, shade);
    share_06023408((void *)0x28fe1c, shade);
    share_06023408((void *)0x28fe2c, shade);
    share_06023408((void *)0x28fe3c, shade);
    push_matrix();
    translate_top_by(-0x800, -0x2dc2, 0x1ba4);
    rotate_top_y(t->top_turn);
    scale_top_y(t->size);
    share_06023408(*(void **)t->shapes, size_0609330A(DEPTH));
    pop_matrix();
    pop_matrix();
}
