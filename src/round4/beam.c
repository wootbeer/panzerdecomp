/* 060A295C: two ways to draw a beam from one place to another */
#include "drawing.h"
typedef struct { long from[3], to[3]; } Ends;
typedef struct { short x, y; } Pixel;
typedef struct { Pixel a, b, c, d; } Corners;
#define DRAW_BEAM draw_060A2B9C
#define BEAM_COLOUR 0xf23c
#define BEAM_PICTURE 612
void draw_clear_surface(Corners *p, long depth, short look);
typedef struct { long sine[1024], cosine[4096]; } SineTable;
#define SINES ((SineTable *)0x200000)->sine
#define COSINES ((SineTable *)0x200000)->cosine
#define XY(corner) ((short *)corner)            /* x and y of each corner, in turn */
int clip_06026BBC(Ends *from, Ends *to);
int project(long *v, Pixel *to);
short arctangent(long y, long x);
long fixed_mul(long a, long b);

/* clear, in a colour that changes */
void draw_060A295C(Ends *ends, short look)
{
    Ends seen;
    long wide[3];
    long corner[4];
    short half[2][2];
    short across[2], up[2];
    short angle;

    if (!clip_06026BBC(ends, &seen)) return;
    project(seen.from, (Pixel *)corner);
    project(seen.to, (Pixel *)&corner[3]);
    XY(corner)[2] = XY(corner)[0];
    XY(corner)[3] = XY(corner)[1];
    XY(corner)[4] = XY(corner)[6];
    XY(corner)[5] = XY(corner)[7];
    wide[0] = 64;
    wide[1] = 64;
    wide[2] = seen.from[2];
    project(wide, (Pixel *)half[0]);
    wide[2] = seen.to[2];
    project(wide, (Pixel *)half[1]);
    if (XY(corner)[7] - XY(corner)[1] == 0 && XY(corner)[6] - XY(corner)[0] == 0) {
        across[0] = 0;
        up[0] = half[0][0] / 2;
        across[1] = 0;
        up[1] = half[1][0] / 2;
    } else {
        angle = arctangent(XY(corner)[7] - XY(corner)[1], XY(corner)[6] - XY(corner)[0]);
        across[0] = fixed_mul(half[0][0] / 2, SINES[angle & 4095]);
        up[0] = fixed_mul(half[0][0] / 2, COSINES[angle & 4095]);
        across[1] = fixed_mul(half[1][0] / 2, SINES[angle & 4095]);
        up[1] = fixed_mul(half[1][0] / 2, COSINES[angle & 4095]);
    }
    XY(corner)[0] += across[0] - up[0];
    XY(corner)[1] += -up[0] - across[0];
    XY(corner)[2] += -across[0] - up[0];
    XY(corner)[3] += up[0] - across[0];
    XY(corner)[4] += -across[1] + up[1];
    XY(corner)[5] += up[1] + across[1];
    XY(corner)[6] += across[1] + up[1];
    XY(corner)[7] += -up[1] + across[1];
    draw_clear_surface((Corners *)corner, seen.to[2], look);
}

#include "beam.inc"
