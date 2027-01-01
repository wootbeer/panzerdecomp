/* 06098F08: whether a large one's two pairs are hit, and how much of its life is left */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { Body *body[2]; } HungPair;
typedef struct { TASK Task *parent; long unknown_14[22]; HungPair second, first; long unknown_7c[13]; short unknown_b0, life[1]; char is_beaten; } Paired;
typedef struct { char unknown_00[104]; long to[3]; } Flash;
void step_0601D070(Flash *t);

#define HURTS(pair) \
    if (pair.body[0]->is_hit && pair.body[1]->is_hit) { \
        long *to; \
        Flash *f; \
 \
        switch (pair.body[1]->hit.c) { \
        case 0: \
            t->life[0] -= 6; \
            break; \
        case 6: \
            t->life[0] -= 12; \
            break; \
        } \
        if (t->life[0] > 0) { \
            to = pair.body[1]->touched; \
            f = (Flash *)add_task(t, step_0601D070); \
            f->to[0] = to[0]; \
            f->to[1] = to[1]; \
            f->to[2] = to[2]; \
            PLAY(18, 127) \
            if (t->life[0] - 60 < 0) t->is_beaten = 1; \
        } else return 1; \
    }

int hurt_06098F08(Paired *t)
{
    HURTS(t->first)
    HURTS(t->second)
    return 0;
}
