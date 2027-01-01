/* 060907EC-060909E6: a beam from one of three places of the enemy that sends it. It grows for eight pictures, and then leaves the same way */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "drawing.h"
typedef struct { ENEMY_AT } Sender;
typedef struct {
    TASK
    Sender *parent;
    long count, which;                  /* 14 */
    long at[3];                         /* 1C */
    short angle[3];                     /* 28 */
    Body body;                          /* 30 */
} Beam;
typedef struct { long from[3], to[3]; } Ends;
typedef struct { short x, y; } Pixel;
extern short ram_060B0E98[3][3], ram_060B0EAA[3], ram_060B0EB0[8];
extern long ram_060B0E78[8];
extern short ram_060B0F00[3][3], ram_060B0F12[3], ram_060B0F18[8];
extern long ram_060B0EC0[8], ram_060B0EE0[8];
void draw_060908F0(Beam *t), draw_060909E6(Beam *t);
void draw_06090B70(Ends *ends, long a, long b);
void translate_top_short(short *at);
void translate_top_z(long z);

#define FOLLOW \
    t->at[0] = t->parent->at[0]; \
    t->at[1] = t->parent->at[1]; \
    t->at[2] = t->parent->at[2]; \
    t->angle[0] = 0; \
    t->angle[1] = t->parent->angle[1]; \
    t->angle[2] = 0;
void step_060907EC(Beam *t)
{
    switch (t->step) {
    case 0:
        t->count = 0;
        t->body.place.group = 4;
        add_child((Body *)0, &t->body);
        t->step++;
    case 1:
        if (t->parent->routine == 0) {
            t->step = 3;
            return;
        }
        FOLLOW
        draw_060908F0(t);
        if (++t->count > 8) {
            t->count = 0;
            t->step++;
        }
        break;
    case 2:
        if (t->parent->routine == 0) {
            t->step = 3;
            return;
        }
        FOLLOW
        draw_060909E6(t);
        if (++t->count > 8) {
            t->count = 0;
            t->step++;
        }
        break;
    case 3:
        t->routine = 0;
        break;
    }
}

#define PLACE(places) \
    n = t->count < 7 ? t->count : 7; \
    push_matrix(); \
    translate_top(t->at); \
    rotate_top_y(t->angle[1]); \
    rotate_top_x(t->angle[0]); \
    rotate_top_z(t->angle[2]); \
    translate_top_short(places[t->which]);
#define GET(to) { \
    Matrix *m = top_matrix; \
    to[0] = (*m)[9]; \
    to[1] = (*m)[10]; \
    to[2] = (*m)[11]; }
#define HITS \
    add_to_layer(&t->body, ends->to); \
    HARMS(&t->body, 3, 10, (long *)0) \
    t->body.is_hit = 0; \
    t->body.tests = 1; \
    set_line(&t->body, ends->to, ends->from);
void draw_060908F0(Beam *t)
{
    Ends box, *ends;
    int n;

    PLACE(ram_060B0E98)
    ends = &box;
    GET(ends->from)
    translate_top_z(ram_060B0E78[n]);
    GET(ends->to)
    pop_matrix();
    draw_06090B70(&box, ram_060B0EAA[t->which], ram_060B0EB0[n]);
    HITS
}

void draw_060909E6(Beam *t)
{
    Ends box, *ends;
    int n;

    PLACE(ram_060B0F00)
    translate_top_z(ram_060B0EE0[n]);
    ends = &box;
    GET(ends->to)
    translate_top_z(ram_060B0EC0[n]);
    GET(ends->from)
    pop_matrix();
    draw_06090B70(&box, ram_060B0F12[t->which], ram_060B0F18[n]);
    HITS
}

#define DRAW_BEAM draw_06090B70
#define BEAM_COLOUR 0xf254
#define BEAM_PICTURE 925
#include "beam.inc"
