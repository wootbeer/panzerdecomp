/* 0601AF9C: a small list of orders that a task goes through: to wait, to call something, to go on elsewhere */
#include "task.h"

typedef struct Actor Actor;

typedef struct {
    char unknown_00[10];
    short time;                         /* 0A: until the next order */
    char unknown_0c[8];
    long *orders;                       /* 14 */
    char unknown_18[8];
    int (*is_done)(Actor *t, long a, long b, long c);   /* 20: it goes on when this says 1 */
    char unknown_24[24];
    long wanted[3];                     /* 3C: what that is given */
} Script;

struct Actor {
    char unknown_00[40];
    Script script;                      /* 28 */
    char unknown_70[188];
    long unknown_12c;                   /* 12C */
    char unknown_130[22];
    short unknown_146, unknown_148;     /* 146 */
};

void follow_orders(Actor *t)
{
    Script *s = &t->script;
    long **at = &s->orders;
    long *wanted = s->wanted;
    long v[3];

    if (s->is_done) {
        if (s->is_done(t, wanted[0], wanted[1], wanted[2]) == 1) {
            s->is_done = 0;
            s->time = 0;
        } else s->time = 2;
    }
    if (*at == 0) return;
    if (--s->time > 0) return;
    while (1) {
        switch (*(*at)++) {
        case 0:
            break;
        case 1:
            s->is_done = (int (*)(Actor *, long, long, long))*(*at)++;
            break;
        case 2:
            wanted[0] = *(*at)++;
            wanted[1] = *(*at)++;
            wanted[2] = *(*at)++;
            break;
        case 3:
            ((void (*)(Actor *, long, long, long))**at)(t, v[0], v[1], v[2]);
            (*at)++;
            break;
        case 4:
            v[0] = *(*at)++;
            v[1] = *(*at)++;
            v[2] = *(*at)++;
            break;
        case 5:
            *at = (long *)**at;
            t->script.time = 0;
            break;
        case 6:
            s->time = *(*at)++;
            return;
        case 7:
            return;
        case 8:
            *at = 0;
            return;
        case 9:
            t->unknown_146 = *(*at)++;
            t->unknown_12c = *(*at)++;
            t->unknown_148 = 0;
            break;
        }
    }
}
