/* 060A295C: two ways to draw a beam from one place to another */
#include "drawing.h"
typedef struct { long from[3], to[3]; } Ends;
typedef struct { short x, y; } Pixel;
typedef struct { Pixel a, b, c, d; } Corners;
#define DRAW_BEAM draw_060A2B9C
#define BEAM_COLOUR 0xf23c
#define BEAM_PICTURE 612
void draw_clear_surface(Corners *p, long depth, short look);
#define SINES ((long *)0x200000)
#define COSINES ((long *)0x201000)
int clip_06026BBC(Ends *from, Ends *to);
int project(long *v, Pixel *to);
short arctangent(long y, long x);
long fixed_mul(long a, long b);

/* clear, in a colour that changes */
void draw_060A295C(Ends *ends, short look)
{
    Ends seen;
    long wide[3];
    Corners corner;
    Pixel half[2];
    short across[2], up[2];
    short angle;

    if (!clip_06026BBC(ends, &seen)) return;
    project(seen.from, &corner.a);
    project(seen.to, &corner.d);
    corner.b.x = corner.a.x;
    corner.b.y = corner.a.y;
    corner.c.x = corner.d.x;
    corner.c.y = corner.d.y;
    wide[0] = 64;
    wide[1] = 64;
    wide[2] = seen.from[2];
    project(wide, &half[0]);
    wide[2] = seen.to[2];
    project(wide, &half[1]);
    if (corner.d.y - corner.a.y == 0 && corner.d.x - corner.a.x == 0) {
        across[0] = 0;
        up[0] = half[0].x / 2;
        across[1] = 0;
        up[1] = half[1].x / 2;
    } else {
        angle = arctangent(corner.d.y - corner.a.y, corner.d.x - corner.a.x);
        across[0] = fixed_mul(half[0].x / 2, SINES[angle & 4095]);
        up[0] = fixed_mul(half[0].x / 2, COSINES[angle & 4095]);
        across[1] = fixed_mul(half[1].x / 2, SINES[angle & 4095]);
        up[1] = fixed_mul(half[1].x / 2, COSINES[angle & 4095]);
    }
    corner.a.x += across[0] - up[0];
    corner.a.y += -up[0] - across[0];
    corner.b.x += -across[0] - up[0];
    corner.b.y += up[0] - across[0];
    corner.c.x += -across[1] + up[1];
    corner.c.y += up[1] + across[1];
    corner.d.x += across[1] + up[1];
    corner.d.y += -up[1] + across[1];
    draw_clear_surface(&corner, seen.to[2], look);
}

#include "beam.inc"
