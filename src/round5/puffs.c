/* 06092C7A: puffs that are drawn nearer than they are, and rings where the way is broken */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "drawing.h"
typedef struct { TASK Task *parent; Moving moving; long unknown_28[3], at[3]; } Along;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[8]; Moving moving; } Puff;
int draw_moving_at(Moving *m, long *at);
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[8]; Moving moving; long unknown_60[4], far; } Near;
typedef struct { long at[3]; short angle, more; } Hole;
typedef struct {
    TASK
    Task *parent;
    Hole *hole;                         /* 14 */
    long at[3], unknown_24[11];         /* 18 */
    short count, left;                  /* 50 */
} Rings;
typedef struct {
    TASK
    Task *parent;
    long at[3], speed[3], unknown_2c[8];
    short angle, now;                           /* 4C */
    short picture, colour_left, colour, unknown_56, left;
} OneRing;
typedef struct { short x, y, width, height; unsigned short picture; } Shape;
typedef struct { short x, y; } Pixel;
extern long ram_060B6404[80], ram_060B6544[80], ram_060B6684[80];   /* how it goes, in each picture */
extern Shape ram_060B686C[8];
extern unsigned short ram_060B68BC[5];
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
int is_box_seen(long *p, long *size, short *to);
extern Moment ram_060B61BC[], ram_060B63E4[];
typedef struct { long by[3]; } Spot;
extern char ram_060B680C[];             /* Spots: which way each goes */
#define SPOT(n) ((Spot *)(ram_060B680C + (char)((char)(n) * 12)))
void scale_06092E38(long *v, long size, long *to, long *less);
void step_06092FCE(OneRing *t);

void step_06092C7A(Near *t)
{
    Moving *m = &t->moving;
    Moment *p;
    long seen[3], to[3], at[3], less;

    switch (t->step) {
    case 0:
        p = ram_060B61BC;
        START_MOVING(m, 16, 136, 0xf0b8)
        t->step++;
        break;
    case 1:
        break;
    }
    t->at[0] += t->speed[0];
    t->at[1] += t->speed[1];
    t->at[2] += t->speed[2];
    push_matrix();
    translate_top(t->at);
    {
        Matrix *m = top_matrix;

        seen[0] = (*m)[9];
        seen[1] = (*m)[10];
        seen[2] = (*m)[11];
    }
    scale_06092E38(seen, t->far, to, &less);
    transform_0601F224(to, at, ram_0607FCE0);
    pop_matrix();
    push_matrix();
    translate_top(at);
    draw_moving_nearer(m, less);
    pop_matrix();
    if (next_picture(m) & 1) t->routine = 0;
}

void step_06092D78(Along *t)
{
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060B63E4;
        START_MOVING(m, 4, 136, 0xf130)
        t->step++;
    case 1:
        {
            long at[3];

            at[0] = t->at[0];
            at[1] = t->at[1];
            at[2] = t->at[2] - 768;
            draw_moving_at(m, at);
        }
        if (next_picture(m) & 1) t->routine = 0;
    }
}

/* the same place in the picture, but nearer; and by how much */
void scale_06092E38(long *v, long size, long *to, long *less)
{
    long n;

    start_fixed_div(v[2] << 8, size);
    n = v[0] << 8;
    to[2] = end_div() >> 8;
    start_fixed_div(n, size);
    n = v[1] << 8;
    to[0] = end_div() >> 8;
    start_fixed_div(n, size);
    *less = v[2] - to[2];
    to[1] = end_div() >> 8;
}

void step_06092EDE(Rings *t)
{
    long *at = t->at;
    Hole *h = t->hole;
    OneRing *p;

    if (t->parent->routine == 0) {
        t->routine = 0;
        return;
    }
    switch (t->step) {
    case 0:
        at[0] = h->at[0];
        at[1] = h->at[1];
        at[2] = h->at[2];
        t->count = 0;
        t->left = 0;
        t->step++;
    case 1:
        if (--t->left <= 0) {
            p = (OneRing *)add_task(t, step_06092FCE);
            p->at[0] = at[0];
            p->at[1] = at[1];
            p->at[2] = at[2];
            p->speed[0] = SPOT(t->count)->by[0];
            p->speed[1] = SPOT(t->count)->by[1];
            p->speed[2] = SPOT(t->count)->by[2];
            p->angle = h->angle;
            t->left = 8;
            if (++t->count >= 8) t->count = 0;
            break;
        }
    }
}

/* goes its way in forty pictures, and fades in the second half */
void step_06092FCE(OneRing *t)
{
    switch (t->step) {
    case 0:
        t->picture = 0;
        t->now = 0;
        t->colour = 0;
        t->colour_left = 8;
        t->unknown_56 = 0;
        t->left = 8;
        t->step++;
    case 1:
        t->at[0] += t->speed[0];
        t->at[1] += t->speed[1];
        t->at[2] += t->speed[2];
        push_matrix();
        translate_top(t->at);
        rotate_top_y(t->angle);
        translate_top_x(ram_060B6404[t->now]);
        translate_top_y(ram_060B6544[t->now]);
        translate_top_z(ram_060B6684[t->now]);
        {
            long seen[3], at[3], size[3];
            short to[4];

            {
                Matrix *m = top_matrix;

                seen[0] = (*m)[9];
                seen[1] = (*m)[10];
                seen[2] = (*m)[11];
            }
            at[0] = seen[0];
            at[1] = seen[1];
            at[2] = seen[2];
            size[0] = ram_060B686C[t->picture].width;
            size[1] = ram_060B686C[t->picture].height;
            if (is_box_seen(at, size, to)) {
                Drawn *d = &drawn;
                Command *c = d->command++;

                c->control = 0x88;
                c->mode = 0;
                c->colour = ram_060B68BC[t->colour];
                {
                    Picture *p = &pictures[ram_060B686C[t->picture].picture];

                    c->address = p->address;
                    c->size = p->size;
                }
                {
                    short *q = to;

                    c->xa = q[0];
                    c->ya = -q[1];
                    c->xb = q[2];
                    c->yb = q[3];
                }
                d->last = ((long)c - COMMANDS) >> 3;
                d->commands++;
                {
                    Drawn *e = d;
                    Entry *n = e->next;

                    n->depth = seen[2] >> 4;
                    n->first = e->last;
                    n->last = e->last;
                    e->next++;
                    e->count++;
                }
            }
        }
        pop_matrix();
        if (++t->now >= 80) t->routine = 0;
        if (++t->picture >= 8) t->picture = 0;
        if (--t->left <= 0) {
            t->unknown_56++;
            t->left = 8;
        }
        if (t->now >= 40) {
            if (--t->colour_left <= 0) {
                t->colour++;
                t->colour_left = 8;
            }
        }
        break;
    }
}
