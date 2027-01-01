/* 060129EA: the dragon and its rider, a routine for each way that it moves; then who sits on it */
#include "task.h"

typedef struct {
    long *x, *y, *z;                    /* for each part: where it is and how it's turned, a value for each moment */
    short *turn_x, *turn_y, *turn_z;
} Move;

typedef struct { short count; long *at; } Part;
typedef struct { short x, y, z; } Turn;
typedef struct { short length; Move *move; } Moves;
typedef struct Bone Bone;
typedef struct Model Model;

typedef struct {
    short how, unknown_02[51];
    Turn turned, unknown_6e, unknown_74, head;          /* 68 */
    short unknown_80[5];
    short now, speed;                   /* 8A */
    short unknown_8e[22];
    short a, b, c, unknown_c0, e, f, g; /* BA */
    short unknown_c8, next, rider, unknown_ce, rider_now, unknown_d2[2];        /* C8 */
    short bend[9], turn[8];             /* D6 */
    short unknown_f8, form;             /* F8 */
    short unknown_fc[47];
    Turn aim;                           /* 15A */
} Dragon;

typedef struct { short flags, next, now, unknown_06, moment, speed, time; } Staged;
typedef struct {
    short length;
    void *what;                         /* 04 */
    void (*start)(Task *t);             /* 08 */
    void (*then)(Staged *s);            /* 0C */
} Stage;
typedef struct {
    short unknown_00[126];
    unsigned short colours[15];         /* FC */
} Coloured;

#define NULL ((void *)0)
#define DRAGON(t) ((Dragon *)((char *)(t) + 28))
#define LONGS(t, at) ((long *)((char *)(t) + (at)))

#define HALF_TURN(a) (((a) & 4095) >= 2048 ? ((a) & 4095) - 4096 : ((a) & 4095))    /* -2048 to 2047 */

extern long ram_0607FBF0[];
extern Bone *ram_06044DF0[];
extern Part ram_06044E3C[];
extern Moves ram_06044FC4[];
extern Model **ram_06044DC8[];
extern short dragon_only;
extern Stage ram_060450A4[];
extern Move ram_06040EC8, ram_06041288, ram_060416E8, ram_06041BFC, ram_06041E38, ram_06042638, ram_06042890, ram_06042B24, ram_06042DB8, ram_06042EF8;
void push_matrix(void);
void pop_matrix(void);
void mul_top(long *m);
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void translate_top_by(long x, long y, long z);
void rotate_top_x(short angle);
void rotate_top_y(short angle);
void rotate_top_z(short angle);
void draw_0602374C(Bone *bone, Move **move, short now, Part **parts, long ***places, short **depths);
int ram_06026980(int far, int near);
int share_06023388(Model *m);
void draw_06013C0C(Task *t);

void draw_060129EA(Task *t)
{
    Move *move;
    Part *parts;
    long **places;
    short *depths;
    long *place[15];
    Dragon *d = DRAGON(t);
    int i;

    place[0] = LONGS(t, 84);
    place[8] = LONGS(t, 120);
    place[10] = LONGS(t, 108);
    place[12] = LONGS(t, 96);
    d->speed = 512;
    for (i = 7; i >= 0; i--) {
        d->bend[i] = 0;
        d->turn[i] = 0;
    }
    d->c = 0;
    d->b = 0;
    d->a = 0;
    d->e = 0;
    d->f = 256;
    d->g = 0;
    push_matrix();
    mul_top(ram_0607FBF0);
    move = (Move *)0x21f240;
    parts = ram_06044E3C;
    places = place;
    depths = NULL;
    draw_0602374C(ram_06044DF0[d->form], &move, d->now, &parts, &places, &depths);
    translate_top_by(0, 100, 76);
    draw_06013C0C(t);
    pop_matrix();
}

void draw_06012B24(Task *t)
{
    Move *move;
    Part *parts;
    long **places;
    short *depths;
    long *place[15];
    Dragon *d = DRAGON(t);
    int i;

    place[0] = LONGS(t, 84);
    place[8] = LONGS(t, 120);
    place[10] = LONGS(t, 108);
    place[12] = LONGS(t, 96);
    d->speed = 512;
    for (i = 7; i >= 0; i--) {
        d->bend[i] = 0;
        d->turn[i] = 0;
    }
    d->c = 0;
    d->b = 0;
    d->a = 0;
    d->e = 0;
    d->f = 256;
    d->g = 0;
    push_matrix();
    mul_top(ram_0607FBF0);
    move = (Move *)0x220378;
    parts = ram_06044E3C;
    places = place;
    depths = NULL;
    draw_0602374C(ram_06044DF0[d->form], &move, d->now, &parts, &places, &depths);
    translate_top_by(0, 100, 76);
    draw_06013C0C(t);
    pop_matrix();
}

void draw_06012C48(Task *t)
{
    Move *move;
    Part *parts;
    long **places;
    short *depths;
    long *place[15];
    Dragon *d = DRAGON(t);
    int i;

    place[0] = LONGS(t, 84);
    place[8] = LONGS(t, 120);
    place[10] = LONGS(t, 108);
    place[12] = LONGS(t, 96);
    d->speed = 512;
    for (i = 7; i >= 0; i--) {
        d->bend[i] = 0;
        d->turn[i] = 0;
    }
    d->c = 0;
    d->b = 0;
    d->a = 0;
    d->e = 0;
    d->f = 256;
    d->g = 0;
    push_matrix();
    mul_top(ram_0607FBF0);
    move = (Move *)0x2214b0;
    parts = ram_06044E3C;
    places = place;
    depths = NULL;
    draw_0602374C(ram_06044DF0[d->form], &move, d->now, &parts, &places, &depths);
    translate_top_by(0, 100, 76);
    draw_06013C0C(t);
    pop_matrix();
}

void draw_06012D68(Task *t)
{
    Move *move;
    Part *parts;
    long **places;
    short *depths;
    long *place[15];
    Dragon *d = DRAGON(t);
    Move *m;
    int i;

    place[0] = LONGS(t, 84);
    place[8] = LONGS(t, 120);
    place[10] = LONGS(t, 108);
    place[12] = LONGS(t, 96);
    d->speed = 256;
    for (i = 7; i >= 0; i--) {
        d->bend[i] = 0;
        d->turn[i] = 0;
    }
    d->c = 0;
    d->b = 0;
    d->a = 0;
    d->e = 0;
    d->f = 256;
    d->g = 0;
    push_matrix();
    mul_top(ram_0607FBF0);
    move = (Move *)0x21cc24;
    parts = ram_06044E3C;
    places = place;
    depths = NULL;
    draw_0602374C(ram_06044DF0[d->form], &move, d->now, &parts, &places, &depths);
    m = &ram_06042890;
    translate_top_x(m->x[d->now]);
    translate_top_y(m->y[d->now]);
    translate_top_z(m->z[d->now]);
    rotate_top_x(m->turn_x[d->now]);
    rotate_top_y(m->turn_y[d->now]);
    draw_06013C0C(t);
    pop_matrix();
}

void draw_06012EE8(Task *t)
{
    Move *move;
    Part *parts;
    long **places;
    short *depths;
    long *place[15];
    Dragon *d = DRAGON(t);
    Move *m;
    int i;

    place[0] = LONGS(t, 84);
    place[8] = LONGS(t, 120);
    place[10] = LONGS(t, 108);
    place[12] = LONGS(t, 96);
    d->speed = 256;
    for (i = 7; i >= 0; i--) {
        d->bend[i] = 0;
        d->turn[i] = 0;
    }
    d->c = 0;
    d->b = 0;
    d->a = 0;
    d->e = 0;
    d->f = 256;
    d->g = 0;
    push_matrix();
    mul_top(ram_0607FBF0);
    move = (Move *)0x21d3e0;
    parts = ram_06044E3C;
    places = place;
    depths = NULL;
    draw_0602374C(ram_06044DF0[d->form], &move, d->now, &parts, &places, &depths);
    m = &ram_06042638;
    translate_top_x(m->x[d->now]);
    translate_top_y(m->y[d->now]);
    translate_top_z(m->z[d->now]);
    rotate_top_x(m->turn_x[d->now]);
    rotate_top_y(m->turn_y[d->now]);
    rotate_top_z(m->turn_z[d->now]);
    draw_06013C0C(t);
    pop_matrix();
}

void draw_0601307C(Task *t)
{
    Move *move;
    Part *parts;
    long **places;
    short *depths;
    long *place[15];
    Dragon *d = DRAGON(t);
    Move *m;
    int i;

    place[0] = LONGS(t, 84);
    place[8] = LONGS(t, 120);
    place[10] = LONGS(t, 108);
    place[12] = LONGS(t, 96);
    d->speed = 256;
    for (i = 7; i >= 0; i--) {
        d->bend[i] = 0;
        d->turn[i] = 0;
    }
    d->c = 0;
    d->b = 0;
    d->a = 0;
    d->e = 0;
    d->f = 256;
    d->g = 0;
    push_matrix();
    mul_top(ram_0607FBF0);
    move = (Move *)0x21e268;
    parts = ram_06044E3C;
    places = place;
    depths = NULL;
    draw_0602374C(ram_06044DF0[d->form], &move, d->now, &parts, &places, &depths);
    m = &ram_06042DB8;
    translate_top_x(m->x[d->now]);
    translate_top_y(m->y[d->now]);
    translate_top_z(m->z[d->now]);
    rotate_top_x(m->turn_x[d->now]);
    rotate_top_y(m->turn_y[d->now]);
    rotate_top_z(m->turn_z[d->now]);
    draw_06013C0C(t);
    pop_matrix();
}

void draw_06013210(Task *t)
{
    Move *move;
    Part *parts;
    long **places;
    short *depths;
    long *place[15];
    Dragon *d = DRAGON(t);
    Move *m;
    int i;

    place[0] = LONGS(t, 84);
    place[8] = LONGS(t, 120);
    place[10] = LONGS(t, 108);
    place[12] = LONGS(t, 96);
    d->speed = 256;
    for (i = 7; i >= 0; i--) {
        d->bend[i] = 0;
        d->turn[i] = 0;
    }
    d->c = 0;
    d->b = 0;
    d->a = 0;
    d->e = 0;
    d->f = 256;
    d->g = 0;
    push_matrix();
    mul_top(ram_0607FBF0);
    move = (Move *)0x21daac;
    parts = ram_06044E3C;
    places = place;
    depths = NULL;
    draw_0602374C(ram_06044DF0[d->form], &move, d->now, &parts, &places, &depths);
    m = &ram_06042B24;
    translate_top_x(m->x[d->now]);
    translate_top_y(m->y[d->now]);
    translate_top_z(m->z[d->now]);
    rotate_top_x(m->turn_x[d->now]);
    rotate_top_y(m->turn_y[d->now]);
    rotate_top_z(m->turn_z[d->now]);
    draw_06013C0C(t);
    pop_matrix();
}

void draw_060133A4(Task *t)
{
    Move *move;
    Part *parts;
    long **places;
    short *depths;
    long *place[15];
    Dragon *d = DRAGON(t);
    int i;

    place[0] = LONGS(t, 84);
    place[8] = LONGS(t, 120);
    place[10] = LONGS(t, 108);
    place[12] = LONGS(t, 96);
    d->speed = 256;
    for (i = 7; i >= 0; i--) {
        d->bend[i] = 0;
        d->turn[i] = 0;
    }
    d->c = 0;
    d->b = 0;
    d->a = 0;
    d->e = 0;
    d->f = 256;
    d->g = 0;
    push_matrix();
    mul_top(ram_0607FBF0);
    move = (Move *)0x21b0cc;
    parts = ram_06044E3C;
    places = place;
    depths = NULL;
    draw_0602374C(ram_06044DF0[d->form], &move, d->now, &parts, &places, &depths);
    translate_top_by(0, 100, 76);
    draw_06013C0C(t);
    pop_matrix();
}

void draw_060134C4(Task *t)
{
    Move *move;
    Part *parts;
    long **places;
    short *depths;
    long *place[15];
    Dragon *d = DRAGON(t);
    int i;

    place[0] = LONGS(t, 84);
    place[8] = LONGS(t, 120);
    place[10] = LONGS(t, 108);
    place[12] = LONGS(t, 96);
    d->speed = 256;
    for (i = 7; i >= 0; i--) {
        d->bend[i] = 0;
        d->turn[i] = 0;
    }
    d->c = 0;
    d->b = 0;
    d->a = 0;
    d->e = 0;
    d->f = 256;
    d->g = 0;
    push_matrix();
    mul_top(ram_0607FBF0);
    move = (Move *)0x21b61c;
    parts = ram_06044E3C;
    places = place;
    depths = NULL;
    draw_0602374C(ram_06044DF0[d->form], &move, d->now, &parts, &places, &depths);
    translate_top_by(0, 100, 76);
    draw_06013C0C(t);
    pop_matrix();
}

void draw_060135E4(Task *t)
{
    Move *move;
    Part *parts;
    long **places;
    short *depths;
    long *place[15];
    Dragon *d = DRAGON(t);
    int i;

    place[0] = LONGS(t, 84);
    place[8] = LONGS(t, 120);
    place[10] = LONGS(t, 108);
    place[12] = LONGS(t, 96);
    d->speed = 256;
    for (i = 7; i >= 0; i--) {
        d->bend[i] = 0;
        d->turn[i] = 0;
    }
    d->c = 0;
    d->b = 0;
    d->a = 0;
    d->e = 0;
    d->f = 256;
    d->g = 0;
    push_matrix();
    mul_top(ram_0607FBF0);
    move = &ram_06041288;
    parts = ram_06044E3C;
    places = place;
    depths = NULL;
    draw_0602374C(ram_06044DF0[d->form], &move, d->now, &parts, &places, &depths);
    translate_top_by(0, 100, 76);
    draw_06013C0C(t);
    pop_matrix();
}

void draw_06013704(Task *t)
{
    Move *move;
    Part *parts;
    long **places;
    short *depths;
    long *place[15];
    Dragon *d = DRAGON(t);
    int i;

    place[0] = LONGS(t, 84);
    place[8] = LONGS(t, 120);
    place[10] = LONGS(t, 108);
    place[12] = LONGS(t, 96);
    d->speed = 256;
    for (i = 7; i >= 0; i--) {
        d->bend[i] = 0;
        d->turn[i] = 0;
    }
    d->c = 0;
    d->b = 0;
    d->a = 0;
    d->e = 0;
    d->f = 256;
    d->g = 0;
    push_matrix();
    mul_top(ram_0607FBF0);
    move = &ram_06040EC8;
    parts = ram_06044E3C;
    places = place;
    depths = NULL;
    draw_0602374C(ram_06044DF0[d->form], &move, d->now, &parts, &places, &depths);
    translate_top_by(0, 100, 76);
    draw_06013C0C(t);
    pop_matrix();
}

void draw_06013824(Task *t)
{
    Move *move;
    Part *parts;
    long **places;
    short *depths;
    long *place[15];
    Dragon *d = DRAGON(t);
    Move *m;
    int i;

    place[0] = LONGS(t, 84);
    place[8] = LONGS(t, 120);
    place[10] = LONGS(t, 108);
    place[12] = LONGS(t, 96);
    d->speed = 256;
    for (i = 7; i >= 0; i--) {
        d->bend[i] = 0;
        d->turn[i] = 0;
    }
    d->c = 0;
    d->b = 0;
    d->a = 0;
    d->e = 0;
    d->f = 256;
    d->g = 0;
    push_matrix();
    mul_top(ram_0607FBF0);
    move = &ram_060416E8;
    parts = ram_06044E3C;
    places = place;
    depths = NULL;
    draw_0602374C(ram_06044DF0[d->form], &move, d->now, &parts, &places, &depths);
    m = &ram_06042EF8;
    translate_top_y(m->y[d->now]);
    translate_top_z(m->z[d->now]);
    rotate_top_x(m->turn_x[d->now]);
    draw_06013C0C(t);
    pop_matrix();
}

void draw_0601397C(Task *t)
{
    Move *move;
    Part *parts;
    long **places;
    short *depths;
    Dragon *d = DRAGON(t);
    Move *m;

    d->speed = 256;
    push_matrix();
    mul_top(ram_0607FBF0);
    move = (Move *)0x222360;
    parts = NULL;
    places = NULL;
    depths = NULL;
    draw_0602374C(ram_06044DF0[d->form], &move, d->now, &parts, &places, &depths);
    m = &ram_06041BFC;
    translate_top_x(m->x[d->now]);
    translate_top_y(m->y[d->now]);
    translate_top_z(m->z[d->now]);
    rotate_top_x(m->turn_x[d->now]);
    rotate_top_y(m->turn_y[d->now]);
    rotate_top_z(m->turn_z[d->now]);
    draw_06013C0C(t);
    pop_matrix();
}

void draw_06013A84(Task *t)
{
    Move *move;
    Part *parts;
    long **places;
    short *depths;
    Dragon *d = DRAGON(t);
    Move *m;

    d->speed = 256;
    push_matrix();
    mul_top(ram_0607FBF0);
    move = (Move *)0x21bccc;
    parts = NULL;
    places = NULL;
    depths = NULL;
    draw_0602374C(ram_06044DF0[d->form], &move, d->now, &parts, &places, &depths);
    m = &ram_06041E38;
    translate_top_x(m->x[d->now]);
    translate_top_y(m->y[d->now]);
    translate_top_z(m->z[d->now]);
    rotate_top_x(m->turn_x[d->now]);
    rotate_top_y(m->turn_y[d->now]);
    rotate_top_z(m->turn_z[d->now]);
    draw_06013C0C(t);
    pop_matrix();
}

void draw_06013B8C(Task *t)
{
    Move *move;
    Part *parts;
    long **places;
    short *depths;
    Dragon *d = DRAGON(t);

    d->speed = 256;
    push_matrix();
    mul_top(ram_0607FBF0);
    move = (Move *)0x21bccc;
    parts = NULL;
    places = NULL;
    depths = NULL;
    draw_0602374C(ram_06044DF0[d->form], &move, d->now, &parts, &places, &depths);
    rotate_top_z(((short *)0x21b784)[d->now]);
    translate_top_by(0, 100, 76);
    draw_06013C0C(t);
    pop_matrix();
}

/* the rider: looks where it aims, or goes through a movement of its own */
void draw_06013C0C(Task *t)
{
    Dragon *d = DRAGON(t);

    if (dragon_only == 1) return;
    switch (d->how) {
    case 10:
    case 12: {
        Move *move;
        Part *parts;
        long **places;
        short *depths;

        push_matrix();
        rotate_top_y(-1024);
        move = ram_06044FC4[d->rider].move;
        parts = NULL;
        places = NULL;
        depths = NULL;
        draw_0602374C((Bone *)0x218ca0, &move, d->rider_now, &parts, &places, &depths);
        pop_matrix();
        if (d->rider == d->next) {
            if (++d->rider_now >= ram_06044FC4[d->rider].length) d->rider_now = ram_06044FC4[d->rider].length - 1;
        } else {
            d->rider = d->next;
            d->rider_now = 0;
        }
        break;
    }
    case 11: {
        Move *move;
        Part *parts;
        long **places;
        short *depths;

        push_matrix();
        rotate_top_y(-1024);
        move = ram_06044FC4[d->rider].move;
        parts = NULL;
        places = NULL;
        depths = NULL;
        draw_0602374C((Bone *)0x218ca0, &move, d->rider_now, &parts, &places, &depths);
        pop_matrix();
        if (++d->rider_now >= ram_06044FC4[d->rider].length) {
            d->rider = d->next;
            d->rider_now = 0;
        }
        break;
    }
    default: {
        Turn body, head, gun;
        Model **m;

        body.x = d->aim.x - d->turned.x;
        body.y = HALF_TURN(d->aim.y - d->turned.y);
        gun.y = body.y;
        body.y = body.y < 1024 ? body.y : 1024;
        body.y = body.y > -1024 ? body.y : -1024;
        head.x = d->head.x - body.x;
        head.y = d->head.y - body.y;
        gun.y = gun.y - body.y;
        push_matrix();
        if (ram_06026980(512, -256)) {
            m = ram_06044DC8[d->form];
            share_06023388(m[0]);
            translate_top_by(0, 21, 7);
            rotate_top_y(body.y);
            rotate_top_x(body.x);
            share_06023388(m[1]);
            push_matrix();
            translate_top_by(32, 55, -35);
            rotate_top_y(gun.y);
            share_06023388(m[2]);
            pop_matrix();
            push_matrix();
            translate_top_by(-35, 57, -39);
            share_06023388(m[3]);
            pop_matrix();
            push_matrix();
            translate_top_by(0, 76, -38);
            rotate_top_y(head.y);
            rotate_top_x(head.x);
            share_06023388(m[4]);
            pop_matrix();
        }
        pop_matrix();
        break;
    }
    }
}

/* one step of a moving part: which picture comes next */
void *next_06013EFC(Task *t, Stage *stages, Staged *s)
{
    void *what = NULL;

    if (stages->what == NULL) stages[s->now].start(t);
    else what = stages[s->now].what;
    s->time += s->speed;
    s->moment = s->time >> 8;
    if (s->moment >= stages[s->now].length) {
        s->moment -= stages[s->now].length;
        s->time &= 255;
        s->flags |= 2;
    } else {
        s->flags &= ~2;
    }
    if (s->flags & 1) {
        s->now = s->next;
        s->next = 0;
        s->time = 0;
        s->moment = 0;
        s->flags &= ~1;
    } else {
        stages[s->now].then(s);
    }
    return what;
}

void set_colours_06013FD8(Task *t)
{
    Coloured *b = (Coloured *)((char *)t + 28);
    int i;

    i = 0;
    do {
        b->colours[i] = 0xc210;
    } while (++i < 15);
}

void set_0601400E(Task *t)
{
    *(long *)((char *)t + 84) = 0;
    *(long *)((char *)t + 88) = 0;
    *(long *)((char *)t + 92) = 768;
    *(long *)((char *)t + 96) = 0;
    *(long *)((char *)t + 100) = 0;
    *(long *)((char *)t + 104) = 768;
    *(long *)((char *)t + 108) = 0;
    *(long *)((char *)t + 112) = 0;
    *(long *)((char *)t + 116) = 768;
    *(long *)((char *)t + 120) = 0;
    *(long *)((char *)t + 124) = 0;
    *(long *)((char *)t + 128) = 1280;
}

/* 06014068: who rides, for the episodes in which nobody steers: sits, or turns when hit or when asked to */
typedef long Matrix[12];
extern Matrix *top_matrix;
extern long ram_0607FC20[];
extern Move *ram_06045084[];
extern long ram_06045094[];
extern long ram_06082358, ram_0608237C;
void scale_top_x(long x);
void scale_top_y(long y);
void scale_top_z(long z);

typedef struct {
    char unknown_00[84];
    long at[4][3];                      /* 54 */
    char unknown_84[28];
    short asked, kind, unknown_a4, now; /* A0 */
    char unknown_a8[203];
    char is_hit;                        /* 173 */
    char unknown_174[4];
    short aim;                          /* 178 */
} Rider;

#define GET_PLACE(v) { \
    Matrix *m = top_matrix; \
    v[0] = (*m)[9]; \
    v[1] = (*m)[10]; \
    v[2] = (*m)[11]; \
}

void draw_06014068(Rider *t)
{
    Dragon *d = DRAGON(t);

    if (++t->now >= ram_06045094[t->kind]) {
        t->now = 0;
        t->kind = 0;
    }
    if (t->asked == 9 || t->asked == 10 || t->asked == 11 || t->asked == 12) {
        t->kind = 1;
        t->now = 0;
    } else if (ram_0608237C && t->is_hit != 0 && d->how != 10 && d->how != 12) {
        t->kind = 2;
        t->now = 0;
    }
    t->asked = 0;
    t->kind &= 3;
    push_matrix();
    mul_top(ram_0607FC20);
    scale_top_x(0x30000);
    scale_top_y(0x30000);
    scale_top_z(0x30000);
    if ((ram_06082358 & 0x40000) == 0) rotate_top_y((short)(t->aim - 1024));
    else rotate_top_y(-1024);
    GET_PLACE(t->at[0])
    GET_PLACE(t->at[1])
    GET_PLACE(t->at[2])
    GET_PLACE(t->at[3])
    if (t->at[0][2] > 256) {
        Move *move = ram_06045084[t->kind];
        Part *parts = NULL;
        long **places = NULL;
        short *depths = NULL;

        draw_0602374C((Bone *)0x218ca0, &move, t->now, &parts, &places, &depths);
    }
    pop_matrix();
}

typedef struct { short unknown_00[65]; Staged staged; } Moment28;
void draw_06014250(Task *t)
{
    Moment28 *b = (Moment28 *)((char *)t + 28);

    next_06013EFC(t, ram_060450A4, &b->staged);
}
