/* 060B0A7E: nine parts of a large one seen from far off: each only if it is in view, darker the farther it is */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { char unknown_00[24]; long depth, width; void *far; } Shape;
void share_06023408(void *shape, long shade);
int is_in_view(long width, long depth);
long shade_0609C96A(long depth);
#define DEPTH (*(long *)((char *)top_matrix + 44))
#define DRAW_FAR(at) \
    Shape *s = (Shape *)at; \
 \
    if (is_in_view(s->width, s->depth)) share_06023408(s->far, shade_0609C96A(DEPTH));

void draw_060B0A7E(void)
{
    DRAW_FAR(0x2c10e4)
}

void draw_060B0AAC(void)
{
    DRAW_FAR(0x2c1110)
}

void draw_060B0AF4(void)
{
    DRAW_FAR(0x2c113c)
}

void draw_060B0B22(void)
{
    DRAW_FAR(0x2c1168)
}

void draw_060B0B68(void)
{
    DRAW_FAR(0x2c1194)
}

void draw_060B0B96(void)
{
    DRAW_FAR(0x2c11c0)
}

void draw_060B0BDC(void)
{
    DRAW_FAR(0x2c11ec)
}

void draw_060B0C0A(void)
{
    DRAW_FAR(0x2c1218)
}

void draw_060B0C50(void)
{
    DRAW_FAR(0x2c15f8)
}
