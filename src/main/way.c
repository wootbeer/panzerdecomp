/* 06006850: the way through an episode, place after place */
#include "task.h"
typedef struct {
    short number, next;                 /* 00 */
    long along;                         /* 04: 0x10000 from one place to the next */
    long time;                          /* 08: how far in each step */
    short angle[3], unknown_12;         /* 0C */
    long at[3];                         /* 14 */
    long wide[4];                       /* 20 */
    long speed[3];                      /* 30 */
    long start[3];                      /* 3C */
    short flags, other;                 /* 48: 1: other is next, 2: not on by itself, 4: by its own time, 8: moved by */
    long own_time;                      /* 4C */
    long by[3];                         /* 50 */
} Way;
extern Way ram_0607CF48;
typedef struct { TaskRoutine routine; long time; } Next;
typedef struct {
    short flags, then;                  /* 00: 1: the way goes round here, 2: at is how far, not where */
    short time, faster;                 /* 04 */
    short angle[3], unknown_0e;         /* 08 */
    long at[3];                         /* 10 */
    long wide[4];                       /* 1C */
    Next *next;                         /* 2C */
} Following;
extern Following *ram_0607CFA4, *parts;
Task *add_task(Task *parent, TaskRoutine routine);
void add_following(Task *t, int n);

/* 06006850: the next part of the way */
void start_part(Task *t, short n)
{
    Way *g = &ram_0607CF48;
    Following *p;

    ram_0607CFA4 = parts;
    p = ram_0607CFA4 + n;
    g->number = n;
    g->next = n + 1;
    g->along = 0;
    g->time = p->time;
    g->flags = 0;
    g->start[0] = p->at[0];
    g->start[1] = p->at[1];
    g->start[2] = p->at[2];
    g->at[0] = p->at[0];
    g->at[1] = p->at[1];
    g->at[2] = p->at[2];
    g->angle[0] = p->angle[0];
    g->angle[1] = p->angle[1];
    g->angle[2] = p->angle[2];
    p++;
    g->speed[0] = (p->at[0] - g->at[0]) * p->time >> 8;
    g->speed[1] = (p->at[1] - g->at[1]) * p->time >> 8;
    g->speed[2] = (p->at[2] - g->at[2]) * p->time >> 8;
    add_following(t, n);
}

/* 06006922: a task for each entry of a list */
void add_following(Task *t, int n)
{
    Following *f = &ram_0607CFA4[n];
    Next *p = f->next;
    Task *u;

    if (p != 0) {
        while (p->routine != 0) {
            u = add_task(t, p->routine);
            *(long *)u->data = p->time;
            p++;
        }
    }
}

#define TURN(a, b) ((((a) & 4095) - ((b) & 4095)) & 4095)

/* 06006980: a step along the way, from place to place */
void move_along(Task *t)
{
    Way *g = &ram_0607CF48;
    Following *p = ram_0607CFA4 + g->number;
    Following *q;
    long unused[10];
    long before[3];
    long part;
    int i;

    if (!(ram_0607CF48.flags & 4)) {
        g->time += p->faster;
        if (g->time <= 0) g->time = 1;
        g->along += g->time;
    } else {
        g->along += g->own_time;
    }
    part = g->along >> 8;
    before[0] = g->at[0];
    before[1] = g->at[1];
    before[2] = g->at[2];
    if (part >= 256) {
        part = part & 255;
        g->along &= 0xffff;
        g->number = g->next;
        g->next = g->number + 1;
        p = ram_0607CFA4 + g->number;
        if (ram_0607CF48.flags & 1) {
            ram_0607CF48.flags &= ~1;
            g->next = g->other;
        } else if (!(p->flags & 1)) {
            if (ram_0607CF48.flags & 2) {
                ram_0607CF48.flags &= ~2;
            } else {
                g->number = p->then;
                g->next = g->number + 1;
                p = ram_0607CFA4 + g->number;
            }
        }
        add_following(t, g->number);
        if (!(p->flags & 2)) {
            g->start[0] = p->at[0];
            g->start[1] = p->at[1];
            g->start[2] = p->at[2];
        } else {
            g->start[0] += p->at[0];
            g->start[1] += p->at[1];
            g->start[2] += p->at[2];
        }
        g->time = p->time;
    }
    q = ram_0607CFA4 + g->next;
    if (!(q->flags & 2)) {
        for (i = 2; i >= 0; i--) {
            long n;

            g->at[i] = ((q->at[i] - g->start[i]) * part >> 8) + g->start[i];
            g->angle[i] = (((n = TURN(q->angle[i], p->angle[i])) >= 2048 ? n - 4096 : n) * part >> 8) + p->angle[i];
        }
    } else {
        for (i = 2; i >= 0; i--) {
            long n;

            g->at[i] = (q->at[i] * part >> 8) + g->start[i];
            g->angle[i] = (((n = TURN(q->angle[i], p->angle[i])) >= 2048 ? n - 4096 : n) * part >> 8) + p->angle[i];
        }
    }
    if (!(ram_0607CF48.flags & 8)) ;
    else {
        g->at[0] += g->by[0];
        g->at[1] += g->by[1];
        g->at[2] += g->by[2];
    }
    g->speed[0] = g->at[0] - before[0];
    g->speed[1] = g->at[1] - before[1];
    g->speed[2] = g->at[2] - before[2];
    g->wide[0] = ((q->wide[0] - p->wide[0]) * part >> 8) + p->wide[0];
    g->wide[1] = ((q->wide[1] - p->wide[1]) * part >> 8) + p->wide[1];
    g->wide[2] = ((q->wide[2] - p->wide[2]) * part >> 8) + p->wide[2];
    g->wide[3] = ((q->wide[3] - p->wide[3]) * part >> 8) + p->wide[3];
}
