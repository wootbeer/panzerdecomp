/* 060AC700: something that comes down into the water, and what lets six shots go, one every sixth picture */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "drawn.h"
typedef struct { TASK Task *parent; long unknown_14[2], at[3], speed[3], unknown_34[12], pace, unknown_68[33], unknown_ec, unknown_f0; } Shot;
typedef struct { long at[3], speed[3]; } Flight;
typedef struct { TASK Task *parent; Flight flight; } Smoke;
typedef struct { TASK Task *parent; long at[3]; } Puff;
typedef struct { Body *body[1]; } HungPart;
typedef struct { TASK Task *parent; Flight flight; char unknown_2c[32]; short angle[3]; short unknown_52; HungPart parts[7]; long unknown_70, time; long unknown_78[3], aims[7][3]; short flags[7], unknown_e6; long age; short now, life[1]; char unknown_f0, is_open, open; } Falling;
typedef struct { TASK Task *parent; char unknown_14[232]; short wait; } Gunner;
typedef struct { TASK Task *parent; Flight flight; long unknown_2c[8], from[3], path[6]; long unknown_70[2]; Body body; long age; } Bomb;
typedef struct { TASK Task *parent; long shape, unknown_18, at[3], speed[3]; } Left;
extern long ram_06046154[], ram_060C2A1C[6][3];
void step_0609BE30(Smoke *t);
void step_0609C00E(Puff *t);
void step_0609C3D6(Puff *t);
void step_060AD304(Bomb *t);
void step_060AD0BA(Gunner *t);
void step_060AC700(Falling *t), draw_060AC900(Falling *t);
typedef struct { char unknown_00[104]; long to[3]; } Flash;
typedef struct { long at[3], size; } Round;
typedef struct { long unknown_00[6], depth, width; void *shape; long unknown_24[2]; } Model;
extern Round ram_060C2970[];
extern short ram_060C29E0[];
extern long ram_0607FD10[];
int is_in_view(long width, long depth);
long shade_0609C96A(long depth);
void share_06023408(void *shape, long shade);
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void step_0601D070(Flash *t);
void step_0601BCC8(Left *t);
void transform_0601F2BC(long *v, long *to, Matrix *m);
extern long ram_0607FB84[], ram_060C2A64[8];
long *set_matrix(const long *m);
#define STOP_PLAYING(n) { \
    Sound *s = &sounds[first_sound--]; \
    s->what = n; \
    s->side = 2; \
    s->volume = 0; \
    sounds[first_sound].what = -1; \
}

/* the flyer itself: it comes past, slows down twice while it lets its shots go, and is hit in six parts */
#define WAITS(t) if (--t->time == 0) t->step++;

void step_060AC340(Falling *t)
{
    Flight *f = &t->flight;
    int i;

    switch (t->step) {
    case 0:
        ram_06082940->shown++;
        PLAY(16, 127)
        t->life[0] = 240;
        new_bodies(7, t->parts);
        t->parts[0].body[0]->place.group = 2;
        add_child(0, t->parts[0].body[0]);
        for (i = 1; i < 7; i++) {
            t->parts[i].body[0]->place.group = 2;
            add_child(0, t->parts[i].body[0]);
            add_child(t->parts[0].body[0], t->parts[i].body[0]);
        }
        f->at[0] = ram_0607FB70[0] + 0x19000;
        f->at[1] = ram_0607FB70[1];
        f->at[2] = ram_0607FB70[2] + 0x2300;
        t->angle[1] = -1024;
        t->step++;
    case 1:
        t->time = 73;
        f->speed[0] = -874;
        f->speed[2] = ram_0607FB84[0];
        t->step++;
    case 2:
        WAITS(t)
        break;
    case 3:
        t->time = 164;
        f->speed[0] = -232;
        t->step++;
    case 4:
        WAITS(t)
        else if (t->time == 18) add_task(t, step_060AD0BA);
        break;
    case 5:
        t->time = 164;
        f->speed[0] = -232;
        t->step++;
    case 6:
        WAITS(t)
        break;
    case 7:
        t->time = 73;
        f->speed[0] = -874;
        t->step++;
    case 8:
        WAITS(t)
        break;
    case 9:
        free_bodies_of(7, t->parts);
        t->routine = 0;
        break;
    }
    ADD(f->at, f->speed)
    if (t->parts[0].body[0]->is_hit) {
        long *to;

        for (i = 1; i < 7; i++) {
            if (t->parts[i].body[0]->is_hit) {
                to = t->parts[i].body[0]->touched;
                break;
            }
        }
        switch (t->parts[i].body[0]->hit.c) {
        case 0:
            t->life[0] -= 6;
            break;
        case 6:
            t->life[0] -= 30;
            break;
        }
        if (t->life[0] <= 0) {
            t->life[0] = 0;
            t->routine = step_060AC700;
            free_bodies_of(7, t->parts);
            t->step = 0;
            ram_06082940->gone++;
        } else {
            Flash *p = (Flash *)add_task(t, step_0601D070);

            p->to[0] = to[0];
            p->to[1] = to[1];
            p->to[2] = to[2];
            PLAY(18, 127)
        }
    }
    draw_060AC900(t);
    show_on_radar(f->at, 0x176);
    if (++t->now >= 30) t->now = 0;
}

/* how it is drawn: a body, four wings above, a tail of three, two doors that open, and four wings below; and its seven parts */
#define DRAW(model) if (is_in_view(((Model *)model)->width, ((Model *)model)->depth)) share_06023408(((Model *)model)->shape, shade_0609C96A(*(long *)((char *)top_matrix + 44)));
#define CAN_BE_HIT(part) { \
    Body *b = part; \
    b->place.c = 6; \
    b->place.d = 30; \
    if (f->speed) { \
        b->place.at[0] = f->speed[0]; \
        b->place.at[1] = f->speed[1]; \
        b->place.at[2] = f->speed[2]; \
    } else { \
        b->place.at[0] = 0; \
        b->place.at[1] = 0; \
        b->place.at[2] = 0; \
    } } \
    part->is_hit = 0; \
    part->tests = 1;

void draw_060AC900(Falling *t)
{
    Flight *f = &t->flight;
    long unused[3], seen[3];
    Matrix *m;
    int i;

    push_matrix();
    translate_top(f->at);
    rotate_top_y(t->angle[1]);
    DRAW(0x2a0858)
    m = top_matrix;
    transform_0601F2BC(ram_060C2970[0].at, seen, m);
    add_to_layer(t->parts[0].body[0], seen);
    CAN_BE_HIT(t->parts[0].body[0])
    set_sphere(t->parts[0].body[0], seen, ram_060C2970->size);
    i = 1;
    do {
        transform_0601F2BC(ram_060C2970[i].at, seen, m);
        CAN_BE_HIT(t->parts[i].body[0])
        if (1) set_sphere(t->parts[i].body[0], seen, (ram_060C2970 + i)->size);
        transform_0601F224(seen, t->aims[i], ram_0607FD10);
        t->flags[i] &= ~4;
        add_target(t, t->aims[i], &t->flags[i], 0, seen);
    } while (++i < 7);
    push_matrix();
    translate_top_x(-2000);
    translate_top_y(6763);
    translate_top_z(((short *)0x2a0ec4)[t->now]);
    rotate_top_z(0x82);
    DRAW(0x2a0884)
    pop_matrix();
    push_matrix();
    translate_top_x(-1398);
    translate_top_y(7895);
    translate_top_z(241);
    rotate_top_z(((short *)0x2a0f00)[t->now]);
    DRAW(0x2a08b0)
    pop_matrix();
    push_matrix();
    translate_top_x(2000);
    translate_top_y(6763);
    translate_top_z(241);
    rotate_top_z(((short *)0x2a0fb4)[t->now]);
    DRAW(0x2a08dc)
    pop_matrix();
    push_matrix();
    translate_top_x(1398);
    translate_top_y(7895);
    translate_top_z(241);
    rotate_top_z(((short *)0x2a0ff0)[t->now]);
    DRAW(0x2a0908)
    pop_matrix();
    push_matrix();
    translate_top_y(-1179);
    translate_top_z(321);
    DRAW(0x2a0934)
    push_matrix();
    translate_top_y(1179);
    translate_top_z(-321);
    DRAW(0x2a0960)
    pop_matrix();
    push_matrix();
    translate_top_y(1179);
    translate_top_z(-321);
    DRAW(0x2a098c)
    pop_matrix();
    pop_matrix();
    DRAW(0x2a09b8)
    if (t->is_open && t->open < 14) t->open++;
    push_matrix();
    translate_top_y(-2119);
    translate_top_z(-400);
    if (t->is_open) rotate_top_z(ram_060C29E0[t->open]);
    DRAW(0x2a09e4)
    pop_matrix();
    push_matrix();
    translate_top_y(-2119);
    translate_top_z(-400);
    if (t->is_open) rotate_top_z((ram_060C29E0 + t->open)[15]);
    DRAW(0x2a0a10)
    pop_matrix();
    push_matrix();
    translate_top_x(-4154);
    translate_top_y(3141);
    translate_top_z(-3157);
    rotate_top_y(((short *)0x2a0f3c)[t->now]);
    DRAW(0x2a0a3c)
    pop_matrix();
    push_matrix();
    translate_top_x(-2885);
    translate_top_y(4758);
    translate_top_z(-3157);
    rotate_top_y(((short *)0x2a0f78)[t->now]);
    DRAW(0x2a0a68)
    pop_matrix();
    push_matrix();
    translate_top_x(2885);
    translate_top_y(4758);
    translate_top_z(-3157);
    rotate_top_y(((short *)0x2a102c)[t->now]);
    DRAW(0x2a0a94)
    pop_matrix();
    push_matrix();
    translate_top_x(4154);
    translate_top_y(3141);
    translate_top_z(-3157);
    rotate_top_y(((short *)0x2a1068)[t->now]);
    DRAW(0x2a0ac0)
    pop_matrix();
    pop_matrix();
}

void step_060AC700(Falling *t)
{
    Flight *f = &t->flight;

    switch (t->step) {
    case 0: {
        Smoke *p;

        f->speed[1] = -f->at[1] / 200;
        t->step++;
        t->age = 0;
        p = (Smoke *)add_task(t, step_0609BE30);
        COPY(p->flight.at, f->at)
        COPY(p->flight.speed, f->speed)
        PLAY(19, 127)
    }
    case 1:
        ADD(f->at, f->speed)
        if (++t->age >= 6) {
            Puff *p = (Puff *)add_task(t, step_0609C00E);
            COPY(p->at, f->at)
            t->age = 0;
        }
        if (f->at[1] <= 0) {
            Puff *p = (Puff *)add_task(t, step_0609C3D6);
            p->at[0] = f->at[0];
            p->at[1] = 0;
            p->at[2] = f->at[2];
            PLAY(20, 127)
            t->routine = 0;
            STOP_PLAYING(16)
        }
        break;
    }
    push_matrix();
    translate_top(f->at);
    rotate_top_y(t->angle[1]);
    {
        long *move = (long *)0x2a10a4;
        long parts = 0, places = 0, depths = 0;

        draw_0602374C((void *)0x2a0858, &move, t->now, &parts, &places, &depths);
    }
    pop_matrix();
    show_on_radar(f->at, 374);
    if (++t->now >= 30) t->now = 0;
}

void send_060AD216(Gunner *t, long *from);
#define NEXT(n) \
        t->wait = 6; \
        send_060AD216(t, ram_060C2A1C[n]); \
        t->step++; \

#define WAIT \
        if (--t->wait == 0) t->step++; \
        break;

void step_060AD0BA(Gunner *t)
{
    {
        Task *p = t->parent;

        if (p->routine == 0) {
            t->routine = 0;
            return;
        }
    }
    switch (t->step) {
    case 0:
        NEXT(5)
    case 1:
        WAIT
    case 2:
        NEXT(4)
    case 3:
        WAIT
    case 4:
        NEXT(3)
    case 5:
        WAIT
    case 6:
        NEXT(2)
    case 7:
        WAIT
    case 8:
        NEXT(1)
    case 9:
        WAIT
    case 10:
        send_060AD216(t, ram_060C2A1C[0]);
        t->routine = 0;
        break;
    }
}

void send_060AD216(Gunner *t, long *from)
{
    Falling *p = (Falling *)t->parent;
    long at[3];
    long *m;
    Bomb *b;

    PLAY(17, 127)
    push_matrix();
    m = set_matrix(ram_06046154);
    translate_top(p->flight.at);
    rotate_top_y(p->angle[1]);
    transform_0601F224(from, at, m);
    b = (Bomb *)add_task(t, step_060AD304);
    b->from[0] = at[0];
    b->from[1] = at[1];
    b->from[2] = at[2];
    b->flight.speed[1] = (ram_0607FB70[1] - at[1]) / 40;
    b->flight.speed[2] = ram_0607FB7C[2] - 224;
    pop_matrix();
}

void step_060AD304(Bomb *t)
{
    Flight *f = &t->flight;
    Matrix *m = top_matrix;
    long seen[3];
    Seen on_screen;

    switch (t->step) {
    case 0:
        t->path[0] = t->from[0];
        t->path[1] = t->from[1];
        t->path[2] = t->from[2];
        t->age = 0;
        t->body.place.group = 2;
        add_child((char)0, &t->body);
        t->step++;
    case 1:
        if (t->age > 200) t->routine = 0;
        if (t->body.is_hit != 0) {
            if (t->body.hit.group == 1) {
                Left *p = (Left *)add_task(t, step_0601BCC8);

                p->shape = 0x233ff8;
                p->at[0] = t->path[3];
                p->at[1] = t->path[4];
                p->at[2] = t->path[5];
                p->speed[0] = f->speed[0];
                p->speed[1] = f->speed[1];
                p->speed[2] = f->speed[2];
            }
            t->routine = 0;
        }
        if (t->path[1] <= 0) t->routine = 0;
        if ((t->path[2] - ram_0607FB70[2]) * (f->speed[2] - ram_0607FB84[0]) > 0) t->age += 5;
        t->path[3] = t->path[0] + f->speed[0];
        t->path[4] = t->path[1] + f->speed[1];
        t->path[5] = t->path[2] + f->speed[2];
        t->path[0] = t->path[3];
        t->path[1] = t->path[4];
        t->path[2] = t->path[5];
        transform_0601F2BC(t->path + 3, seen, m);
        if (t->routine) {
            add_to_layer(&t->body, seen);
            HARMS(&t->body, 0, 17, f->speed)
            t->body.is_hit = 0;
            t->body.tests = 1;
            set_sphere(&t->body, seen, 512);
        }
        if (see_point(seen, &on_screen)) {
            DRAW_AT(seen, on_screen, ram_060C2A64[t->age & 7], 0x670, 512)
        }
        t->age++;
        break;
    }
}
