/* 0609C254: sixteen sparks that fly apart */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { short xa, ya, width, height; unsigned short picture; } Shape;
typedef struct { long *x, *y, *z, unknown_0c; } Fly;
typedef struct { TASK Task *parent; long at[3], unknown_20[11]; short turns[20]; char picture, wait; short now, size; } Ring;
extern Shape ram_060C1A9C[7];
extern Fly ram_060C1B04[];
extern short ram_060C1AE2[];
int is_in_view(long width, long depth);
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void draw_0601D4E8(Shape *s, unsigned short control, unsigned short mode, unsigned short colour, void *shades);

void step_0609C254(Ring *t)
{
    short i, mode;

    switch (t->step) {
    case 0:
        t->wait = 2;
        t->step++;
    case 1:
        if (t->now >= 59) t->routine = 0;
        t->size = ram_060C1AE2[t->now >> 2];
        mode = 0x88;
        if (t->now >= 56) mode = 0x188;
        for (i = 0; i < 16; i++) {
            push_matrix();
            translate_top(t->at);
            rotate_top_y(t->turns[0]);
            translate_top_x(ram_060C1B04[i].x[t->now]);
            translate_top_y(ram_060C1B04[i].y[t->now]);
            translate_top_z(ram_060C1B04[i].z[t->now]);
            if (is_in_view(0, -0x1400)) draw_0601D4E8(&ram_060C1A9C[t->picture], 0x1000, mode, t->size, 0);
            pop_matrix();
        }
        if (--t->wait <= 0) {
            if (++t->picture >= 7) t->picture = 0;
            t->wait = 2;
        }
        t->now++;
        break;
    }
}
