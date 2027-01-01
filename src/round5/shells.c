/* 060A149C: three ways a thing flies at the dragon, and the picture that goes round on it */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "drawn.h"
typedef struct { long at[3], speed[3]; } Flight;
typedef struct { TASK Task *parent; long shape, unknown_18, at[3], speed[3]; } Left;
typedef struct {
    TASK
    Task *parent;
    Flight flight;                      /* 14 */
    long unknown_2c[8];
    Body body;                          /* 4C */
    long place[3], unknown_d8[2];       /* CC */
    long turn;                          /* E0 */
    long wide;                          /* E4 */
    short angle, by, left, n;           /* E8 */
} Shell;
#define SINES ((struct { long sine[1024], cosine[4096]; } *)0x200000)
void step_0601BCC8(Task *t);
void mark_060A1A98(Shell *t, long *at);
extern long ram_060C214C[], ram_0607FB84[];

typedef struct { TASK Task *parent; long unknown_14, at[3]; char unknown_24[86]; short turns[2], unknown_7e[28], left_b6, left_b8, left_ba; } Gunner;
typedef struct { long a[3], b[3]; } Guns;
extern Guns ram_060C1FC8[11];
long *set_matrix(const long *m);

typedef struct { TASK Task *parent; long unknown_14[2], at[3], speed[3]; } Shot;
typedef struct { short unknown_00, a, unknown_04, b; } Turned;
extern long ram_06046154[];
extern Turned ram_060C20D0[11];          /* the angles of a gun's two shots */
extern void *ram_060C2128;
#define SHOOT(from, angle) { \
    Shot *p; \
    short to; \
 \
    transform_0601F224(from, at, m); \
    p = (Shot *)add_task(t, ram_060C2128); \
    p->at[0] = at[0]; \
    p->at[1] = at[1]; \
    p->at[2] = at[2]; \
    to = t->turns[0] + angle + side; \
    p->speed[0] = -(SINES->sine[to & 0xfff] * 0x380) >> 16; \
    p->speed[1] = -(SINES->sine[up & 0xfff] * 0x380) >> 16; \
    p->speed[2] = (-(SINES->cosine[to & 0xfff] * 0x380) >> 16) + ram_0607FB84[0]; \
}

/* gun n lets two shots go, if the half that it's on is still there */
void shoot_060A10B8(Gunner *t, int n, short up, short side)
{
    long at[3];
    long *m;

    if (t->left_b6 <= 0) return;
    if (t->left_b8 <= 0 && n >= 7) return;
    if (t->left_ba <= 0 && n >= 3 && n <= 6) return;
    push_matrix();
    m = set_matrix(ram_06046154);
    {
        long *from = t->at;

        translate_top_by(from[0], from[1], from[2]);
    }
    rotate_top_y(t->turns[0]);
    rotate_top_z(t->turns[1]);
    SHOOT(ram_060C1FC8[(short)n].a, ram_060C20D0[n].a)
    SHOOT(ram_060C1FC8[(short)n].b, ram_060C20D0[n].b)
    pop_matrix();
    PLAY(17, 127)
}

/* gun n shoots, if the half that it's on is still there */
void shoot_060A1324(Gunner *t, int n, void (*what)(Task *))
{
    long at[3];
    long *m;
    Shell *p;

    if (t->left_b6 <= 0) return;
    if (t->left_b8 <= 0 && n >= 7) return;
    if (t->left_ba <= 0 && n >= 3 && n <= 6) return;
    push_matrix();
    m = set_matrix((long *)0x6046154);
    translate_top_by(t->at[0], t->at[1], t->at[2]);
    rotate_top_y(t->turns[0]);
    rotate_top_z(t->turns[1]);
    transform_0601F224(ram_060C1FC8[(short)n].a, at, m);
    p = (Shell *)add_task(t, what);
    p->flight.at[0] = at[0];
    p->flight.at[1] = at[1];
    p->flight.at[2] = at[2];
    p->n = 14;
    transform_0601F224(ram_060C1FC8[(short)n].b, at, m);
    p = (Shell *)add_task(t, what);
    p->flight.at[0] = at[0];
    p->flight.at[1] = at[1];
    p->flight.at[2] = at[2];
    p->n = 14;
    pop_matrix();
    PLAY(17, 127)
}

void step_060A149C(Shell *t)
{
    Flight *f = &t->flight;
    long seen[3];

    switch (t->step) {
    case 0:
        t->n += 6;
        t->left = t->n * 2;
        f->speed[0] = (ram_0607FB70[0] - f->at[0]) / t->n;
        f->speed[1] = (ram_0607FB70[1] - f->at[1]) / t->n;
        f->speed[2] = (ram_0607FB70[2] - f->at[2]) / t->n + ram_0607FB84[0];
        t->by = 0x871 / (t->n - 1);
        t->angle = 0;
        t->wide = 0xa00;
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->step++;
    case 1:
        if (--t->left == 0) {
            t->routine = 0;
            break;
        }
    }
    if (t->body.is_hit) {
        if (t->body.hit.group == 1) {
            Left *p = (Left *)add_task(t, step_0601BCC8);

            p->shape = 0x233ff8;
            p->at[0] = f->at[0];
            p->at[1] = f->at[1];
            p->at[2] = f->at[2];
            p->speed[0] = f->speed[0];
            p->speed[1] = f->speed[1];
            p->speed[2] = f->speed[2];
        }
        t->routine = 0;
    }
    if (f->at[1] < 0) t->routine = 0;
    t->angle += t->by;
    f->at[0] += f->speed[0];
    f->at[1] += f->speed[1];
    f->at[2] += f->speed[2];
    t->place[0] = f->at[0] - (t->wide * SINES->sine[t->angle & 0xfff] >> 16);
    t->place[1] = f->at[1] + ((t->wide - 0x500) * SINES->sine[t->angle & 0xfff] >> 16);
    t->place[2] = f->at[2];
    transform_0601F2BC(t->place, seen, top_matrix);
    if (t->routine) {
        add_to_layer(&t->body, seen);
        HARMS(&t->body, 0, 17, f->speed)
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_sphere(&t->body, seen, 0x200);
    }
    mark_060A1A98(t, seen);
}

void step_060A16C6(Shell *t)
{
    Flight *f = &t->flight;
    long seen[3];

    switch (t->step) {
    case 0:
        t->left = t->n * 2;
        f->speed[0] = (ram_0607FB70[0] - f->at[0]) / t->n;
        f->speed[1] = (ram_0607FB70[1] - f->at[1]) / t->n;
        f->speed[2] = (ram_0607FB70[2] - f->at[2]) / t->n + ram_0607FB84[0];
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->step++;
    case 1:
        if (--t->left == 0) {
            t->routine = 0;
            break;
        }
    }
    if (t->body.is_hit) {
        if (t->body.hit.group == 1) {
            Left *p = (Left *)add_task(t, step_0601BCC8);

            p->shape = 0x233ff8;
            p->at[0] = f->at[0];
            p->at[1] = f->at[1];
            p->at[2] = f->at[2];
            p->speed[0] = f->speed[0];
            p->speed[1] = f->speed[1];
            p->speed[2] = f->speed[2];
        }
        t->routine = 0;
    }
    if (f->at[1] < 0) t->routine = 0;
    f->at[0] += f->speed[0];
    f->at[1] += f->speed[1];
    f->at[2] += f->speed[2];
    transform_0601F2BC(f->at, seen, top_matrix);
    if (t->routine) {
        add_to_layer(&t->body, seen);
        HARMS(&t->body, 0, 17, f->speed)
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_sphere(&t->body, seen, 0x200);
    }
    mark_060A1A98(t, seen);
}

void step_060A1864(Shell *t)
{
    Flight *f = &t->flight;
    long seen[3];

    switch (t->step) {
    case 0:
        t->n += 12;
        t->left = t->n * 2;
        f->speed[0] = (ram_0607FB70[0] - f->at[0]) / t->n;
        f->speed[1] = (ram_0607FB70[1] - f->at[1]) / t->n;
        f->speed[2] = (ram_0607FB70[2] - f->at[2]) / t->n + ram_0607FB84[0];
        t->by = 0x871 / (t->n - 1);
        t->angle = 0;
        t->wide = 0xa00;
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->step++;
    case 1:
        if (--t->left == 0) {
            t->routine = 0;
            break;
        }
    }
    if (t->body.is_hit) {
        if (t->body.hit.group == 1) {
            Left *p = (Left *)add_task(t, step_0601BCC8);

            p->shape = 0x233ff8;
            p->at[0] = f->at[0];
            p->at[1] = f->at[1];
            p->at[2] = f->at[2];
            p->speed[0] = f->speed[0];
            p->speed[1] = f->speed[1];
            p->speed[2] = f->speed[2];
        }
        t->routine = 0;
    }
    if (f->at[1] < 0) t->routine = 0;
    t->angle += t->by;
    f->at[0] += f->speed[0];
    f->at[1] += f->speed[1];
    f->at[2] += f->speed[2];
    t->place[0] = f->at[0] + (t->wide * SINES->sine[t->angle & 0xfff] >> 16);
    t->place[1] = f->at[1] - ((t->wide - 0x500) * SINES->sine[t->angle & 0xfff] >> 16);
    t->place[2] = f->at[2];
    transform_0601F2BC(t->place, seen, top_matrix);
    if (t->routine) {
        add_to_layer(&t->body, seen);
        HARMS(&t->body, 0, 17, f->speed)
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_sphere(&t->body, seen, 0x200);
    }
    mark_060A1A98(t, seen);
}

void mark_060A1A98(Shell *t, long *at)
{
    Seen seen;

    if (see_point(at, &seen)) {
        DRAW_AT(at, seen, ram_060C214C[t->turn & 7], 0x670, 0x400)
    }
    t->turn++;
}
