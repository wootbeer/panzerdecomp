/* What every program with a dragon has behind the shots: a line that sweeps over the picture, and what goes up where a shot hits
   water or sand (SPLASH, SPLASH_B: its pictures, how many, how they are drawn and with which colours). */
#include "task.h"
#define TASK \
    TaskRoutine routine; \
    Task *next; \
    void *memory; \
    char is_over, step, unknown_0e[2]; \
    Task *parent;
typedef struct { signed char time, unknown_01[7]; } Moment;
typedef struct {
    signed char state, unknown_01, count, left, now, unknown_05;
    unsigned short mode, colour;        /* 06 */
    short unknown_0a;
    Moment *moments;                    /* 0C */
    long unknown_10;
} Moving;
typedef struct {
    TASK
    long at[3];                         /* 14 */
    char unknown_20[44];
    Moving moving;                      /* 4C */
} Puff;
typedef struct {                        /* a line that sweeps over the picture */
    TASK
    short unknown_14, now;
    long *from;                         /* 18 */
    long at[3];                         /* 1C */
} Sweep;
typedef struct { short x, y; } Pixel;
typedef long Matrix[12];
extern Matrix *top_matrix;
extern Moment splash_pictures[], splash_b_pictures[];
Task *add_task(void *parent, void *routine);
void transform_0601F2BC(long *v, long *to, Matrix *m);
int see_point(long *at, short *to);
void draw_line(Pixel *ends, int how, unsigned short colour);
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *at);
int next_picture(Moving *m);
void draw_moving_nearer(Moving *m, long depth);
void step_sweep(Sweep *t);

void add_sweep(Task *t, long *from)
{
    Sweep *s = (Sweep *)add_task(t, step_sweep);

    s->from = from;
}

void step_sweep(Sweep *t)
{
    Pixel seen;
    struct { Pixel a, b; } l;

    if (t->parent->routine == 0) {
        t->routine = 0;
        return;
    }
    transform_0601F2BC(t->from, t->at, top_matrix);
    switch (t->step) {
    case 0:
        t->step++;
    case 1:
        if (see_point(t->at, &seen.x)) {
            l.a.x = (seen.x + 176) * t->now / 16 - 176;
            l.a.y = 112;
            l.b.x = l.a.x;
            l.b.y = -112;
            draw_line(&l.a, 0, 0xa11f);
        }
        if (++t->now >= 16) t->step++;
        break;
    case 2:
        t->routine = 0;
        break;
    case 3:
        break;
    }
}

#define START_(m, what) START(m, what)      /* what: several things in one name */
#define START(m, list, n, m_, c) { \
    (m)->moments = list; \
    (m)->count = n; \
    (m)->left = (list)->time; \
    (m)->now = 0; \
    (m)->mode = m_; \
    (m)->colour = c; \
    (m)->unknown_01 = 0; }

void step_splash(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;

    switch (t->step) {
    case 0:
        START_(m, SPLASH)
        t->step++;
    case 1:
        push_matrix();
        translate_top(at);
        draw_moving_nearer(m, 0);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}

void step_splash_b(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;

    switch (t->step) {
    case 0:
        START_(m, SPLASH_B)
        t->step++;
    case 1:
        push_matrix();
        translate_top(at);
        draw_moving_nearer(m, 0);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}
