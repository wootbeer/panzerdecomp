/* 06090280: twenty puffs that fall together */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { short xa, ya, width, height; unsigned short picture; } Shape;
typedef struct {
    TASK
    Task *parent;
    long unknown_14, at[3], speed[3], unknown_30[4], pull[3], unknown_4c; /* 14 */
    unsigned long now[20];                       /* 50 */
    long is_small, until;               /* A0 */
} Ruin;
typedef struct { long by[3]; } Spot;
extern char ram_060B58A0[], ram_060B57E0[];     /* Spots, twelve bytes each; Shapes, ten */
#define SPOT(n) ((Spot *)(ram_060B58A0 + (unsigned char)((unsigned char)(n) * 12)))
#define SHAPE(n) ((Shape *)(ram_060B57E0 + (unsigned char)((unsigned char)(n) * 10)))
void draw_0601D4E8(Shape *s, unsigned short control, unsigned short mode, unsigned short colour, void *shades);

void step_06090280(Ruin *t)
{
    Motion *m = (Motion *)t->at;
    long at[3];
    int i;

    switch (t->step) {
    case 0:
        PLAY(26, 127);
        m->at[0] += ram_0607FB70[0];
        m->at[1] += ram_0607FB70[1];
        m->at[2] += ram_0607FB70[2];
        m->speed[0] = 163;
        m->speed[1] = 496;
        m->speed[2] = 0;
        m->unknown_28[0] = 0;
        m->unknown_28[1] = -5;
        m->unknown_28[2] = 0;
        for (i = 0; i < 20; i++) t->now[i] = i;
        t->until = ram_0607CF48.number + 5;
        t->step++;
    case 1:
        m->speed[0] += m->unknown_28[0];
        m->speed[1] += m->unknown_28[1];
        m->speed[2] += m->unknown_28[2];
        m->at[0] += m->speed[0];
        m->at[1] += m->speed[1];
        m->at[2] += m->speed[2];
        for (i = 0; i < 20; i++) {
            at[0] = m->at[0] + SPOT(i)->by[0];
            at[1] = m->at[1] + SPOT(i)->by[1];
            at[2] = m->at[2] + SPOT(i)->by[2];
            if (++t->now[i] >= 19) t->now[i] = 0;
            push_matrix();
            translate_top(at);
            if (t->is_small == 0) draw_0601D4E8(SHAPE(t->now[i]), 0x1000, 136, 0xf408, 0);
            else draw_0601D4E8(SHAPE(t->now[i]), 0x1010, 136, 0xf408, 0);
            pop_matrix();
        }
        if (ram_0607CF48.number == t->until) t->routine = 0;
        break;
    }
}
