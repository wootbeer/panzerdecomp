/* 06007810, 060081E4, 06011330, 0601400E, 0602BC9C: odds and ends of a round. */
#include "task.h"
extern void (*steps_0603EF84[])(Task *t);
typedef struct {
    short number, next;                 /* 00 */
    long unknown_04;
    long time;                          /* 08 */
    short angle[3], unknown_12;         /* 0C */
    long at[3];                         /* 14 */
    long unknown_20[4];
    long speed[3];                      /* 30 */
    long start[3];                      /* 3C */
    short unknown_48;
} Way;
extern Way ram_0607CF48;
typedef struct { long a[12]; } Twelve;
extern struct Settings {
    short how, flags;
    void *a, *second;                   /* 04 */
    long b;                             /* 0C */
    Twelve first;                       /* 10 */
} ram_0607FB0C;
typedef struct Settings Settings;
void ram_0600697E(Task *t);
void ram_06010E80(Task *t);
void limit_06011330(Task *t);
void make_way_matrices(Task *t);
void move_wings(Task *t);
void make_flier_matrices(Task *t);
void tell_places(Task *t);
void ram_06011E92(Task *t);
typedef struct {
    char unknown_00[32];
    short unknown_20;                   /* 20 */
    char unknown_22[286];
    short unknown_140, unknown_142;     /* 140 */
    short unknown_144;
} Ship;
typedef struct {
    char unknown_00[13], step, unknown_0e[6];
    long time;                          /* 14 */
} Stepped;
typedef struct { TaskRoutine routine; long time; } Next;
typedef struct {
    long unknown_00;
    short time, unknown_06;             /* 04 */
    short angle[3], unknown_0e;         /* 08 */
    long at[3];                         /* 10 */
    long unknown_1c[4];
    Next *next;                         /* 2C */
} Following;
extern Following *ram_0607CFA4, *parts;
void add_following(Task *t, int n);
typedef struct {
    char unknown_00[13], step, unknown_0e[6];
    short colour;                       /* 14 */
} Fader;
typedef struct {
    short unknown_00[137];
    short unknown_112;                  /* 112 */
    short unknown_114[143];
    short unknown_232;                  /* 232 */
} Sets;
extern Sets register_sets;
extern char ram_060825E0[], ram_06082600;
void fade_06028050(void *to, long colour, int from, int n);
Task *add_task(Task *parent, TaskRoutine routine);
void ram_06015E10(Task *t);
void ram_0601AB6A(Task *t);
void follow_orders(Task *t);
void draw_shown(Task *t);

/* 06006850: the next part of the way */
void start_part(Task *t, short n)
{
    Way *g = &ram_0607CF48;
    Following *p;

    ram_0607CFA4 = parts;
    p = ram_0607CFA4 + n;
    g->number = n;
    g->next = n + 1;
    g->unknown_04 = 0;
    g->time = p->time;
    g->unknown_48 = 0;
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

void choose_06007810(Ship *s)
{
    switch (s->unknown_140) {
    case 0:
    case 1:
    case 2:
    case 4:
        s->unknown_20 = 3;
        s->unknown_144 = 4;
        break;
    case 3:
    case 5:
    case 6:
        s->unknown_20 = 7;
        s->unknown_144 = 5;
        break;
    }
}

void step_06007856(Stepped *t)
{
    (*steps_0603EF84[t->step])((Task *)t);
    t->time++;
}

void step_060081E4(Task *t)
{
    ram_0600697E(t);
    ram_06010E80(t);
    limit_06011330(t);
    make_way_matrices(t);
    move_wings(t);
    make_flier_matrices(t);
    tell_places(t);
    ram_06011E92(t);
}

void step_06011A12(Fader *t)
{
    switch (t->step) {
    case 0:
        register_sets.unknown_232 = 119;
        register_sets.unknown_112 = 119, fade_06028050(ram_060825E0, 0xc210, t->colour, 4);
        t->step++;
    case 1:
        if (!ram_06082600) break;
        register_sets.unknown_112 = register_sets.unknown_232 = 0;
        *(long *)t = 0;
        break;
    }
}

void end_06015DE0(Task *t)
{
    t->routine = 0;
}

void step_06015DE6(Task *t)
{
    ram_06015E10(t);
    ram_0601AB6A(t);
    follow_orders(t);
    draw_shown(t);
}
