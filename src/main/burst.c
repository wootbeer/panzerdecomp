/* 0601B3F0: three bursts of fire, one after the other; a moving picture that goes by with the ground */
#include "task.h"

typedef struct { char c[10]; } Ten;

typedef struct {
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    long place[3];              /* 14 */
    char unknown_20[44];
    union { long at[3], left; } u;      /* 4C; the second is for the one that starts the others: how long yet */
    long *from;                 /* 58 */
    long by[3];                 /* 5C */
    char unknown_68[12];
    short now;                  /* 74 */
} Burst;

typedef struct {
    Ten *pictures;
    unsigned short *modes, *colours;
    unsigned long count;
} Film;

typedef struct {
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    Film *film;                 /* 14 */
    long unknown_18;
    long at[3];                 /* 1C */
    char unknown_28[208];
    unsigned long now;          /* F8 */
} Showing;

typedef struct { long by[3]; void *shape; } Piece;

typedef struct {
    long at[3], speed[3], unknown_18[4], pull[3];
} Motion;

typedef struct Falling Falling;
struct Falling {
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Falling *parent;
    Motion motion;              /* 14 */
    long unknown_48;
    Piece *piece;               /* 4C */
    short angle[3];             /* 50 */
};

extern Piece ram_06045AD4[4];
void step_0601B7A0(Falling *t);
typedef struct { char unknown_00[48]; long speed[3]; } Ground;
extern Ground ram_0607CF48;
extern Ten ram_0604562C[12], ram_060456BC[12], ram_0604574C[12];
extern short ram_060456A4[12], ram_06045734[12], ram_060457C4[12];

typedef struct Shown {
    char unknown_00[0xf0];
    long at[3];                 /* F0 */
    short angle[3];             /* FC */
    char unknown_102[30];
    short swing[3];             /* 120 */
    short unknown_126;
    void *shape;                /* 128 */
    long *move;                 /* 12C */
    long depths;                /* 130 */
    long drawn_at[3];           /* 134 */
    char unknown_140[8];
    short now;                  /* 148 */
} Shown;

typedef long Matrix[12];
extern Matrix *top_matrix;
void rotate_top_x(int angle);
void rotate_top_y(int angle);
void draw_0602374C(void *shape, long **move, short now, long *parts, long *places, long *depths);

typedef struct { long by[3]; short wait; char kind, unknown_0f; } NextBurst;

typedef struct {
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    long wait;                  /* 14: until the next */
    long left;                  /* 18: how many */
    NextBurst *next_one;        /* 1C */
    long *from;                 /* 20 */
} Bursts;

void step_0601B3F0(Burst *t);
void step_0601B4C8(Burst *t);
void step_0601B5A0(Burst *t);
Task *add_task(void *parent, void *routine);
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *v);
void rotate_top_z(int angle);
void share_06023208(void *shape);
void draw_0601D4E8(Ten *a, long b, long c, long d, long e);
void draw_0601D788(Ten *a, long b, long c, long d, long e);

/* 0601B13C: a thing in its place and turned; two angles are added */
void draw_shown(Shown *t)
{
    long *move;
    long parts, places, depths;
    short a[3];
    Matrix *m;

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    if (t->shape) {
        push_matrix();
        translate_top(t->at);
        rotate_top_y(a[1]);
        rotate_top_x(a[0]);
        rotate_top_z(a[2]);
        m = top_matrix;
        t->drawn_at[0] = (*m)[9];
        t->drawn_at[1] = (*m)[10];
        t->drawn_at[2] = (*m)[11];
        move = t->move;
        parts = 0;
        places = 0;
        depths = t->depths;
        draw_0602374C(t->shape, &move, t->now, &parts, &places, &depths);
        pop_matrix();
    }
}

/* the same, with a shape for each moment */
void draw_shown_by_shapes(Shown *t)
{
    long *move;
    long parts, places, depths;
    short a[3];
    Matrix *m;

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    if (t->move) {
        push_matrix();
        translate_top(t->at);
        rotate_top_y(a[1]);
        rotate_top_x(a[0]);
        rotate_top_z(a[2]);
        m = top_matrix;
        t->drawn_at[0] = (*m)[9];
        t->drawn_at[1] = (*m)[10];
        t->drawn_at[2] = (*m)[11];
        t->shape = (void *)t->move[t->now];
        move = 0;
        parts = 0;
        places = 0;
        depths = t->depths;
        draw_0602374C(t->shape, &move, 0, &parts, &places, &depths);
        pop_matrix();
    }
}

/* what a list says goes off, one after the other */
void step_0601B340(Bursts *t)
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
        switch (t->next_one->kind) {
        case 0:
            b = (Burst *)add_task(t, step_0601B3F0);
            break;
        case 1:
            b = (Burst *)add_task(t, step_0601B4C8);
            break;
        case 2:
            b = (Burst *)add_task(t, step_0601B5A0);
            break;
        }
        b->from = t->from;
        b->by[0] = t->next_one->by[0];
        b->by[1] = t->next_one->by[1];
        b->by[2] = t->next_one->by[2];
        if (--t->left <= 0) break;
        t->next_one++;
        t->wait = t->next_one->wait;
    }
    t->wait--;
}

void step_0601B3F0(Burst *t)
{
    if (t->parent->routine == 0) {
        t->routine = 0;
        return;
    }
    t->u.at[0] = t->from[0] + t->by[0];
    t->u.at[1] = t->from[1] + t->by[1];
    t->u.at[2] = t->from[2] + t->by[2];
    push_matrix();
    translate_top(t->u.at);
    draw_0601D4E8(&ram_0604562C[(signed char)t->now], 4096, 136, ram_060456A4[t->now], 0);
    pop_matrix();
    if (++t->now >= 12U) t->routine = 0;
}

void step_0601B4C8(Burst *t)
{
    if (t->parent->routine == 0) {
        t->routine = 0;
        return;
    }
    t->u.at[0] = t->from[0] + t->by[0];
    t->u.at[1] = t->from[1] + t->by[1];
    t->u.at[2] = t->from[2] + t->by[2];
    push_matrix();
    translate_top(t->u.at);
    draw_0601D4E8(&ram_060456BC[(signed char)t->now], 4096, 136, ram_06045734[t->now], 0);
    pop_matrix();
    if (++t->now >= 12U) t->routine = 0;
}

void step_0601B5A0(Burst *t)
{
    if (t->parent->routine == 0) {
        t->routine = 0;
        return;
    }
    t->u.at[0] = t->from[0] + t->by[0];
    t->u.at[1] = t->from[1] + t->by[1];
    t->u.at[2] = t->from[2] + t->by[2];
    push_matrix();
    translate_top(t->u.at);
    draw_0601D4E8(&ram_0604574C[(signed char)t->now], 4096, 136, ram_060457C4[t->now], 0);
    pop_matrix();
    if (++t->now >= 12U) t->routine = 0;
}

void step_0601B678(Burst *t)
{
    Burst *b;
    long *from = t->place;

    switch (t->step) {
    case 0:
        b = (Burst *)add_task(t, step_0601B5A0);
        b->from = from;
        b->by[2] = 128;
        t->step++;
        break;
    case 1:
        b = (Burst *)add_task(t, step_0601B4C8);
        b->from = from;
        b->by[0] = -768;
        b->by[1] = 640;
        t->step++;
        break;
    case 2:
        b = (Burst *)add_task(t, step_0601B3F0);
        b->from = from;
        b->by[0] = 563;
        b->by[1] = -614;
        t->u.left = 12;
        t->step++;
        break;
    case 3:
        if (--t->u.left <= 0) t->routine = 0;
        break;
    }
}

/* four parts where it was, and it is gone */
void break_0601B748(Falling *t)
{
    Falling *p;
    short i;
    Motion *m = &t->motion;

    i = 0;
    do {
        p = (Falling *)add_task(t, step_0601B7A0);
        p->motion.at[0] = m->at[0];
        p->motion.at[1] = m->at[1];
        p->motion.at[2] = m->at[2];
        p->piece = &ram_06045AD4[i];
        i++;
    } while (i < 4);
    t->routine = 0;
}

void step_0601B7A0(Falling *t)
{
    Motion *m = &t->motion;

    switch (t->step) {
    case 0:
        m->speed[0] = t->piece->by[0] + t->parent->motion.speed[0];
        m->speed[1] = t->piece->by[1] + t->parent->motion.speed[1];
        m->speed[2] = t->piece->by[2] + t->parent->motion.speed[2];
        m->pull[0] = 0;
        m->pull[1] = -125;
        m->pull[2] = 0;
        t->step++;
    case 1:
        if (m->at[1] <= 0) t->routine = 0;
        m->speed[0] += m->pull[0];
        m->speed[1] += m->pull[1];
        m->speed[2] += m->pull[2];
        m->at[0] += m->speed[0];
        m->at[1] += m->speed[1];
        m->at[2] += m->speed[2];
        t->angle[2] += 273;
        push_matrix();
        translate_top(m->at);
        rotate_top_z(t->angle[2]);
        share_06023208(t->piece->shape);
        pop_matrix();
        break;
    }
}

void step_0601BCC8(Showing *t)
{
    Film *film = t->film;

    switch (t->step) {
    case 0:
        t->now = 0;
        t->step++;
    case 1:
        t->at[0] += ram_0607CF48.speed[0];
        t->at[1] += ram_0607CF48.speed[1];
        t->at[2] += ram_0607CF48.speed[2];
        push_matrix();
        translate_top(t->at);
        draw_0601D788(&film->pictures[t->now], 4096, film->modes[t->now], film->colours[t->now], 0);
        pop_matrix();
        if (++t->now >= film->count) t->routine = 0;
        break;
    }
}
