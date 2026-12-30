/* 0600FB40: the dragon's matrix; how far it may go from the way; its wings */
#include "task.h"

typedef struct {
    char unknown_00[32];
    long left, right, bottom, top;      /* 20 */
} Way;

typedef struct {
    char unknown_00[24];
    Way *way;                           /* 18 */
    short how;                          /* 1C */
    short unknown_1e[7];
    long x, y;                          /* 2C */
    char unknown_34[20];
    long at[3];                         /* 48 */
    char unknown_54[0xec];
    char unknown_140[6];
    short step, unknown_148, now;       /* 146 */
    long shift[3];                      /* 14C */
    long moved[3];                      /* 158 */
    short turn_x, turn_y, turn_z;       /* 164 */
    short whole_turn[3];                /* 16A: all of it together */
} Flier;

typedef struct {
    short unknown_00[3];
    short step, unknown_08, now;        /* 06 */
    char unknown_0c[24];
    long what[3];                       /* 24 */
} Wings;

typedef struct { short how, unknown_02[21]; long at[3]; } Limited;
extern long ram_0607FBC0[];
extern short ram_0603F7E0, ram_0603F7E2;
void copy_matrix(long *from, long *to);
void translate(long *v, long *m);
void rotate_x(short a, long *m);
void rotate_y(short a, long *m);
void rotate_z(short a, long *m);
void translate_x(long x, long *m);
void translate_y(long y, long *m);
void translate_z(long z, long *m);
void find_turn(short *to, long *m);
void ram_0600FBC2(char *to, short *moves, short now, void *t);
void ram_0600FE3C(char *to, short *moves, short now, void *t);

#define AT_LEAST(p, v) { long *x = p; long a = *x; if (a > (limit = v)) *x = a; else *x = limit; }
#define AT_MOST(p, v) { long *x = p; long a = *x; if (a < (limit = v)) *x = a; else *x = limit; }

/* where the dragon is drawn, and how it's turned */
void place_flier(Flier *t)
{
    long m[12];

    copy_matrix(ram_0607FBC0, m);
    translate(t->at, m);
    rotate_y(t->turn_y, m);
    rotate_x(t->turn_x, m);
    rotate_z(t->turn_z, m);
    translate_x(t->shift[0], m);
    translate_y(t->shift[1], m);
    translate_z(t->shift[2], m);
    { long *p = m; t->moved[0] = m[9]; t->moved[1] = p[10]; t->moved[2] = p[11]; }
    find_turn(t->whole_turn, m);
}

/* not further than the edges of the way */
void stay_on_way(Flier *t)
{
    Limited *d = (Limited *)&t->how;
    volatile long limit;

    switch (d->how) {
    case 12:
        break;
    default:
        AT_LEAST(&d->at[0], t->way->left)
        AT_MOST(&d->at[1], t->way->right)
        AT_MOST(&d->at[0], t->way->bottom)
        AT_LEAST(&d->at[1], t->way->top)
        break;
    case 10:
        break;
    }
}

void move_wings(char *t)
{
    char *d = t + 28;
    Wings *w = (Wings *)(t + 320);

    switch (w->step) {
    case 0:
        ram_0600FBC2(d + 32, &ram_0603F7E0, w->now, t);
        if (++w->now >= ram_0603F7E2) {
            w->now = 0;
            w->step++;
        }
        break;
    case 1:
        ram_0600FE3C(d + 32, &ram_0603F7E0, w->now, t);
        if (++w->now >= ram_0603F7E0) w->now--;
        break;
    }
    {
        long *volatile what = w->what;
    }
}
