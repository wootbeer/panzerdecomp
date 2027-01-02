/* 0609AE06: one that flies round the dragon and sends another; and where the small flyers go next, along with the dragon */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[14], from[3]; } Mover;
typedef struct { long at[1024]; } Table;
#define SINE(a) (*(long *)((char *)((Table *)0x200000)->at + (((a) & 0xfff) << 2)))
#define COSINE(a) (*(long *)((((a) & 0xfff) << 2) + 0x201000))
extern long ram_0607FB84[];
void step_0609BB64(Mover *t);

/* one that comes along with the dragon, goes round it, sends one and is gone */
typedef struct {
    TASK
    Task *parent;
    struct { long at[3], speed[3]; } flight;    /* 14 */
    long unknown_2c[8], *from;          /* 4C: where it starts, and where what it sends goes to */
    Body body;                          /* 50 */
    short turns[3], unknown_d6, turn_y, turn_z, time, flags;   /* D0 */
    long aimed_at;                      /* E0 */
} Circler;
typedef struct { TASK Task *parent; long at[3], speed[3]; } Smoke;
#define DEPTH (*(long *)((char *)top_matrix + 44))
#define WAITS if (--t->time == 0) t->step++;
void translate_top_by(long x, long y, long z);
void share_06023408(void *shape, long shade);
int is_in_view(long width, long depth);
long shade_0609C96A(long depth);
void step_0601B678(Smoke *t), step_0609BEC8(Smoke *t), break_0601B748(Smoke *t);
void send_0609BAD0(Mover *t, long *by);
typedef struct { long x, y, z; } Three;
typedef struct { Three at, speed; } Flight;
#define COPY3(to, v) { (to)[0] = (v).x; (to)[1] = (v).y; (to)[2] = (v).z; }
#pragma inline(translate_by)
static void translate_by(Three *v) { translate_top_by(v->x, v->y, v->z); }
#pragma inline(can_hit)
static void can_hit(Body *b, int kind, int power, long *from)
{
    switch (kind) {
    case 0:
        b->place.c = 0;
        break;
    }
    b->place.d = power;
    if (from) {
        b->place.at[0] = from[0];
        b->place.at[1] = from[1];
        b->place.at[2] = from[2];
    } else {
        b->place.at[0] = 0;
        b->place.at[1] = 0;
        b->place.at[2] = 0;
    }
}

void step_0609AE06(Circler *t)
{
    Flight *f = (Flight *)&t->flight;
    long seen[3];

    switch (t->step) {
    case 0:
        ram_06082940->shown++;
        f->at.x = t->from[0] + ram_0607FB70[0];
        f->at.y = t->from[1] + ram_0607FB70[1];
        f->at.z = t->from[2] + ram_0607FB70[2];
        t->turn_y = 0;
        t->turn_z = 0;
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->step++;
    case 1:
        t->time = 7;
        f->speed.x = -654;
        f->speed.z = ram_0607FB7C[2] - 1309;
        t->turns[1] = 0x955;
        t->turn_z = 11;
        t->step++;
    case 2:
        if (227 - t->turns[2] < t->turn_z) t->turns[2] = 227;
        else t->turns[2] += t->turn_z;
        WAITS
        break;
    case 3:
        t->time = 10;
        f->speed.x = 0;
        f->speed.z = ram_0607FB7C[2] - 1221;
        t->turn_y = 56;
        t->step++;
    case 4:
        if (t->turns[1] - 0x800 < t->turn_y) t->turns[1] = 0x800;
        else t->turns[1] -= t->turn_y;
        if (t->turns[2] < t->turn_z) t->turns[2] = 0;
        else t->turns[2] -= t->turn_z;
        WAITS
        break;
    case 5:
        t->time = 27;
        f->speed.x = 368;
        f->speed.y = 0;
        f->speed.z = ram_0607FB7C[2] - 368;
        t->turn_y = 0x400 / (t->time - 4);
        t->turn_z = 0x200 / (t->time - 1);
        t->step++;
    case 6:
        if (t->turns[1] - 0x400 < t->turn_y) t->turns[1] = 0x400;
        else t->turns[1] -= t->turn_y;
        if (-t->turns[2] + 0x200 < t->turn_z) t->turns[2] = 0x200;
        else t->turns[2] += t->turn_z;
        WAITS
        break;
    case 7:
        t->time = 8;
        f->speed.x = 566;
        f->speed.z = ram_0607FB7C[2];
        t->turn_z = 0x200 / (t->time - 1);
        t->step++;
    case 8:
        if (t->turns[2] < t->turn_z) t->turns[2] = 0;
        else t->turns[2] -= t->turn_z;
        WAITS
        break;
    case 9:
        PLAY(13, 127)
        t->time = 8;
        f->speed.x = 399;
        f->speed.z = ram_0607FB7C[2];
        t->step++;
    case 10:
        WAITS
        break;
    case 11:
        t->time = 120;
        send_0609BAD0((Mover *)t, t->from + 3);
        PLAY(15, 127)
        t->step++;
    case 12:
        WAITS
        break;
    case 13:
        t->routine = 0;
        break;
    }
    f->at.x += f->speed.x; f->at.y += f->speed.y; f->at.z += f->speed.z;
    if (t->body.is_hit == 0) {
        push_matrix();
        translate_by(&f->at);
        rotate_top_y(t->turns[1]);
        rotate_top_z(t->turns[2]);
        {
            Matrix *m = top_matrix;

            seen[0] = (*m)[9];
            seen[1] = (*m)[10];
            seen[2] = (*m)[11];
        }
        add_to_layer(&t->body, seen);
        can_hit(&t->body, 0, 0, 0);
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_sphere(&t->body, seen, 0x780);
        if (t->flags & 4) {
            if (++t->aimed_at > 8) {
                t->flags &= ~4;
                t->aimed_at = 0;
            }
        }
        add_target(t, (long *)&f->at, &t->flags, 0, seen);
        if (is_in_view(*(long *)0x29a058, *(long *)0x29a054)) {
            if (seen[2] < 0x3200) share_06023408((void *)0x29a02c, shade_0609C96A(DEPTH));
            else {
                share_06023208((void *)0x29a200);
                share_06023408((void *)0x29a200, shade_0609C96A(DEPTH));
            }
        }
        pop_matrix();
        show_on_radar((long *)&f->at, 0x176);
    } else {
        Smoke *p = (Smoke *)add_task(t, step_0601B678);
        Smoke *q = (Smoke *)add_task(t, step_0609BEC8);

        COPY3(p->at, f->at)
        COPY3(p->speed, f->speed)
        COPY3(q->at, f->at)
        COPY3(q->speed, f->speed)
        PLAY(14, 127)
        q = (Smoke *)add_task(t, break_0601B748);
        COPY3(q->at, f->at)
        ram_06082940->gone++;
        t->routine = 0;
    }
}

/* the same from the other side */
void step_0609B410(Circler *t)
{
    Flight *f = (Flight *)&t->flight;
    long seen[3];

    switch (t->step) {
    case 0:
        ram_06082940->shown++;
        f->at.x = t->from[0] + ram_0607FB70[0];
        f->at.y = t->from[1] + ram_0607FB70[1];
        f->at.z = t->from[2] + ram_0607FB70[2];
        t->turn_y = 0;
        t->turn_z = 0;
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->step++;
    case 1:
        t->time = 7;
        f->speed.x = 654;
        f->speed.z = ram_0607FB7C[2] - 1309;
        t->turns[1] = 0x6aa;
        t->turn_z = 11;
        t->step++;
    case 2:
        if (t->turns[2] + 227 < t->turn_z) t->turns[2] = -227;
        else t->turns[2] -= t->turn_z;
        WAITS
        break;
    case 3:
        t->time = 10;
        f->speed.x = 0;
        f->speed.z = ram_0607FB7C[2] - 1221;
        t->turn_y = 56;
        t->step++;
    case 4:
        if (0x800 - t->turns[1] < t->turn_y) t->turns[1] = 0x800;
        else t->turns[1] += t->turn_y;
        if (-t->turns[2] < t->turn_z) t->turns[2] = 0;
        else t->turns[2] += t->turn_z;
        WAITS
        break;
    case 5:
        t->time = 27;
        f->speed.x = -368;
        f->speed.y = 0;
        f->speed.z = ram_0607FB7C[2] - 368;
        t->turn_y = 0x400 / (t->time - 4);
        t->turn_z = 0x200 / (t->time - 1);
        t->step++;
    case 6:
        if (0xc00 - t->turns[1] < t->turn_y) t->turns[1] = 0xc00;
        else t->turns[1] += t->turn_y;
        if (t->turns[2] + 0x200 < t->turn_z) t->turns[2] = -0x200;
        else t->turns[2] -= t->turn_z;
        WAITS
        break;
    case 7:
        t->time = 8;
        f->speed.x = -566;
        f->speed.z = ram_0607FB7C[2];
        t->turn_z = 0x200 / (t->time - 1);
        t->step++;
    case 8:
        if (-t->turns[2] < t->turn_z) t->turns[2] = 0;
        else t->turns[2] += t->turn_z;
        WAITS
        break;
    case 9:
        PLAY(13, 127)
        t->time = 10;
        f->speed.x = -399;
        f->speed.z = ram_0607FB7C[2];
        t->step++;
    case 10:
        WAITS
        break;
    case 11:
        t->time = 117;
        send_0609BAD0((Mover *)t, t->from + 3);
        PLAY(15, 127)
        t->step++;
    case 12:
        WAITS
        break;
    case 13:
        t->time = 36;
        f->speed.x = -698;
        f->speed.z = ram_0607FB7C[2];
        t->step++;
    case 14:
        WAITS
        break;
    case 15:
        t->routine = 0;
        break;
    }
    f->at.x += f->speed.x; f->at.y += f->speed.y; f->at.z += f->speed.z;
    if (t->body.is_hit == 0) {
        push_matrix();
        translate_by(&f->at);
        rotate_top_y(t->turns[1]);
        rotate_top_z(t->turns[2]);
        {
            Matrix *m = top_matrix;

            seen[0] = (*m)[9];
            seen[1] = (*m)[10];
            seen[2] = (*m)[11];
        }
        add_to_layer(&t->body, seen);
        can_hit(&t->body, 0, 0, 0);
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_sphere(&t->body, seen, 0x780);
        if (t->flags & 4) {
            if (++t->aimed_at > 8) {
                t->flags &= ~4;
                t->aimed_at = 0;
            }
        }
        add_target(t, (long *)&f->at, &t->flags, 0, seen);
        if (is_in_view(*(long *)0x29a058, *(long *)0x29a054)) {
            if (seen[2] < 0x3200) share_06023408((void *)0x29a02c, shade_0609C96A(DEPTH));
            else {
                share_06023208((void *)0x29a200);
                share_06023408((void *)0x29a200, shade_0609C96A(DEPTH));
            }
        }
        pop_matrix();
        show_on_radar((long *)&f->at, 0x176);
    } else {
        Smoke *p = (Smoke *)add_task(t, step_0601B678);
        Smoke *q = (Smoke *)add_task(t, step_0609BEC8);

        COPY3(p->at, f->at)
        COPY3(p->speed, f->speed)
        COPY3(q->at, f->at)
        COPY3(q->speed, f->speed)
        PLAY(14, 127)
        q = (Smoke *)add_task(t, break_0601B748);
        COPY3(q->at, f->at)
        ram_06082940->gone++;
        t->routine = 0;
    }
}

void aim_0609BA48(Motion *m, long far, short a, short by)
{
    m->speed[0] = far * (SINE(a + by) - SINE(a)) / 0x10000;
    m->speed[1] = 0;
    m->speed[2] = far * (COSINE(a + by) - COSINE(a)) / 0x10000;
    m->speed[2] += ram_0607FB84[0];
}

/* one that is where the dragon is, and so far from it, after 40 pictures */
void send_0609BAD0(Mover *t, long *by)
{
    Mover *p;
    long v[3];

    v[0] = (ram_0607FB70[0] + by[0] - t->at[0]) / 40;
    v[1] = (ram_0607FB70[1] + by[1] - t->at[1]) / 40;
    v[2] = (ram_0607FB70[2] + by[2] - t->at[2]) / 40 + ram_0607FB84[0];
    p = (Mover *)add_task(t, step_0609BB64);
    p->from[0] = t->at[0];
    p->from[1] = t->at[1];
    p->from[2] = t->at[2];
    p->speed[0] = v[0];
    p->speed[1] = v[1];
    p->speed[2] = v[2];
}

/* it goes along before the dragon from side to side, from one turn into the next, and sends three */
void aim_0609DF8C(Motion *m, long far, short a, short by);
void send_0609E01C(Mover *t, long *by);
typedef struct { Three at, speed; long round; } Turning;
#define DOWN(k, to, by) if (t->turns[k] - (to) < t->by) t->turns[k] = to; else t->turns[k] -= t->by;
#define UP(k, to, by) if (-t->turns[k] + (to) < t->by) t->turns[k] = to; else t->turns[k] += t->by;
void step_0609D870(Circler *t)
{
    Turning *f = (Turning *)&t->flight;
    long at[3];
    long *seen = at;

    switch (t->step) {
    case 0:
        ram_06082940->shown++;
        f->at.x = t->from[0] + ram_0607FB70[0];
        f->at.y = t->from[1];
        f->at.z = t->from[2] + ram_0607FB70[2];
        t->body.place.group = 2;
        add_child((char)0, &t->body);
        t->step++;
    case 1:
        t->time = 36;
        f->round = 0x44a;
        f->speed.y = 0;
        t->turns[1] = 0x400;
        t->turn_y = 0x400 / (t->time - 1);
        t->turn_z = 102;
        t->step++;
    case 2:
        aim_0609DF8C((Motion *)f, 0x6400, t->turns[1], t->turn_y);
        DOWN(1, 0, turn_y)
        UP(2, 0x400, turn_z)
        WAITS
        break;
    case 3:
        PLAY(13, 127)
        t->time = 109;
        f->round = 0x1db;
        t->turn_y = 0x400 / (t->time - 1);
        t->turn_z = 0;
        t->step++;
    case 4:
        aim_0609DF8C((Motion *)f, 0x8200, t->turns[1], t->turn_y);
        DOWN(1, -0x400, turn_y)
        if (--t->time == 0) t->step++;
        else if (t->time == 60) {
            send_0609E01C((Mover *)t, t->from + 3);
            PLAY(15, 127)
        } else if (t->time == 80) {
            send_0609E01C((Mover *)t, t->from + 6);
            PLAY(15, 127)
        }
        break;
    case 5:
        t->time = 16;
        f->speed.x = -0x437;
        f->speed.z = ram_0607FB7C[2];
        t->turn_y = 0;
        t->turn_z = 102;
        t->step++;
    case 6:
        DOWN(2, 0, turn_z)
        WAITS
        break;
    case 7:
        t->time = 20;
        f->round = 0x323;
        f->speed.y = 0;
        t->turn_y = 0x800 / (t->time - 1);
        t->turn_z = 102;
        t->step++;
    case 8:
        aim_0609DF8C((Motion *)f, 0x1400, t->turns[1], t->turn_y);
        DOWN(1, -0xc00, turn_y)
        UP(2, 0x400, turn_z)
        WAITS
        break;
    case 9:
        t->time = 127;
        f->speed.x = 0x190;
        f->speed.z = ram_0607FB7C[2];
        t->turn_y = 0;
        t->turn_z = 102;
        t->step++;
    case 10:
        DOWN(2, 0, turn_z)
        WAITS
        break;
    case 11:
        PLAY(13, 127)
        t->time = 91;
        f->round = 0x266;
        f->speed.y = 0;
        t->turns[1] = 0x400;
        t->turn_y = 0x400 / (t->time - 1);
        t->turn_z = 102;
        send_0609E01C((Mover *)t, t->from + 9);
        PLAY(15, 127)
        t->step++;
    case 12:
        aim_0609DF8C((Motion *)f, 0x8c00, t->turns[1], t->turn_y);
        DOWN(1, 0, turn_y)
        UP(2, 0x400, turn_z)
        WAITS
        break;
    case 13:
        t->routine = 0;
        break;
    }
    f->at.x += f->speed.x; f->at.y += f->speed.y; f->at.z += f->speed.z;
    if (t->body.is_hit == 0) {
        push_matrix();
        translate_by(&f->at);
        rotate_top_y(t->turns[1]);
        rotate_top_z(t->turns[2]);
        {
            Matrix *m = top_matrix;

            seen[0] = (*m)[9];
            seen[1] = (*m)[10];
            seen[2] = (*m)[11];
        }
        add_to_layer(&t->body, seen);
        can_hit(&t->body, 0, 0, 0);
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_sphere(&t->body, seen, 0x780);
        if (t->flags & 4) {
            if (++t->aimed_at > 8) {
                t->flags &= ~4;
                t->aimed_at = 0;
            }
        }
        add_target(t, (long *)&f->at, &t->flags, 0, seen);
        if (is_in_view(*(long *)0x29a680, *(long *)0x29a67c)) {
            if (seen[2] > 0x3c00) share_06023208((void *)0x29a804);
            else share_06023208((void *)0x29a654);
        }
        pop_matrix();
        show_on_radar((long *)&f->at, 0x176);
    } else {
        Smoke *p = (Smoke *)add_task(t, step_0601B678);

        COPY3(p->at, f->at)
        COPY3(p->speed, f->speed)
        p = (Smoke *)add_task(t, break_0601B748);
        COPY3(p->at, f->at)
        PLAY(14, 127)
        ram_06082940->gone++;
        t->routine = 0;
    }
}

void step_0609E0B0(Mover *t);

void aim_0609DF8C(Motion *m, long far, short a, short by)
{
    a += 0x400;
    m->speed[0] = -(far * (SINE(a + by) - SINE(a))) / 0x10000;
    m->speed[1] = 0;
    m->speed[2] = -(far * (COSINE(a + by) - COSINE(a))) / 0x10000;
    m->speed[2] += ram_0607FB84[0];
}

/* one that is where the dragon is, and so far from it, after 40 pictures */
void send_0609E01C(Mover *t, long *by)
{
    Mover *p;
    long v[3];

    v[0] = (ram_0607FB70[0] + by[0] - t->at[0]) / 40;
    v[1] = (ram_0607FB70[1] + by[1] - t->at[1]) / 40;
    v[2] = (ram_0607FB70[2] + by[2] - t->at[2]) / 40 + ram_0607FB84[0];
    p = (Mover *)add_task(t, step_0609E0B0);
    p->from[0] = t->at[0];
    p->from[1] = t->at[1];
    p->from[2] = t->at[2];
    p->speed[0] = v[0];
    p->speed[1] = v[1];
    p->speed[2] = v[2];
}
