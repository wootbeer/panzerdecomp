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
