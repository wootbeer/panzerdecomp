/* 06011A12, 06015DE0, 06015DE6: odds and ends of a round. */
#include "task.h"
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
