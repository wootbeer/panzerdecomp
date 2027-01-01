/* 0609C4A2: a shell that bursts into lines, and a line that flies at the dragon, slower and slower at first */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { short xa, ya, width, height; unsigned short picture; } Shape;
typedef struct { long at[3], speed[3], unknown_18[4], pull[3], unknown_34; } Flight;
typedef struct { TASK Task *parent; Flight flight; long then[3], by[3]; Body body; long left; } Dart;
extern long ram_0607FB84[];
extern Shape ram_060C1D94[2];
void draw_0601D938(long *from, long *to, Shape *s, unsigned short control, unsigned short mode, unsigned short colour, void *shades);
void set_line(Body *b, long *from, long *to);

typedef struct { TASK Task *parent; long shape, unknown_18, at[3], speed[3]; } Left;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[8]; short now, unknown_4e; long left; Body body; } Burster;
typedef struct { short corner[4]; } Shades;
typedef struct { long unknown_00[4]; Shades *shades; } Drawn;
typedef struct { long by[3]; } Spray;
extern Drawn drawn;
#pragma inline(new_shades)
static Shades *new_shades(void)
{
    Drawn *d = &drawn;

    return --d->shades;
}

extern short ram_060C1D74[];
extern Spray ram_060C1D14[8];
extern Shape ram_060C1CC2[8];
void step_0601BCC8(Task *t);
void step_0609C738(Dart *t);
void draw_0601D788(Shape *s, unsigned short control, unsigned short mode, unsigned short colour, Shades *shades);

/* flies for a second, brighter and brighter, then bursts into eight lines */
void step_0609C4A2(Burster *t)
{
    Flight *f = (Flight *)t->at;
    long seen[3];

    switch (t->step) {
    case 0:
        t->left = 60;
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->step++;
    case 1:
        if (t->body.is_hit != 0) {
            Left *p = (Left *)add_task(t, step_0601BCC8);

            p->shape = 0x233ff8;
            p->at[0] = f->at[0];
            p->at[1] = f->at[1];
            p->at[2] = f->at[2];
            p->speed[0] = 0;
            p->speed[1] = 0;
            p->speed[2] = ram_0607FB84[0];
            t->routine = 0;
        }
        if (t->left-- > 0) {
            Shades *s;
            long *m;

            f->at[0] += f->speed[0];
            f->at[1] += f->speed[1];
            f->at[2] += f->speed[2];
            s = new_shades();
            if (t->left < 15) {
                s->corner[0] = ram_060C1D74[15 - t->left];
                s->corner[1] = ram_060C1D74[15 - t->left];
                s->corner[2] = ram_060C1D74[15 - t->left];
                s->corner[3] = ram_060C1D74[15 - t->left];
            } else {
                short *v = ram_060C1D74;

                s->corner[0] = *v;
                s->corner[1] = *v;
                s->corner[2] = *v;
                s->corner[3] = *v;
            }
            push_matrix();
            translate_top(f->at);
            m = *top_matrix;
            seen[0] = m[9];
            seen[1] = m[10];
            seen[2] = m[11];
            if (t->routine) {
                add_to_layer(&t->body, seen);
                HARMS(&t->body, 4, 1, f->speed)
                t->body.is_hit = 0;
                t->body.tests = 1;
                set_sphere(&t->body, seen, 0x1e00);
            }
            draw_0601D788(&ram_060C1CC2[t->now], 0x1000, 0x8c, 0xf2a0, s);
            pop_matrix();
        } else t->step++;
        if ((unsigned)(t->now += 1) >= 8) t->now = 0;
        break;
    case 2: {
        Spray *by;
        
        for (by = ram_060C1D14; by < ram_060C1D14 + 8; by++) {
            Dart *p = (Dart *)add_task(t, step_0609C738);
            Spray *v;

            p->flight.at[0] = f->at[0];
            p->flight.at[1] = f->at[1];
            p->flight.at[2] = f->at[2];
            v = by;
            p->flight.speed[0] = v->by[0];
            p->flight.speed[1] = v->by[1];
            p->flight.speed[2] = v->by[2];
            p->flight.pull[0] = 0;
            p->flight.pull[1] = 0;
            p->flight.pull[2] = 0;
        }
        t->routine = 0;
    }
    }
}

void step_0609C738(Dart *t)
{
    Flight *f = &t->flight;
    long seen[10];
    long *m;

    switch (t->step) {
    case 0:
        t->left = 80;
        f->pull[0] = -f->speed[0] / t->left;
        f->pull[1] = -f->speed[1] / t->left;
        f->pull[2] = -f->speed[2] / t->left;
        t->body.place.group = 4;
        add_child(0, &t->body);
        t->step++;
    case 1:
        if (t->left < -100) {
            t->routine = 0;
            break;
        }
        if (t->body.is_hit != 0) {
            t->routine = 0;
            break;
        }
        if (t->left > 12) {
            t->by[0] = (ram_0607FB70[0] - f->at[0]) / t->left;
            t->by[1] = (ram_0607FB70[1] - f->at[1]) / t->left;
            t->by[2] = (ram_0607FB70[2] - f->at[2]) / t->left + ram_0607FB84[0];
        }
        f->speed[0] += f->pull[0];
        f->speed[1] += f->pull[1];
        f->speed[2] += f->pull[2];
        t->then[0] = f->at[0] + f->speed[0] + t->by[0];
        t->then[1] = f->at[1] + f->speed[1] + t->by[1];
        t->then[2] = f->at[2] + f->speed[2] + t->by[2];
        m = top_matrix;
        transform_0601F2BC(f->at, seen, m);
        transform_0601F2BC(t->then, seen + 3, m);
        add_to_layer(&t->body, seen);
        HARMS(&t->body, 1, 7, f->speed)
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_line(&t->body, seen, seen + 3);
        draw_0601D938(seen, seen + 3, &ram_060C1D94[t->left & 1], 0x1000, 0x80, 0x640, 0);
        f->at[0] = t->then[0];
        f->at[1] = t->then[1];
        f->at[2] = t->then[2];
        t->left--;
        break;
    }
}
