/* 060A367C: a beast of 28 parts, in seven fours: which of them was hit */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct {
    TASK
    Task *parent;
    long unknown_14[22];
    Body *parts[4], *limbs[6][4];       /* 6C, 7C */
    long place[3], unknown_e8[19];
    short unknown_134, life[1];          /* 134, 136 */
} Beast;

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
