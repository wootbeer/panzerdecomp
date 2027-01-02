/* 060A5CA8: what is heard and seen when one of the large ones falls: explosions behind it, one after the other (one file in the game) */
#include "task.h"
#include "enemy.h"
typedef struct { TASK Task *parent; long unknown_14[3], phase, left, unknown_28, at[3]; } Falling;
typedef struct { TASK Task *parent; long unknown_14[3], at[3]; } Blast;
typedef struct { TASK Task *parent; long at[3], speed[3]; } Smoke;
typedef struct { TASK Task *parent; long unknown_14[2], at[3], unknown_28[15], pace; } Shot;
void step_0601CAFC(Shot *t);
void step_0609C4A2(Smoke *t);
void step_0609D0CE(Blast *t);
void step_0609D480(Blast *t);

#define WAIT() \
        if (--t->left <= 0) t->phase++; \
        break;
#define BLAST(routine, then) { \
            Blast *p = (Blast *)add_task(t, routine); \
\
            p->at[0] = at[0]; \
            p->at[1] = at[1] + -0x2e00; \
            p->at[2] = at[2] + 0x3200; \
        } \
        t->left = then; \
        t->phase++;
#define SMOKE(then, next) { \
            Smoke *p = (Smoke *)add_task(t, step_0609C4A2); \
\
            p->at[0] = at[0]; \
            p->at[1] = at[1] + -0x2e00; \
            p->at[2] = at[2] + 0x6400; \
            p->speed[0] = 0; \
            p->speed[1] = -0x200; \
            p->speed[2] = ram_0607FB7C[2]; \
        } \
        t->left = then; \
        next;
#define SHOT(then) { \
            Shot *p = (Shot *)add_task(t, step_0601CAFC); \
\
            p->at[0] = at[0]; \
            p->at[1] = at[1]; \
            p->at[2] = at[2]; \
            PLAY(17, 127) \
            p->pace = 0x400; \
        } \
        t->left = then; \
        t->phase++;

void step_060A5CA8(Falling *t)
{
    long *at = t->at;

    switch (t->phase) {
    case 0:
        t->left = 146;
        t->phase++;
    case 1:
        WAIT()
    case 2:
        BLAST(step_0609D480, 6)
    case 3:
        WAIT()
    case 4:
        BLAST(step_0609D0CE, 6)
    case 5:
        WAIT()
    case 6:
        BLAST(step_0609D0CE, 8)
    case 7:
        WAIT()
    case 8:
        BLAST(step_0609D0CE, 6)
    case 9:
        WAIT()
    case 10:
        BLAST(step_0609D0CE, 88)
    case 11:
        WAIT()
    case 12:
        SMOKE(20, t->phase++)
    case 13:
        WAIT()
    case 14:
        SMOKE(24, t->phase++)
    case 15:
        WAIT()
    case 16:
        SMOKE(100, t->phase++)
    case 17:
        WAIT()
    case 18:
        BLAST(step_0609D0CE, 6)
    case 19:
        WAIT()
    case 20:
        BLAST(step_0609D0CE, 6)
    case 21:
        WAIT()
    case 22:
        BLAST(step_0609D0CE, 8)
    case 23:
        WAIT()
    case 24:
        BLAST(step_0609D480, 8)
    case 25:
        WAIT()
    case 26:
        BLAST(step_0609D0CE, 86)
    case 27:
        WAIT()
    case 28:
        SMOKE(20, t->phase++)
    case 29:
        WAIT()
    case 30:
        SMOKE(22, t->phase++)
    case 31:
        WAIT()
    case 32:
        SMOKE(144, t->phase = 49)
    case 33:
        WAIT()
    case 34:
        SHOT(20)
    case 35:
        WAIT()
    case 36:
        SHOT(100)
    case 37:
        WAIT()
    case 38:
        SHOT(20)
    case 39:
        WAIT()
    case 40:
        SHOT(100)
    case 41:
        WAIT()
    case 42:
        SHOT(20)
    case 43:
        WAIT()
    case 44:
        SHOT(100)
    case 45:
        WAIT()
    case 46:
        SHOT(20)
    case 47:
        WAIT()
    case 48:
        SHOT(100)
    case 49:
        break;
    }
}
