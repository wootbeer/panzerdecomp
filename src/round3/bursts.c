/* 0609D3B6: pictures that stand where something was hit, and go through their shapes one by one */
#include "task.h"
#include "enemy.h"
typedef struct { short xa, ya, width, height; unsigned short picture; } Shape;
typedef struct { TASK Task *parent; long at[3]; short now; } Puff;
typedef struct { TASK Task *parent; long unknown_14, at[3]; unsigned long now; } Flash;
void draw_0601D4E8(Shape *s, unsigned short size, unsigned short mode, unsigned short colour, void *shades);
extern char ram_060BBC24[], ram_060BBCB0[], ram_060BBCE2[], ram_060BBD8A[];
extern short ram_060BBD5A[], ram_060BBD72[];

void step_0609D3B6(Puff *t)
{
    push_matrix();
    translate_top(t->at);
    draw_0601D4E8((Shape *)&ram_060BBC24[(unsigned char)((unsigned char)t->now * 10)], 4096, 136, 0xf26c, 0);
    pop_matrix();
    if (++t->now >= 14U) t->routine = 0;
}

void step_0609D428(Puff *t)
{
    push_matrix();
    translate_top(t->at);
    draw_0601D4E8((Shape *)&ram_060BBCB0[(char)((char)t->now * 10)], 4096, 136, 0xf264, 0);
    pop_matrix();
    if (++t->now >= 5U) t->routine = 0;
}

void step_0609D49C(Puff *t)
{
    push_matrix();
    translate_top(t->at);
    draw_0601D4E8((Shape *)&ram_060BBCE2[(char)((char)t->now * 10)], 4096, ram_060BBD5A[t->now], ram_060BBD72[t->now], 0);
    pop_matrix();
    if (++t->now >= 12U) t->routine = 0;
}

void step_0609D530(Flash *t)
{
    push_matrix();
    translate_top(t->at);
    draw_0601D4E8((Shape *)&ram_060BBD8A[(char)((char)t->now * 10)], 4096, 136, 0xf000, 0);
    pop_matrix();
    if (++t->now >= 9) t->routine = 0;
}
