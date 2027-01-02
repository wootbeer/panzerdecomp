/* 06007810, 060081E4, 06011330, 0601400E, 0602BC9C: odds and ends of a round. */
#include "task.h"
extern void (*steps_0603EF84[])(Task *t);
typedef struct { long a[12]; } Twelve;
extern struct Settings {
    short how, flags;
    void *a, *second;                   /* 04 */
    long b;                             /* 0C */
    Twelve first;                       /* 10 */
} ram_0607FB0C;
typedef struct Settings Settings;
void ram_0600697E(Task *t);
void fall_down(Task *t);
void limit_06011330(Task *t);
void make_way_matrices(Task *t);
void move_wings(Task *t);
void make_flier_matrices(Task *t);
void tell_places(Task *t);
void lean_rider(Task *t);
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
void move_by_orders(Task *t);
void follow_orders(Task *t);
void draw_shown(Task *t);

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
    fall_down(t);
    limit_06011330(t);
    make_way_matrices(t);
    move_wings(t);
    make_flier_matrices(t);
    tell_places(t);
    lean_rider(t);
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
    move_by_orders(t);
    follow_orders(t);
    draw_shown(t);
}
