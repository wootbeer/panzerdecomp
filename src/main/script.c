/* 0601AB6A, 0601AF9C: a small list of orders that a task goes through: to wait, to call something, to go on elsewhere */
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

/* 0601AB6A: the same for something that moves: orders to turn, to spin and to go on, and then the moving itself */
struct Mover;
typedef struct {
    char unknown_00[2];
    short flags;                        /* 02 */
    char unknown_04[4];
    short time;                         /* 08: until the next order */
    char unknown_0a[6];
    long *orders;                       /* 10 */
    char unknown_14[8];
    int (*is_done)(struct Mover *t, long a, long b, long c);    /* 1C */
    char unknown_20[16];
    long wanted[3];                     /* 30 */
} Way;

typedef struct Mover {
    char unknown_00[40];
    Way way;                            /* 28 */
    char unknown_64[140];
    long at[3];                         /* F0 */
    short turn[3];                      /* FC */
    short spin[3];                      /* 102: what a step adds to the turn */
    short faster[3];                    /* 108: and to the spin */
    void (*each)(struct Mover *t);      /* 110: called in each step */
    long speed[3];                      /* 114 */
    short unknown_120[3];
    long unknown_128;                   /* 128 */
    long unknown_12c;                   /* 12C */
    char unknown_130[22];
    short pictures, picture;            /* 146: how many, and which one it is at */
} Mover;

void move_by_orders(Mover *t)
{
    Way *s = &t->way;
    long **at = &s->orders;
    long *wanted = s->wanted;
    long v[3];
    short to[3];
    long n;

    if (*at == 0) goto move;
    t->picture++;
    if (t->picture >= t->pictures) {
        if (s->flags & 8) t->picture = t->pictures - 1;
        else t->picture = 0;
    }
    if (s->is_done) {
        if (s->is_done(t, wanted[0], wanted[1], wanted[2]) == 1) {
            s->is_done = 0;
            s->time = 0;
        } else s->time = 2;
    }
    if (--s->time > 0) goto move;
    do {
        switch (*(*at)++) {
        case 0:
            break;
        case 1:
            s->is_done = (int (*)(Mover *, long, long, long))*(*at)++;
            break;
        case 2:
            wanted[0] = *(*at)++;
            wanted[1] = *(*at)++;
            wanted[2] = *(*at)++;
            break;
        case 3:
            s->flags &= ~8;
            break;
        case 4:
            s->flags |= 8;
            break;
        case 9:
            t->each = (void (*)(Mover *))*(*at)++;
            break;
        case 10:
            t->speed[0] = *(*at)++;
            t->speed[1] = *(*at)++;
            t->speed[2] = *(*at)++;
            break;
        case 11:
            t->unknown_120[0] = *(*at)++;
            t->unknown_120[1] = *(*at)++;
            t->unknown_120[2] = *(*at)++;
            break;
        case 5:
            t->turn[0] = *(*at)++;
            t->turn[1] = *(*at)++;
            t->turn[2] = *(*at)++;
            break;
        case 8:                         /* to turn that way in so many steps */
            to[0] = *(*at)++;
            to[1] = *(*at)++;
            to[2] = *(*at)++;
            n = *(*at)++;
            t->spin[0] = (to[0] - t->turn[0]) / n;
            t->spin[1] = (to[1] - t->turn[1]) / n;
            t->spin[2] = (to[2] - t->turn[2]) / n;
            s->time = n;
            goto move;
        case 6:
            t->spin[0] = *(*at)++;
            t->spin[1] = *(*at)++;
            t->spin[2] = *(*at)++;
            break;
        case 7:
            t->faster[0] = *(*at)++;
            t->faster[1] = *(*at)++;
            t->faster[2] = *(*at)++;
            break;
        case 12:
            t->unknown_128 = *(*at)++;
            break;
        case 13:
            t->pictures = *(*at)++;
            t->unknown_12c = *(*at)++;
            t->picture = 0;
            break;
        case 17:
            *at = (long *)**at;
            t->way.time = 0;
            break;
        case 15:
            ((void (*)(Mover *, long, long, long))**at)(t, v[0], v[1], v[2]);
            (*at)++;
            break;
        case 16:
            v[0] = *(*at)++;
            v[1] = *(*at)++;
            v[2] = *(*at)++;
            break;
        case 18:
            s->time = *(*at)++;
            goto move;
        case 19:
            goto move;
        case 20:
            *at = 0;
            goto move;
        }
    } while (1);
move:
    t->spin[0] += t->faster[0];
    t->spin[1] += t->faster[1];
    t->spin[2] += t->faster[2];
    t->turn[0] += t->spin[0];
    t->turn[1] += t->spin[1];
    t->turn[2] += t->spin[2];
    if (t->each) t->each(t);
    t->at[0] = t->speed[0] + t->at[0];
    t->at[1] = t->speed[1] + t->at[1];
    t->at[2] = t->speed[2] + t->at[2];
}

/* 0601AF9C */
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
