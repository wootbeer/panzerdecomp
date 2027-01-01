/* 06096AE0: three parts that turn together, each with a shade of its own when it was hit */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { TASK Task *parent; char unknown_14[68]; short turns[13]; signed char hit_c, hit_a, hit_b; } Winged;
void share_06023408(void *shape, unsigned short shade);
void translate_top_y(long y);
void translate_top_z(long z);
int shade_060933F2(long depth, short left);
#define DEPTH (*(long *)((char *)top_matrix + 44))

void draw_06096AE0(Winged *t)
{
    push_matrix();
    push_matrix();
    translate_top_by(-0x380, 0x1c8d, -0x2b13);
    rotate_top_x(t->turns[0]);
    share_06023408((void *)0x28fe5c, shade_060933F2(DEPTH, t->hit_a));
    pop_matrix();
    push_matrix();
    translate_top_y(0x106a);
    translate_top_z(-0x2413);
    rotate_top_x(t->turns[0]);
    share_06023408((void *)0x28fe6c, shade_060933F2(DEPTH, t->hit_b));
    pop_matrix();
    push_matrix();
    translate_top_y(0x27b0);
    translate_top_z(-0x2493);
    rotate_top_x(t->turns[0]);
    share_06023408((void *)0x28fe7c, shade_060933F2(DEPTH, t->hit_c));
    pop_matrix();
    pop_matrix();
}
