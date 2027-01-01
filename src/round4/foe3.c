/* 0609FFAE: five kinds that are only there to be shot at, and what two of them let go */
#include "foe.h"
extern Moment ram_060C2354[], ram_060C23E4[], ram_060C2490[];
void step_060A01A0(Flyer *t), step_060A0774(Shot *t), step_060A08A2(Shot *t), step_060A0AFC(Shot *t);
int touch_0609F760(long *at);
void step_0601BCC8(Remains *t);
#define SHOW_AT(m, list, n) \
    (m)->moments = list; \
    (m)->count = n; \
    (m)->left = (list)->time; \
    (m)->now = 0;
typedef struct { long at[3], by[3], speed; short angle[2]; } Path;
/* what is said to where a shot comes to: a picture of some seconds, there, and a ball round it that hits */
typedef struct { long at[3]; short look, until; } Blast;
typedef struct {
    TASK
    Task *parent;
    Blast *from;                        /* 14 */
    short time, unknown_1a;
    long at[3];                         /* 1C */
    long unknown_28[11];
    Moving moving;                      /* 54 */
    long unknown_68[3], nearer, unknown_78;
    Body body;                          /* 7C */
    short until;                        /* FC */
} Bang;
extern Moment ram_060C2444[], ram_060C244C[], ram_060C2454[];
#pragma inline(add)
static void add(long *to, long *v)
{
    to[0] += v[0];
    to[1] += v[1];
    to[2] += v[2];
}
#define DRAW_SHOT(size, how, power, from) \
    push_matrix(); \
    translate_top(f->at); \
    m = top_matrix; \
    v[0] = (*m)[9]; \
    v[1] = (*m)[10]; \
    v[2] = (*m)[11]; \
    draw_moving_nearer(w, t->nearer); \
    next_picture(w); \
    pop_matrix(); \
    add_to_layer(&t->body, v); \
    HARMS(&t->body, how, power, from) \
    t->body.is_hit = 0; \
    t->body.tests = 1; \
    set_sphere(&t->body, v, size);
/* how far it goes in a frame, from its speed and its two angles */
#define AIM \
    f->by[1] = fixed_mul(f->speed, SINES->sine[f->angle[0] & 4095]); \
    n = fixed_mul(f->speed, SINES->cosine[f->angle[0] & 4095]); \
    f->by[0] = fixed_mul(n, SINES->sine[f->angle[1] & 4095]); \
    f->by[2] = fixed_mul(n, SINES->cosine[f->angle[1] & 4095]);

void add_0609FFAE(Task *t)
{
    add_task(t, step_060A01A0);
    t->routine = 0;
}

void init_0609FFC6(Flyer *t)
{
    int n;

    START_FLYER(0x2cfc34, 256, 0, 3)
}

void init_060A0030(Flyer *t)
{
    int n;

    START_FLYER(0x2cff20, 256, 0, 3)
}

void init_060A0084(Flyer *t)
{
    int n;

    START_FLYER(0x2d011c, 0, 0, 2)
}

void init_060A00E8(Flyer *t)
{
    int n;

    START_FLYER(0x2d0200, 0, 0, 2)
}

void init_060A0138(Flyer *t)
{
    int n;

    START_FLYER(0x2d0308, 0, 0, 2)
}

/* what flew off: as fast again as the dragon at first, then slower and slower, until its movement is over */
#define SLOWER(x) \
    if ((x) > 0) { \
        if ((x) < 64) (x) = 0; \
        else (x) -= 64; \
    } else { \
        if (-(x) < 64) (x) = 0; \
        else (x) += 64; \
    }
void step_060A01A0(Flyer *t)
{
    Motion *m = (Motion *)t->old_at;

    switch (t->step) {
    case 0:
        m->at[0] = ((Flyer *)t->parent)->at[0];
        m->at[1] = ((Flyer *)t->parent)->at[1];
        m->at[2] = ((Flyer *)t->parent)->at[2];
        t->angle[0] = ((Flyer *)t->parent)->angle[0];
        t->angle[1] = ((Flyer *)t->parent)->angle[1];
        t->angle[2] = ((Flyer *)t->parent)->angle[2];
        m->speed[0] = ram_0607CF48.speed[0] * 2;
        m->speed[1] = ram_0607CF48.speed[1] * 2;
        m->speed[2] = ram_0607CF48.speed[2] * 2;
        if (((Flyer *)t->parent)->time == 0) *(long *)&t->can_be_shot = -10240;
        else *(long *)&t->can_be_shot = 10240;
        t->step++;
    case 1:
        SLOWER(m->speed[0])
        SLOWER(m->speed[1])
        SLOWER(m->speed[2])
        ADD(m->at, m->speed)
        push_matrix();
        translate_top(m->at);
        rotate_top_y(t->angle[1]);
        rotate_top_x(t->angle[0]);
        rotate_top_z(t->angle[2]);
        translate_top_x(*(long *)&t->can_be_shot);
        {
            long *move = (long *)0x2d1230;
            long parts = 0, places = 0, depths = 0;

            draw_0602374C((void *)0x2d05c8, &move, t->now, &parts, &places, &depths);
        }
        pop_matrix();
        if (++t->now >= 100) {
            t->now = 99;
            t->step++;
        }
        break;
    case 2:
        t->routine = 0;
        break;
    }
}

void play_060A039E(Task *t)
{
    PLAY(18, 127)
}

void play_060A03C8(Task *t)
{
    PLAY(18, 127)
}

/* it goes off from where it is towards the dragon */
void shoot_060A03FC(Flyer *t)
{
    Shot *p = (Shot *)add_task(t, step_060A0774);

    START_PUFF(ram_060C2354, 8, 136, 0xf000);
    p->speed = 1280;
    transform_0601F224(t->drawn_at, p->at, ram_0607FD10);
    aim_06015100(p->at, ram_0607FB70, ram_0607FB7C);
    p->nearer = 0;
    PLAY(20, 127)
}

void shoot_060A04C4(Task *t, long *at, long speed, Turn *angle)
{
    Shot *p = (Shot *)add_task(t, step_060A0AFC);

    START_PUFF(ram_060C23E4, 8, 136, 0xf214);
    p->at[0] = at[0];
    p->at[1] = at[1];
    p->at[2] = at[2];
    p->speed = speed;
    p->angle[0] = angle->a[0];
    p->angle[1] = angle->a[1];
    p->nearer = 0;
    PLAY(20, 127)
}

void add_060A0578(Flyer *t)
{
    Shot *p = (Shot *)add_task(t, step_060A08A2);

    START_PUFF(ram_060C2490, 5, 136, 0xf238);
    p->at[0] = t->at[0];
    p->at[1] = t->at[1];
    p->at[2] = t->at[2];
    p->nearer = 0;
}

/* goes off where it was let go, and hits there, for as long as it was told */
void step_060A05CC(Bang *t)
{
    Vector v;
    long *at = t->at;
    Moving *w = &t->moving;
    Matrix *m;

    t->time++;
    switch (t->step) {
    case 0: {
        Blast *from = t->from;

        t->body.place.group = 4;
        add_child(0, &t->body);
        switch (from->look) {
        case 0:
            SHOW_AT(w, ram_060C2444, 1)
            break;
        case 1:
            SHOW_AT(w, ram_060C244C, 1)
            break;
        case 2:
            SHOW_AT(w, ram_060C2454, 1)
            break;
        }
        w->mode = 160;
        w->colour = 0x700;
        w->unknown_01 = 0;
        at[0] = from->at[0];
        at[1] = from->at[1];
        at[2] = from->at[2];
        t->until = from->until;
        t->step++;
    }
    case 1:
        if (t->until < ram_0607CF48.number) {
            t->routine = 0;
            return;
        }
        if (t->body.is_hit != 0) {
        }
        push_matrix();
        translate_top(at);
        m = top_matrix;
        v[0] = (*m)[9];
        v[1] = (*m)[10];
        v[2] = (*m)[11];
        draw_moving_nearer(w, t->nearer);
        next_picture(w);
        pop_matrix();
        add_to_layer(&t->body, v);
        HARMS(&t->body, 1, 0, (long *)0)
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_sphere(&t->body, v, 0x300);
        break;
    }
}

/* a ball that goes straight on, for 100 frames or until it meets something */
void step_060A0774(Shot *t)
{
    Vector v;
    Matrix *m;
    Path *f = (Path *)t->at;
    Moving *w = &t->moving;

    t->time++;
    switch (t->step) {
    case 0:
        t->body.place.group = 4;
        add_child(0, &t->body);
        t->step++;
    case 1:
        if (touch_0609F760(f->at)) {
            t->routine = 0;
            return;
        }
        if (t->body.is_hit != 0) {
            t->routine = 0;
            return;
        }
        if (t->time > 100) {
            t->routine = 0;
            return;
        }
        ADD(f->at, f->by)
        DRAW_SHOT(0x200, 1, 7, f->by)
        break;
    }
}

void step_060A08A2(Shot *t)
{
    long *at = t->at;
    Moving *m = &t->moving;

    t->time++;
    switch (t->step) {
    case 0:
        t->step++;
    case 1:
        push_matrix();
        translate_top(at);
        draw_moving_nearer(m, t->nearer);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
        break;
    }
}

/* one that is aimed again each frame */
void step_060A0934(Shot *t)
{
    Vector v;
    long n;
    Matrix *m;
    Path *f = (Path *)t->at;
    Moving *w = &t->moving;

    t->time++;
    switch (t->step) {
    case 0:
        t->body.place.group = 4;
        add_child(0, &t->body);
        t->step++;
    case 1:
        if (t->body.is_hit != 0) {
            t->routine = 0;
            return;
        }
        if (t->time > 100) {
            t->routine = 0;
            return;
        }
        AIM
        ADD(f->at, f->by)
        DRAW_SHOT(0x200, 1, 7, f->by)
        break;
    }
}

/* one that flies along with the dragon and can be shot */
void step_060A0AFC(Shot *t)
{
    Vector v;
    long n;
    Matrix *m;
    Path *f = (Path *)t->at;
    Moving *w = &t->moving;

    t->time++;
    switch (t->step) {
    case 0:
        t->body.place.group = 2;
        add_child(0, &t->body);
        AIM
        t->step++;
    case 1:
        if (t->body.is_hit != 0) {
            if (t->body.hit.group == 1) {
                Remains *r = (Remains *)add_task(t, step_0601BCC8);

                r->film = (void *)0x233ff8;
                r->at[0] = f->at[0];
                r->at[1] = f->at[1];
                r->at[2] = f->at[2];
                r->speed[0] = 0;
                r->speed[1] = 0;
                r->speed[2] = 0;
            }
            t->routine = 0;
        }
        if (t->time > 100) {
            t->routine = 0;
            return;
        }
        ADD(f->at, f->by)
        add(f->at, ram_0607FB7C);
        DRAW_SHOT(0x200, 1, 7, f->by)
        break;
    }
}
