/* 0609C3D6: a spark, and how dark what is far off is */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { short xa, ya, width, height; unsigned short picture; } Shape;
typedef struct { TASK Task *parent; long at[3]; short now; } Spark;
extern Shape ram_060C1C04[];
void draw_0601D4E8(Shape *s, unsigned short control, unsigned short mode, unsigned short colour, void *shades);

void step_0609C3D6(Spark *t)
{
    push_matrix();
    translate_top(t->at);
    draw_0601D4E8((Shape *)((char *)ram_060C1C04 + (unsigned char)((unsigned char)t->now * 10)), 0x1000, 136, 0xf404, 0);
    pop_matrix();
    if (++t->now >= 14U) t->routine = 0;
}

void nothing_0609C49E(void)
{
}
