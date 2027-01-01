/* 060A2798: the small ones that fly in a row: how they are hit, and how they are drawn */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct {
    TASK
    Task *parent;
    long unknown_14[3], n, unknown_24[7];
    long turns[3];                      /* 40 */
    char unknown_4c[108];
    long seen[3];                       /* B8 */
    Body body;                          /* C4 */
    short flags, angle;                 /* 144 */
} Small;
void share_06023408(void *shape, long shade);
int is_in_view(long width, long depth);
long shade_0609C96A(long depth);
void draw_0609CA46(void *a, void *b, short angle, void *c, void *d);
#define DEPTH (*(long *)((char *)top_matrix + 44))

int damage_060A2798(Body *b)
{
    int n;

    if (b->hit.group == 1) {
        n = b->hit.c;
        if (n <= 5) n = 6;
        else if (n <= 11) n = 30;
    }
    return n;
}

void begin_060A29D8(Small *t)
{
    int n;

    t->body.place.group = 2;
    n = add_child(0, &t->body);
}

int was_hit_060A29FA(Small *t)
{
    if (t->body.is_hit) {
        ram_06082940[0].gone++;
        return 1;
    }
    return 0;
}

#define TURN(a, b, c) \
    t->turns[0] = ((long *)a)[t->n]; \
    t->turns[1] = ((long *)b)[t->n]; \
    t->turns[2] = ((long *)c)[t->n];

void turn_060A2BD6(Small *t)
{
    TURN(0x29dc6c, 0x29ddfc, 0x29df8c)
}

void turn_060A2C18(Small *t)
{
    TURN(0x29d30c, 0x29d49c, 0x29d62c)
}

void turn_060A2C4A(Small *t)
{
    TURN(0x29d7bc, 0x29d94c, 0x29dadc)
}

void turn_060A2C94(Small *t)
{
    TURN(0x29e11c, 0x29e2ac, 0x29e43c)
}

void turn_060A2CC6(Small *t)
{
    TURN(0x29e5cc, 0x29e75c, 0x29e8ec)
}

void draw_060A2D10(Small *t)
{
    long at[3];

    {
        Matrix *m = top_matrix;

        at[0] = (*m)[9];
        at[1] = (*m)[10];
        at[2] = (*m)[11];
    }
    add_to_layer(&t->body, at);
    HARMS(&t->body, 4, 0, (long *)0)
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_sphere(&t->body, at, 0x500);
    add_target(t, t->seen, &t->flags, 0, at);
    if ((*top_matrix)[11] < 0x4600) draw_0609CA46((void *)0x29ced8, (void *)0x29d294, t->angle, 0, 0);
    else if (is_in_view(*(long *)0x29cef4, *(long *)0x29cef0)) share_06023408((void *)0x29d160, shade_0609C96A(DEPTH));
}
