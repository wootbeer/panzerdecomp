/* 0601E8CA: pictures shown one after another, each for its time, as a list tells. */
#include "drawing.h"

typedef struct {
    long wait;                          /* less than 0: the end */
    long show;
    long picture;
    short at[2];
} Scene;

typedef struct Task Task;
typedef struct {
    void (*run)(Task *t);
    char unknown_04[9], step, unknown_0e[2];
    long *parent;                       /* 10 */
    Scene *scenes;                      /* 14 */
    long time;                          /* 18 */
    short at[2];                        /* 1C */
    long picture;                       /* 20 */
} Reel;

extern long ram_0604CF3C;

#pragma inline(add_entry)
static void add_entry(Drawn *d, long depth)
{
    Entry *n = d->next;

    n->depth = depth >> 4;
    n->first = d->last;
    n->last = d->last;
    d->next++;
    d->count++;
}

/* by its own count of pictures */
void step_0601E8CA(Reel *t)
{
    Drawn *d;
    Scene *s;
    Command *c;
    Picture *p;

    if (*t->parent == 0) {
        t->run = 0;
        return;
    }
    switch (t->step) {
    case 0:
        t->time = t->scenes->wait;
        if (t->time < 0) {
            t->run = 0;
            return;
        }
        t->step++;
    case 1:
        if (t->time-- != 0) break;
        s = t->scenes;
        t->time = s->show;
        t->picture = s->picture;
        t->at[0] = s->at[0];
        t->at[1] = s->at[1];
        t->scenes = s + 1;
        t->step++;
    case 2:
        d = &drawn;
        c = d->command++;
        c->control = 0x1000;
        c->mode = 128;
        c->colour = 0;
        p = &pictures[t->picture];
        c->address = p->address;
        c->size = p->size;
        c->xa = t->at[0];
        c->ya = -t->at[1];
        d->last = ((long)c - COMMANDS) >> 3;
        d->commands++;
        add_entry(d, 0);
        if (--t->time == 0) t->step = 0;
        break;
    }
}

/* by the film's */
void step_0601E9DA(Reel *t)
{
    Drawn *d;
    Scene *s;
    Command *c;
    Picture *p;

    if (*t->parent == 0) {
        t->run = 0;
        return;
    }
    switch (t->step) {
    case 0:
        t->time = t->scenes->wait;
        if (t->time < 0) {
            t->run = 0;
            return;
        }
        t->step++;
    case 1:
        if (ram_0604CF3C < t->time) break;
        s = t->scenes;
        t->time = s->show;
        t->picture = s->picture;
        t->at[0] = s->at[0];
        t->at[1] = s->at[1];
        t->scenes = s + 1;
        t->step++;
    case 2:
        d = &drawn;
        c = d->command++;
        c->control = 0x1000;
        c->mode = 128;
        c->colour = 0;
        p = &pictures[t->picture];
        c->address = p->address;
        c->size = p->size;
        c->xa = t->at[0];
        c->ya = -t->at[1];
        d->last = ((long)c - COMMANDS) >> 3;
        d->commands++;
        add_entry(d, 0);
        if (ram_0604CF3C >= t->time) t->step = 0;
        break;
    }
}
