/* 06011DBC: what something is doing, and what it is to do next. */

typedef struct {
    short flags;                        /* 00: 2: what it was doing is done */
    short wanted, now;                  /* 02 */
    short unknown_06[3];
    short time;                         /* 0C */
} State;
#define IS_STATE_DONE(s) ((s)->flags & 2 ? 1 : 0)
#include "task.h"
typedef struct { long a[12]; } Twelve;
extern struct Settings {
    short how, flags;
    void *a, *second;                   /* 04 */
    long b;                             /* 0C */
    Twelve first;                       /* 10 */
} ram_0607FB0C;
typedef struct Settings Settings;
typedef struct {
    short flags, usual, now, unknown_06, mode;
} Choice;
extern long ram_06082358;
extern struct { long unknown_00[6], a, b; } ram_06081FD8;
struct Keys { long unknown_00[6], a, b; };

void change_state(State *s)
{
    if (s->now != s->wanted) {
        s->now = s->wanted;
        s->wanted = 0;
        s->time = 0;
    }
}

/* only to a higher one */
void raise_state(State *s)
{
    if (s->now < s->wanted) {
        s->now = s->wanted;
        s->wanted = 0;
        s->time = 0;
    }
}

void change_state_when_done(State *s)
{
    if (IS_STATE_DONE(s)) {
        s->now = s->wanted;
        s->wanted = 0;
    }
}

void raise_state_or_when_done(State *s)
{
    if (s->now < s->wanted) {
        s->now = s->wanted;
        s->wanted = 0;
        s->time = 0;
    }
    if (IS_STATE_DONE(s)) {
        s->now = s->wanted;
        s->wanted = 0;
    }
}

void next_state_when_done(State *s)
{
    if (IS_STATE_DONE(s)) s->now++;
}

void end_state_when_done(State *s)
{
    if (IS_STATE_DONE(s)) {
        s->now = 0;
        s->wanted = 0;
    }
}

void nothing_06011E8A(void)
{
}

void nothing_06011E8E(void)
{
}

/* 06011E92: the rider bends towards how it is to sit, step by step: nine turns twice */
typedef struct { short a[9]; } Nine;
typedef struct {
    char unknown_00[30];
    short leaning;                      /* 1E: 1, 2: up or down; 4, 8: to a side */
    char unknown_20[98];
    short staged[42];                   /* 82 */
    Nine up;                            /* D6 */
    Nine aside;                         /* E8 */
    short now;                          /* FA */
} Leaning;
extern Nine ram_06040BC4, ram_06040BD6, ram_06040BE8, ram_06040BFA, ram_06040C0C;
extern short ram_0607FB9A;
extern char ram_06044EB4[];
typedef struct { void (*of[4])(Task *t); } Routines;
extern Routines ram_06044FB4;
void *next_06013EFC(Task *t, void *stages, void *s);
void lean_rider(Task *t)
{
    Leaning *w = (Leaning *)((char *)t + 28);
    Routines routines;
    Nine to;
    int i;
    short *p;

    routines = ram_06044FB4;
    if (ram_0607FB9A < 256) {
        for (i = 8; i >= 0; i--) to.a[i] = ram_06040C0C.a[i];
    } else {
        for (p = &to.a[8]; p >= to.a; p--) *p = 0;
    }
    if (w->leaning & 1) {
        for (i = 8; i >= 0; i--) to.a[i] += ram_06040BC4.a[i];
    } else if (w->leaning & 2) {
        for (i = 8; i >= 0; i--) to.a[i] -= ram_06040BC4.a[i];
    }
    i = 8;
    do {
        if (w->up.a[i] > to.a[i]) {
            if (w->up.a[i] - to.a[i] < ram_06040BE8.a[i]) w->up.a[i] = to.a[i];
            else w->up.a[i] -= ram_06040BE8.a[i];
        } else {
            if (to.a[i] - w->up.a[i] < ram_06040BE8.a[i]) w->up.a[i] = to.a[i];
            else w->up.a[i] += ram_06040BE8.a[i];
        }
    } while (--i >= 0);
    if (w->leaning & 8) {
        for (i = 8; i >= 0; i--) to.a[i] = ram_06040BD6.a[i];
    } else if (w->leaning & 4) {
        for (i = 8; i >= 0; i--) to.a[i] = -ram_06040BD6.a[i];
    } else {
        for (p = &to.a[8]; p >= to.a; p--) *p = 0;
    }
    i = 8;
    do {
        if (w->aside.a[i] > to.a[i]) {
            if (w->aside.a[i] - to.a[i] < ram_06040BFA.a[i]) w->aside.a[i] = to.a[i];
            else w->aside.a[i] -= ram_06040BFA.a[i];
        } else {
            if (to.a[i] - w->aside.a[i] < ram_06040BFA.a[i]) w->aside.a[i] = to.a[i];
            else w->aside.a[i] += ram_06040BFA.a[i];
        }
    } while (--i >= 0);
    if (w->now < 14) next_06013EFC(t, ram_06044EB4, w->staged);
    else routines.of[w->now - 14](t);
}

void choose_0601226C(Choice *c)
{
    long held;
    struct Keys *k;

    if (c->mode == 4) {
        held = ram_06082358;
        k = (struct Keys *)&ram_06081FD8;
        if (k->a & held | k->b & held) c->now++;
    }
    if (c->flags & 2 ? 1 : 0) c->now = c->usual;
}

void choose_060122BC(Choice *c)
{
    long held;
    struct Keys *k;

    if (c->mode == 8) {
        held = ram_06082358;
        k = (struct Keys *)&ram_06081FD8;
        if (k->a & held | k->b & held) c->now++;
    }
    if (c->flags & 2 ? 1 : 0) c->now = c->usual;
}
