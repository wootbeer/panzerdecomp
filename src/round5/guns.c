/* 060923D0: the large flyer's parts on the radar, its three guns as targets, and what follows them */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "carrier.h"
extern long ram_060B5A6C[], ram_060B5BEC[3][3], ram_0607FD10[];

#define HIT_PART(k) if (t->parts[k].body->is_hit) n = k;
void show_060923D0(Carrier *t)
{
    int n = 0;

    HIT_PART(1)
    HIT_PART(2)
    HIT_PART(3)
    HIT_PART(4)
    HIT_PART(6)
    HIT_PART(7)
    HIT_PART(8)
    HIT_PART(9)
    HIT_PART(11)
    HIT_PART(14)
    HIT_PART(16)
    HIT_PART(18)
    if (n) {
        t->blink = 60;
        t->shown = ram_060B5A6C[n];
    } else t->blink--;
    if (t->blink <= 0) t->shown = ram_060B5A6C[19];
}

#define GUN(left, k, place, flags) \
    if (left) { \
        transform_0601F2BC(ram_060B5BEC[k], at, top_matrix); \
        transform_0601F224(at, place, ram_0607FD10); \
        add_target(t, place, &flags, 0, at); \
    }
void aim_060924D6(Carrier *t)
{
    long at[3];

    GUN(t->left_a, 0, t->gun_a, t->flags_a)
    GUN(t->left_b, 1, t->gun_b, t->flags_b)
    GUN(t->left_c, 2, t->gun_c, t->flags_c)
}
