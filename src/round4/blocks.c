/* 0609F760: the way through this episode is a row of blocks: whether something is still inside, and a picture of them */
#include "collide.h"
#include "task.h"
typedef struct { short x, y; } Pixel;
typedef long Matrix[12];
typedef struct { Vector from, to; } Block;
extern Block ram_060B2D5C[];
extern int ram_0607CFAC;                /* the block the dragon is in */
typedef struct { int a[3], b[3]; } Edge;
extern Edge ram_060B2C14[12];            /* the edges of a block: which of the two corners for x, y, z */
extern short ram_060B2D34[12];
extern char ram_060B2D4C[];
extern Matrix *top_matrix;
extern int text_x, text_y;
void transform_0601F2BC(long *v, long *to, Matrix *m);
int clip_06026BBC(Vector *from, Vector *to);
int project(long *v, Pixel *to);
void draw_line(Pixel *ends, int how, unsigned short colour);
void print_060274F4(char *form, ...);

/* 1: it is outside of this block, the one before and the one after; it's put back to the edge */
int touch_0609F760(long *at)
{
    Vector back[3];
    int n = ram_0607CFAC;
    int i, k, out;

    if (n >= 30) return 0;
    for (i = 0; i < 3; i++) {
        Block *b = &ram_060B2D5C[n + i - 1];
        long *to = back[(char)i];

        to[0] = at[0];
        to[1] = at[1];
        to[2] = at[2];
        out = 0;
        for (k = 2; k >= 0; k--) {
            if (at[k] < b->from[k]) {
                to[k] = b->from[k];
                out = 1;
            } else if (at[k] > b->to[k]) {
                to[k] = b->to[k];
                out = 1;
            }
        }
        if (!out) return 0;
    }
    at[0] = back[1][0];
    at[1] = back[1][1];
    at[2] = back[1][2];
    return 1;
}

void show_0609F874(Task *t)
{
    Vector corner[2];
    Line line;
    Vector seen[2], clipped[2];
    Pixel ends[2];
    int n;
    Block *b;
    int i;

    if (t->step == 0) {
        n = ram_0607CFAC = 1;
        t->step++;
    } else n = ram_0607CFAC;
    if (n >= 30) return;
    b = &ram_060B2D5C[n];
    for (i = 0; i < 12; i++) {
        Edge *e = &ram_060B2C14[i];
        corner[0][0] = b->from[0];
        corner[0][1] = b->from[1];
        corner[0][2] = b->from[2];
        corner[0][3] = b->to[0];
        corner[0][4] = b->to[1];
        corner[0][5] = b->to[2];
        line.at[0] = corner[(char)e->a[0]][0];
        line.at[1] = corner[(char)e->a[1]][1];
        line.at[2] = corner[(char)e->a[2]][2];
        line.step[0] = corner[(char)e->b[0]][0];
        line.step[1] = corner[(char)e->b[1]][1];
        line.step[2] = corner[(char)e->b[2]][2];
        transform_0601F2BC(line.at, seen[0], top_matrix);
        transform_0601F2BC(line.step, seen[1], top_matrix);
        if (clip_06026BBC(seen, clipped)) {
            project(clipped[0], &ends[0]);
            project(clipped[1], &ends[1]);
            draw_line(ends, 0, ram_060B2D34[i]);
        }
    }
    text_x = 2;
    text_y = 8;
    print_060274F4(ram_060B2D4C, ram_0607CFAC);
}
