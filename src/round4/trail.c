/* 06097588: the line of fire behind the boss's shot: seven pieces between the last eight places */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "jointed.h"
typedef struct { Vector from, to; } Ends;
typedef struct { short x, y; } Pixel;
typedef struct { Pixel a, b, c, d; } Corners;
typedef struct { long sine[1024], cosine[4096]; } SineTable;
#define SINES ((SineTable *)0x200000)->sine
#define COSINES ((SineTable *)0x200000)->cosine
#define XY(corner) ((short *)corner)            /* x and y of each corner, in turn */
extern unsigned short ram_060B28B6[7][2];        /* colours, for two pictures in turn */
void transform_0601F2BC(long *v, long *to, Matrix *m);
int clip_06026BBC(Ends *from, Ends *to);
int project(long *v, Pixel *to);
short arctangent(long y, long x);
void draw_surface(Corners *p, long depth, short colour);

void draw_06097588(Jointed *t)
{
    int i;
    Ends line;
    Ends seen;
    long wide[3];
    long corner[4];
    short half[2][2];
    short across[2], up[2];
    short angle;

    for (i = 7; i > 0; i--) {
        Matrix *m = top_matrix;

        transform_0601F2BC(t->places[0], line.from, m);
        transform_0601F2BC(t->places[i], line.to, m);
        if (i == 1) {
            add_to_layer(t->bodies[16], line.from);
            HARMS(t->bodies[16], 3, 20, (long *)0)
            t->bodies[16]->is_hit = 0;
            t->bodies[16]->tests = 1;
            set_line(t->bodies[16], line.from, line.to);
        }
        if (!clip_06026BBC(&line, &seen)) continue;
        project(seen.from, (Pixel *)corner);
        project(seen.to, (Pixel *)&corner[3]);
        XY(corner)[2] = XY(corner)[0];
        XY(corner)[3] = XY(corner)[1];
        XY(corner)[4] = XY(corner)[6];
        XY(corner)[5] = XY(corner)[7];
        wide[0] = 25;
        wide[1] = 25;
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
        draw_surface((Corners *)corner, seen.to[2], ram_060B28B6[i - 1][t->unknown_72]);
    }
    if (++t->unknown_72 >= 2) t->unknown_72 = 0;
    for (i = 6; i > 0; i--) {
        t->places[i + 1][0] = t->places[i][0];
        t->places[i + 1][1] = t->places[i][1];
        t->places[i + 1][2] = t->places[i][2];
    }
}
