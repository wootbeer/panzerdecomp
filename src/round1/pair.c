/* 0609B97C: models drawn along a path of tables, and two that come one after the other and fall away. */
#include "collide.h"
#include "task.h"
#define TASK \
    TaskRoutine routine; \
    Task *next; \
    void *memory; \
    char is_over, step, unknown_0e[2];
typedef struct {
    unsigned long unknown_00 : 2, is_on : 1, unknown_01 : 29;
    char unknown_04[6];
    short now, unknown_0c, other;       /* 0A */
    char unknown_10[60];
} Moved;
typedef struct { char unknown_00[92]; Moved path; unsigned long unknown_a8 : 2, is_hit : 1, unknown_a9 : 29; } Mover;  /* 5C */
typedef struct { char unknown_00[24]; long depth, width; void *shape; } Model;
typedef struct { long at[3], speed[3], unknown_18[4], pull[3]; } Motion;    /* 28 */
typedef struct Carrier { char unknown_00[16]; struct Carrier *parent; char unknown_14[8]; long at[3]; } Carrier;
typedef struct Both { TASK Carrier *parent; char unknown_14[8]; long left; } Both;     /* 1C */
typedef struct {
    TASK
    Both *parent;
    char unknown_14[4];
    long number;                        /* 18 */
    long state, wait;                   /* 1C */
    Motion motion;                      /* 24 */
    long unknown_58;
    short angle[3];                     /* 5C */
    char unknown_62[2];
    long place[3];                      /* 64 */
    Body body;                          /* 70 */
    short can_be_shot, unknown_f2;      /* F0 */
    long is_falling;                    /* F4 */
} Bird;
typedef struct { TASK Task *parent; long at[3]; } Puff;
typedef struct { short what; char side, volume; } Sound;
extern Sound sounds[32];        /* waiting to be played; what -1: no more */
extern short last_sound, first_sound;
#define PLAY(n, loud) if (1) { \
    Sound *s = &sounds[last_sound++]; \
    s->what = n; \
    s->side = 0; \
    s->volume = loud; \
    sounds[last_sound].what = -1; \
}
typedef struct { long a, shown, gone; } Counts;
extern Counts ram_06082940[8];
typedef long Matrix[12];
extern Matrix *top_matrix;
extern void (*ram_060C283C[])(Bird *);
Task *add_task(void *parent, void *routine);
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *at);
void translate_top_x(long a);
void translate_top_y(long a);
void translate_top_z(long a);
void rotate_top_x(short a);
void rotate_top_y(short a);
void rotate_top_z(short a);
int is_in_view(long width, long depth);
int share_06023208(void *shape);
int share_06023408(void *shape, unsigned short colour);
void draw_0602374C(void *shape, void *move, short n, void *parts, void *places, void *depths);
int add_target(void *t, long *at, short *can_be_shot, int n, long *place);
void show_on_radar(long *at, int picture);
void step_0601B678(Task *t);
void break_0601B748(Task *t);
void step_0609BBAC(Bird *t);
void fall_0609CD74(Bird *t);
void draw_0609BD90(Bird *t);
void add_0609CDF8(Both *t);
#define MOVE(m) \
    (m)->speed[0] += (m)->pull[0]; \
    (m)->speed[1] += (m)->pull[1]; \
    (m)->speed[2] += (m)->pull[2]; \
    (m)->at[0] += (m)->speed[0] >> 8; \
    (m)->at[1] += (m)->speed[1] >> 8; \
    (m)->at[2] += (m)->speed[2] >> 8;
#define LONGS(a) ((long *)(a))
#define SHORTS(a) ((short *)(a))

void draw_0609B97C(Mover *t)
{
    Model *m;

    if (t->path.is_on == 1) {
        translate_top_x(LONGS(0x2883b8)[t->path.other]);
        translate_top_y(LONGS(0x288638)[t->path.other]);
        translate_top_z(LONGS(0x2888b8)[t->path.other]);
        rotate_top_z(SHORTS(0x288db8)[t->path.other]);
        rotate_top_y(SHORTS(0x288c78)[t->path.other]);
        rotate_top_x(SHORTS(0x288b38)[t->path.other]);
    } else {
        translate_top_x(LONGS(0x286750)[t->path.now]);
        translate_top_y(LONGS(0x286890)[t->path.now]);
        translate_top_z(LONGS(0x2869d0)[t->path.now]);
        rotate_top_z(SHORTS(0x286c50)[t->path.now]);
        rotate_top_y(SHORTS(0x286bb0)[t->path.now]);
        rotate_top_x(SHORTS(0x286b10)[t->path.now]);
    }
    m = (Model *)0x282568;
    if (is_in_view(m->width, m->depth)) {
        if (t->is_hit == 1) share_06023408(*(void **)0x284b1c, 0xffff);
        else share_06023208(m->shape);
    }
    t->is_hit = 0;
}

void draw_0609BB10(void)
{
    long move = 0, parts = 0, places = 0, depths = 0;

    draw_0602374C((void *)0x284d70, &move, 0, &parts, &places, &depths);
}

void draw_0609BB40(int is_hit)
{
    if (is_hit) share_06023408((void *)0x285004, 0xffff);
    else share_06023208((void *)0x285004);
}

int get_0609BB70(void)
{
    return 242;
}

void step_0609BB78(Both *t)
{
    switch (t->step) {
    case 0:
        add_0609CDF8(t);
        t->step++;
    case 1:
        break;
    case 2:
        t->routine = 0;
        break;
    }
}

#define PUT(t, step_, from) { \
    Puff *p = (Puff *)add_task(t, step_); \
    p->at[0] = (from)[0]; \
    p->at[1] = (from)[1]; \
    p->at[2] = (from)[2]; }

void step_0609BBAC(Bird *t)
{
    switch (t->step) {
    case 0:
        ram_06082940[0].shown++;
        t->body.place.group = 2;
        add_child((Body *)0, &t->body);
        t->is_falling = 0;
        t->step++;
    case 1:
        if (t->body.is_hit) {
            ram_06082940[0].gone++;
            t->step = 2;
        }
        if (t->is_falling == 0 && t->parent->routine == 0) {
            t->is_falling = 1;
            t->state = 0;
        }
        if (t->is_falling == 1) {
            fall_0609CD74(t);
        } else {
            ram_060C283C[t->number](t);
            t->place[0] = t->parent->parent->parent->at[0] + t->motion.at[0];
            t->place[1] = t->parent->parent->parent->at[1] + t->motion.at[1];
            t->place[2] = t->parent->parent->parent->at[2] + t->motion.at[2];
        }
        push_matrix();
        translate_top(t->place);
        rotate_top_y(t->angle[1]);
        rotate_top_z(t->angle[2]);
        draw_0609BD90(t);
        pop_matrix();
        show_on_radar(t->place, 374);
        break;
    case 2:
        PUT(t, step_0601B678, t->place)
        PUT(t, break_0601B748, t->place)
        PLAY(20, 127)
        t->step = 4;
        break;
    case 3:
        t->step = 4;
        break;
    case 4:
        t->parent->left--;
        t->routine = 0;
        break;
    }
}

#pragma inline(can_hit)
static void can_hit(Body *b, int kind, int power, long *from)
{
    int how;

    if (kind == 0) how = 4;
    else if (kind == 1) how = 6;
    else if (kind == 2) how = 8;
    b->place.c = how;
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

void draw_0609BD90(Bird *t)
{
    long seen[3];
    Matrix *m = top_matrix;

    seen[0] = (*m)[9];
    seen[1] = (*m)[10];
    seen[2] = (*m)[11];
    add_to_layer(&t->body, seen);
    can_hit(&t->body, 0, 0, 0);
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_sphere(&t->body, seen, 1920);
    add_target(t, t->place, &t->can_be_shot, 0, seen);
    if (is_in_view(*(long *)0x289598, *(long *)0x289594)) {
        if ((*top_matrix)[11] < 12800) share_06023208((void *)0x28956c);
        else share_06023208((void *)0x289740);
    }
}

/* how the first of the two flies: twelve legs, the last nine of them over and over */
void fly_0609BE68(Bird *t)
{
    Motion *m = &t->motion;

    switch (t->state) {
    case 0:
        t->motion.at[0] = 0;
        t->motion.at[1] = -6400;
        t->motion.at[2] = 409;
        t->wait = 20;
        t->state++;
    case 1:
        if (--t->wait <= 0) t->state++;
        break;
    case 2:
        t->wait = 24;
        m->speed[0] = 109225;
        m->speed[1] = -27305;
        m->speed[2] = 0;
        m->pull[0] = -4551;
        m->pull[1] = 1137;
        m->pull[2] = -2275;
        t->state++;
    case 3:
        if (--t->wait <= 0) t->state++;
        MOVE(m)
        break;
    case 4:
        t->wait = 24;
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = -45875;
        m->pull[0] = 0;
        m->pull[1] = 0;
        m->pull[2] = 17476;
        t->state++;
    case 5:
        if (--t->wait <= 0) t->state++;
        MOVE(m)
        break;
    case 6:
        t->wait = 20;
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = 131072;
        m->pull[0] = -6553;
        m->pull[1] = 0;
        m->pull[2] = -3276;
        t->state++;
    case 7:
        if (--t->wait <= 0) t->state++;
        MOVE(m)
        break;
    case 8:
        t->wait = 24;
        m->speed[0] = -109225;
        m->speed[1] = 0;
        m->speed[2] = 54614;
        m->pull[0] = 4551;
        m->pull[1] = 0;
        m->pull[2] = 4551;
        t->state++;
    case 9:
        if (--t->wait <= 0) t->state++;
        MOVE(m)
        break;
    case 10:
        t->wait = 20;
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = 196608;
        m->pull[0] = 6553;
        m->pull[1] = 0;
        m->pull[2] = -9830;
        t->state++;
    case 11:
        if (--t->wait <= 0) t->state++;
        MOVE(m)
        break;
    case 12:
        t->wait = 16;
        m->speed[0] = 163840;
        m->speed[1] = 0;
        m->speed[2] = 0;
        m->pull[0] = -10240;
        m->pull[1] = 0;
        m->pull[2] = -10240;
        t->state++;
    case 13:
        if (--t->wait <= 0) t->state++;
        MOVE(m)
        break;
    case 14:
        t->wait = 75;
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = -86825;
        m->pull[0] = -690;
        m->pull[1] = 0;
        m->pull[2] = 460;
        t->state++;
    case 15:
        if (--t->wait <= 0) t->state++;
        MOVE(m)
        break;
    case 16:
        t->wait = 60;
        m->speed[0] = -65536;
        m->speed[1] = 0;
        m->speed[2] = -65536;
        m->pull[0] = 1092;
        m->pull[1] = 0;
        m->pull[2] = 364;
        t->state++;
    case 17:
        if (--t->wait <= 0) t->state++;
        MOVE(m)
        break;
    case 18:
        t->wait = 31;
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = -54077;
        m->pull[0] = 0;
        m->pull[1] = 0;
        m->pull[2] = -532;
        t->state++;
    case 19:
        if (--t->wait <= 0) t->state++;
        MOVE(m)
        break;
    case 20:
        t->wait = 40;
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = -131072;
        m->pull[0] = 1638;
        m->pull[1] = 0;
        m->pull[2] = 3276;
        t->state++;
    case 21:
        if (--t->wait <= 0) t->state++;
        MOVE(m)
        break;
    case 22:
        t->wait = 100;
        m->speed[0] = 52428;
        m->speed[1] = 0;
        m->speed[2] = 0;
        m->pull[0] = -524;
        m->pull[1] = 0;
        m->pull[2] = 1572;
        t->state++;
    case 23:
        if (--t->wait <= 0) t->state = 6;
        MOVE(m)
        break;
    }
}

/* how the second flies: nine legs, the last eight of them over and over */
void fly_0609C7A0(Bird *t)
{
    Motion *m = &t->motion;

    switch (t->state) {
    case 0:
        t->motion.at[0] = 0;
        t->motion.at[1] = -6400;
        t->motion.at[2] = 409;
        t->wait = 88;
        t->state++;
    case 1:
        if (--t->wait <= 0) t->state++;
        break;
    case 2:
        t->wait = 6;
        m->speed[0] = -436905;
        m->speed[1] = -109225;
        m->speed[2] = 0;
        m->pull[0] = 72817;
        m->pull[1] = 18204;
        m->pull[2] = -36408;
        t->state++;
    case 3:
        if (--t->wait <= 0) t->state++;
        MOVE(m)
        break;
    case 4:
        t->wait = 12;
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = 327680;
        m->pull[0] = 9102;
        m->pull[1] = 0;
        m->pull[2] = -18204;
        t->state++;
    case 5:
        if (--t->wait <= 0) t->state++;
        MOVE(m)
        break;
    case 6:
        t->wait = 22;
        m->speed[0] = 115277;
        m->speed[1] = 0;
        m->speed[2] = 115277;
        m->pull[0] = -5069;
        m->pull[1] = 0;
        m->pull[2] = 10138;
        t->state++;
    case 7:
        if (--t->wait <= 0) t->state++;
        MOVE(m)
        break;
    case 8:
        t->wait = 36;
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = 218454;
        m->pull[0] = -2022;
        m->pull[1] = 0;
        m->pull[2] = -6068;
        t->state++;
    case 9:
        if (--t->wait <= 0) t->state++;
        MOVE(m)
        break;
    case 10:
        t->wait = 55;
        m->speed[0] = -70978;
        m->speed[1] = 0;
        m->speed[2] = 0;
        m->pull[0] = 1281;
        m->pull[1] = 0;
        m->pull[2] = -1708;
        t->state++;
    case 11:
        if (--t->wait <= 0) t->state++;
        MOVE(m)
        break;
    case 12:
        t->wait = 60;
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = -131072;
        m->pull[0] = 1456;
        m->pull[1] = 0;
        m->pull[2] = 1456;
        t->state++;
    case 13:
        if (--t->wait <= 0) t->state++;
        MOVE(m)
        break;
    case 14:
        t->wait = 31;
        m->speed[0] = 124908;
        m->speed[1] = 0;
        m->speed[2] = -83273;
        m->pull[0] = -3967;
        m->pull[1] = 0;
        m->pull[2] = -3967;
        t->state++;
    case 15:
        if (--t->wait <= 0) t->state++;
        MOVE(m)
        break;
    case 16:
        t->wait = 40;
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = -196608;
        m->pull[0] = -2457;
        m->pull[1] = 0;
        m->pull[2] = 4915;
        t->state++;
    case 17:
        if (--t->wait <= 0) t->state++;
        MOVE(m)
        break;
    case 18:
        t->wait = 40;
        m->speed[0] = -65536;
        m->speed[1] = 0;
        m->speed[2] = 0;
        m->pull[0] = 1638;
        m->pull[1] = 0;
        m->pull[2] = 5734;
        t->state++;
    case 19:
        if (--t->wait <= 0) t->state = 4;
        MOVE(m)
        break;
    }
}

void fall_0609CD74(Bird *t)
{
    Motion *m = &t->motion;

    switch (t->state) {
    case 0:
        t->wait = 100;
        t->state++;
    case 1:
        if (--t->wait <= 0) t->routine = 0;
        t->place[0] += m->speed[0] >> 8;
        t->place[1] += m->speed[1] >> 8;
        t->place[2] += m->speed[2] >> 8;
        break;
    }
}

void add_0609CDF8(Both *t)
{
    Bird *b;
    int i;

    t->left = 2;
    for (i = 0; i < t->left; i++) {
        b = (Bird *)add_task(t, step_0609BBAC);
        b->number = i;
    }
}
