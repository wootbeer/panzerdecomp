/* 06011CD0, 06015AC8, 0601CF54, 0601F03E: small tasks: moving pictures that go by themselves. */
#include "task.h"

typedef struct {
    signed char time, unknown_01[7];
} Moment;

typedef struct {
    signed char state, unknown_01, count, left, now, unknown_05;
    unsigned short mode, colour;        /* 06 */
    short unknown_0a;
    Moment *moments;                    /* 0C */
    long unknown_10;
} Moving;

typedef struct {
    Task *task[3];
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    long time;                          /* 14 */
    char unknown_18[52];
    union { Moving moving; long at[3]; } u;     /* 4C */
    long unknown_60[2];
    long to[2];                         /* 68 */
    short count, unknown_72;            /* 70 */
    short now;                          /* 74 */
} Puff;

typedef struct { short a[8]; } Corners;
extern Moment ram_060401F8[], ram_060403D8[][8], ram_06045D34[];
extern unsigned long ram_0604AF20;
extern char ram_06045B14[];
typedef struct { char c[10]; } Ten;
extern Ten ram_06045B24[], ram_06045B56[], ram_06045B92[];
extern long text_x, text_y;
typedef struct { long unknown[5]; } Twenty;
extern Twenty ram_06045E34[40];
extern long ram_0607FBF0[];

#define BYTES(t) ((char *)(t))
#define SHORT(t, n) (*(short *)(BYTES(t) + (n)))
#define LONG(t, n) (*(long *)(BYTES(t) + (n)))

Task *add_task(Task *parent, TaskRoutine routine);
int next_picture(Moving *m);
void draw_06030F18(Moving *m, long *at);
void draw_06030D2C(Moving *m, long depth);
void ram_06011A12(Task *t);
void step_06011CD0(Task *t);
void push_matrix(void);
void pop_matrix(void);
void copy_matrix(long *from, long *to);
void translate(long *v, long *m);
void mul_top(long *m);
void translate_top(long *v);
void draw_0601D4E8(Ten *a, long b, long c, long d, long e);
void draw_0601D114(long *at, Ten *a, long b, long c, long d, long e);
void print_060274F4(char *s, ...);
void add_06015C7C(Task *t, void *a);
void draw_0601B13C(Task *t);

void add_060119F8(Task *parent, short n)
{
    Task *t = add_task(parent, ram_06011A12);

    SHORT(t, 20) = n;
}

void add_06011B4C(Task *parent, int n)
{
    Puff *t = (Puff *)add_task(parent, step_06011CD0);

    t->count = n;
}

void step_06011CD0(Task *t)
{
    Moving *m = &((Puff *)t)->u.moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060401F8;
        m->moments = p;
        m->count = 10;
        m->left = p->time;
        m->now = 0;
        m->mode = 139;
        m->colour = 0xf17c;
        m->unknown_01 = 0;
        t->step++;
    case 1:
        draw_06030F18(m, &LONG(t->parent, 120));
        if (next_picture(m) & 1) t->routine = 0;
    }
}

void draw_06011D48(Task *t, int now, int kind)
{
    long unused[9];
    Moving m;
    Moment *p = ram_060403D8[kind >> 1];

    m.moments = p;
    m.count = 8;
    m.left = p->time;
    m.now = 0;
    m.mode = 136;
    m.colour = 0xf17c;
    m.unknown_01 = 0;
    m.now = now & 7;
    draw_06030F18(&m, &LONG(t, 120));
}

void step_06015AC8(Task *t)
{
    Corners *p = (Corners *)&SHORT(t->parent, 28);
    short *q;

    switch (t->step) {
    case 0:
        LONG(t, 20) = 32;
        t->step++;
    case 1:
        if (LONG(t, 20)-- == 0) t->routine = 0;
        p->a[2] -= 5;
        q = p->a;
        q[4] -= 5;
        q[3] -= 2;
        q[5] += 2;
    }
}

void step_06015B26(Task *t)
{
    Corners *p = (Corners *)&SHORT(t->parent, 28);
    short *q;

    switch (t->step) {
    case 0:
        LONG(t, 20) = 32;
        t->step++;
    case 1:
        if (LONG(t, 20)-- == 0) t->routine = 0;
        p->a[6] += 5;
        q = p->a;
        q[0] += 5;
        q[1] -= 2;
        q[7] += 2;
    }
}

void step_0601CF54(Task *t)
{
    switch (t->step) {
    case 0:
        ram_0604AF20 = 0;
        t->step++;
    case 1:
        if (ram_0604AF20 >= 1023) {
            text_x = 15;
            text_y = 20;
            print_060274F4(ram_06045B14);
        }
    }
}

long count_0601CFB4(long n)
{
    long first = ram_0604AF20 + 1;

    ram_0604AF20 += n;
    if (ram_0604AF20 >= 1023) {
        text_x = 15;
        text_y = 20;
        print_060274F4(ram_06045B14);
    }
    return first;
}

void step_0601CFEE(Puff *t)
{
    push_matrix();
    translate_top(t->u.at);
    draw_0601D4E8(&ram_06045B24[(char)t->now], 4096, 128, 1552, 0);
    pop_matrix();
    if (++t->now >= 5U) t->task[0] = 0;
}

void step_0601D070(Puff *t)
{
    draw_0601D114(t->to, &ram_06045B56[(char)t->now], 4096, 128, 1568, 0);
    if (++t->now >= 6U) t->task[0] = 0;
}

void step_0601D0BA(Puff *t)
{
    draw_0601D114(t->to, &ram_06045B92[(char)t->now], 4096, 128, 1632, 0);
    if (++t->now >= 3U) t->task[0] = 0;
}

void end_0601F03E(Task *t)
{
    t->routine = 0;
}

typedef struct { long *x, *y, *z; } Paths;

typedef struct {
    Task *task;
    char unknown_04[22];
    short unknown_1a;                   /* 1A */
    char unknown_1c[212];
    long at[3];                         /* F0 */
    char unknown_fc[48];
    Paths *paths;                       /* 12C */
    char unknown_130[22];
    short length, now;                  /* 146 */
    char unknown_14a[6];
    Moving moving;                      /* 150 */
} Creature;

void init_0601F05C(Creature *t)
{
    Moment *p = ram_06045D34;

    t->moving.moments = p;
    t->moving.count = 8;
    t->moving.left = p->time;
    t->moving.now = 0;
    t->moving.mode = 136;
    t->moving.colour = 0xf17c;
    t->moving.unknown_01 = 0;
    t->paths = (Paths *)0x236868;
    t->length = 40 - t->unknown_1a;
}

void move_0601F09A(Creature *t)
{
    t->at[0] = t->paths->x[t->now];
    t->at[1] = t->paths->y[t->now];
    t->at[2] = t->paths->z[t->now];
    if (++t->now >= t->length) t->now = t->length;
}

void add_0601F118(Task *t)
{
    Twenty *all = ram_06045E34, *e = all;

    do {
        add_06015C7C(t, e);
        e++;
        add_06015C7C(t, e);
        e++;
    } while (e < all + 40);
}

void draw_0601F14E(Creature *t)
{
    push_matrix();
    translate_top(t->at);
    draw_06030D2C(&t->moving, 0);
    next_picture(&t->moving);
    pop_matrix();
    draw_0601B13C((Task *)t);
}

void draw_0601F1A8(Creature *t)
{
    long m[12];

    copy_matrix(ram_0607FBF0, m);
    translate(t->at, m);
    push_matrix();
    mul_top(m);
    draw_06030D2C(&t->moving, 0);
    next_picture(&t->moving);
    pop_matrix();
    draw_0601B13C((Task *)t);
}
