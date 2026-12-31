/* 060906F0: explosions of the first episode: moving pictures, and shapes that burn out; lists of bursts, one after the other (as main/burst.c) */
#include "task.h"
#include "drawing.h"
typedef struct { short xa, ya, width, height; unsigned short picture; } Shape;
typedef struct { signed char time, unknown_01[7]; } Moment;
typedef struct {
    signed char state, unknown_01, count, left, now, unknown_05;
    unsigned short mode, colour;        /* 06 */
    short unknown_0a;
    Moment *moments;                    /* 0C */
    long unknown_10;
} Moving;
typedef struct { long by[3]; short wait, kind; } NextBurst;
typedef struct { long *x, *y, *z, unknown_0c; } Way;    /* where one part is, picture by picture */
typedef struct {
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    long at[3];                 /* 14 */
    char unknown_20[44];
    Moving moving;              /* 4C */
    char unknown_60[20];
    signed char now, wait;      /* 74 */
    short time, colour;         /* 76 */
    char is_near;               /* 7A */
} Fire;
typedef struct {
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    char unknown_14[68];
    long *from;                 /* 58 */
    long by[3];                 /* 5C */
    char unknown_68[12];
    short now, kind;            /* 74 */
} Burst;
typedef struct {
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    long *from;                 /* 14 */
    long wait;                  /* 18: until the next */
    NextBurst *next_one;        /* 1C */
    short left;                 /* 20: how many */
} Bursts;
typedef struct {
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    struct Burning *parent;
    long *from;                 /* 14 */
    long wait, left;            /* 18 */
    short every;                /* 20 */
} Fires;
struct Burning { char unknown_00[280]; char fires; };
extern Moment ram_060B3590[], ram_060B3670[];
extern Shape ram_060B5038[7], ram_060B5B30[7];
extern long ram_060B5080[12], ram_060B5B78[12];
extern short ram_060B50B0[12], ram_060B5BA8[12];
extern Way ram_060B50C8[9], ram_060B5BC0[5];
extern NextBurst ram_060B5C10[9], ram_060B5CA0[11];
extern Shape ram_060B5D50[16], ram_060B5DF0[16], ram_060B5E90[16], ram_060B5F30[16], ram_060B5FD0[16], ram_060B6070[16];
extern Shape ram_060B6110[18], ram_060B61C4[18], ram_060B6278[18], ram_060B632C[18];
extern long *top_matrix, ram_0607FB70[3], ram_0607CF80[];
Task *add_task(void *parent, void *routine);
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *v);
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
int is_in_view(long width, long depth);
int draw_moving(Moving *m);
int next_picture(Moving *m);
void draw_0601D4E8(Shape *s, unsigned short control, unsigned short mode, unsigned short colour, Shades *shades);
void step_06090DC0(Bursts *t);
void step_06090E68(Bursts *t);
void step_06090F0C(Burst *t);
void step_06090FF0(Burst *t);

void step_060906F0(Fire *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060B3590;
        m->moments = p;
        m->count = 9;
        m->left = p->time;
        m->now = 0;
        m->mode = 136;
        m->colour = 0xf098;
        m->unknown_01 = 0;
        t->step++;
    case 1:
        push_matrix();
        translate_top(at);
        draw_moving(m);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}

void step_06090774(Fire *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060B3670;
        m->moments = p;
        m->count = 15;
        m->left = p->time;
        m->now = 0;
        m->mode = 136;
        m->colour = 0xf098;
        m->unknown_01 = 0;
        t->step++;
    case 1:
        push_matrix();
        translate_top(at);
        draw_moving(m);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}

/* nine parts that fly apart */
void step_06090818(Fire *t)
{
    short i;
    unsigned short mode;
    short control = 4096;
    short depth = -5120;

    switch (t->step) {
    case 0:
        t->wait = 2;
        t->step++;
    case 1:
        if (t->time >= 59) t->routine = 0;
        for (i = 0; i < 12 && ram_060B5080[i] <= t->time; i++) ;
        t->colour = ram_060B50B0[i - 1];
        mode = 136;
        if (t->time >= 36) mode = 139;
        if (t->time >= 48) mode |= 256;
        push_matrix();
        translate_top(t->at);
        translate_top_x(ram_060B50C8[0].x[t->time]);
        translate_top_y(ram_060B50C8[0].y[t->time]);
        translate_top_z(ram_060B50C8[0].z[t->time]);
        t->is_near = top_matrix[11] > 76800 ? 0 : 1;
        if (is_in_view(0, depth)) draw_0601D4E8(&ram_060B5038[t->now], control, mode, t->colour, 0);
        pop_matrix();
        if (t->is_near) {
            i = 1;
            do {
                push_matrix();
                translate_top(t->at);
                translate_top_x(ram_060B50C8[i].x[t->time]);
                translate_top_y(ram_060B50C8[i].y[t->time]);
                translate_top_z(ram_060B50C8[i].z[t->time]);
                if (is_in_view(0, depth)) draw_0601D4E8(&ram_060B5038[t->now], control, mode, t->colour, 0);
                pop_matrix();
                i++;
            } while (i < 9);
        }
        if (--t->wait <= 0) {
            t->now++;
            if (t->now >= 7) t->now = 0;
            t->wait = 2;
        }
        t->time++;
        break;
    }
}

/* five parts, at half the speed, that move out of the dragon's way */
void step_06090A90(Fire *t)
{
    short i;
    unsigned short mode;
    short control = 4096;
    short depth = -5120;
    long n = t->time >> 1;

    if (n >= 40) {
        t->routine = 0;
        return;
    }
    switch (t->step) {
    case 0:
        t->wait = 2;
        t->step++;
    case 1:
        for (i = 0; i < 12 && ram_060B5B78[i] <= n; i++) ;
        t->colour = ram_060B5BA8[i - 1];
        mode = 136;
        if (n >= 16) mode = 139;
        if (n >= 28) mode |= 256;
        if (ram_0607FB70[0] - t->at[0] > 0) t->at[0] += -192;
        else t->at[0] += 192;
        t->at[1] += 128;
        t->at[2] += ram_0607CF80[0] >> 1;
        push_matrix();
        translate_top(t->at);
        translate_top_x(ram_060B5BC0[0].x[n]);
        translate_top_y(ram_060B5BC0[0].y[n]);
        translate_top_z(ram_060B5BC0[0].z[n]);
        t->is_near = top_matrix[11] > 76800 ? 0 : 1;
        if (is_in_view(0, depth)) draw_0601D4E8(&ram_060B5B30[t->now], control, mode, t->colour, 0);
        pop_matrix();
        if (t->is_near) {
            i = 1;
            do {
                push_matrix();
                translate_top(t->at);
                translate_top_x(ram_060B5BC0[i].x[n]);
                translate_top_y(ram_060B5BC0[i].y[n]);
                translate_top_z(ram_060B5BC0[i].z[n]);
                if (is_in_view(0, depth)) draw_0601D4E8(&ram_060B5B30[t->now], control, mode, t->colour, 0);
                pop_matrix();
                i++;
            } while (i < 5);
        }
        if (--t->wait <= 0) {
            t->now++;
            if (t->now >= 7) t->now = 0;
            t->wait = 2;
        }
        t->time++;
        break;
    }
}

/* one fire after the other, at the same place */
void step_06090D04(Fires *t)
{
    Fire *b;

    if (--t->left < 0) {
        t->parent->fires--;
        t->routine = 0;
    }
    if (--t->wait <= 0) {
        b = (Fire *)add_task(t, step_06090A90);
        b->at[0] = t->from[0];
        b->at[1] = t->from[1];
        b->at[2] = t->from[2];
        t->wait = t->every;
    }
}

void add_06090D54(Task *parent, long *from)
{
    Bursts *t = (Bursts *)add_task(parent, step_06090DC0);

    t->from = from;
    t->next_one = ram_060B5C10;
    t->wait = t->next_one->wait;
    t->left = 9;
}

void add_06090D94(Task *parent, long *from)
{
    Bursts *t = (Bursts *)add_task(parent, step_06090DC0);

    t->from = from;
    t->next_one = ram_060B5CA0;
    t->wait = t->next_one->wait;
    t->left = 11;
}

void step_06090DC0(Bursts *t)
{
    Burst *b;

    if (t->parent->routine == 0) {
        t->routine = 0;
        return;
    }
    if (t->left <= 0) {
        t->routine = 0;
        return;
    }
    while (t->wait == 0) {
        b = (Burst *)add_task(t, step_06090F0C);
        b->from = t->from;
        b->by[0] = t->next_one->by[0];
        b->by[1] = t->next_one->by[1];
        b->by[2] = t->next_one->by[2] - 512;
        b->kind = t->next_one->kind;
        if (--t->left <= 0) break;
        t->next_one++;
        t->wait = t->next_one->wait;
    }
    t->wait--;
}

void step_06090E68(Bursts *t)
{
    Burst *b;
    long at[3];

    if (t->parent->routine == 0) {
        t->routine = 0;
        return;
    }
    if (t->left <= 0) {
        t->routine = 0;
        return;
    }
    while (t->wait == 0) {
        b = (Burst *)add_task(t, step_06090FF0);
        b->from = t->from;
        b->by[0] = t->next_one->by[0];
        b->by[1] = t->next_one->by[1];
        b->by[2] = t->next_one->by[2] - 512;
        b->kind = t->next_one->kind;
        if (--t->left <= 0) break;
        t->next_one++;
        t->wait = t->next_one->wait;
    }
    t->wait--;
}

void step_06090F0C(Burst *t)
{
    Shape *s;
    long at[3];

    switch (t->kind) {
    case 0:
        s = ram_060B5D50;
        break;
    case 1:
        s = ram_060B5DF0;
        break;
    case 2:
        s = ram_060B5E90;
        break;
    case 3:
        s = ram_060B5F30;
        break;
    case 4:
        s = ram_060B5FD0;
        break;
    case 5:
        s = ram_060B6070;
        break;
    }
    at[0] = t->from[0] + t->by[0];
    at[1] = t->from[1] + t->by[1];
    at[2] = t->from[2] + t->by[2];
    push_matrix();
    translate_top(at);
    draw_0601D4E8(&s[t->now], 4096, 136, 0xf1b4, 0);
    pop_matrix();
    if (++t->now >= 16U) t->routine = 0;
}

void step_06090FF0(Burst *t)
{
    Shape *s;
    long at[3];

    switch (t->kind) {
    case 0:
        s = ram_060B6110;
        break;
    case 1:
        s = ram_060B61C4;
        break;
    case 2:
        s = ram_060B6278;
        break;
    case 3:
        s = ram_060B632C;
        break;
    }
    at[0] = t->from[0] + t->by[0];
    at[1] = t->from[1] + t->by[1];
    at[2] = t->from[2] + t->by[2];
    push_matrix();
    translate_top(at);
    draw_0601D4E8(&s[t->now], 4096, 136, 0xf1b0, 0);
    pop_matrix();
    if (++t->now >= 18U) t->routine = 0;
}
