/* 06011CD0, 06015AC8, 0601CF54: small tasks: moving pictures that go by themselves. */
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

typedef struct { short x0, y0, x1, y1, x2, y2, x3, y3; } Corners;
extern Moment ram_060401F8[], ram_060403D8[][8];
extern unsigned long ram_0604AF20[];
extern char ram_06045B14[];
typedef struct { char c[10]; } Ten;
extern Ten ram_06045B24[], ram_06045B56[], ram_06045B92[];
extern long text_x, text_y;

#define BYTES(t) ((char *)(t))
#define SHORT(t, n) (*(short *)(BYTES(t) + (n)))
#define LONG(t, n) (*(long *)(BYTES(t) + (n)))

Task *add_task(Task *parent, TaskRoutine routine);
int next_picture(Moving *m);
void draw_moving_at(Moving *m, long *at);
void draw_moving_nearer(Moving *m, long depth);
void ram_06011A12(Task *t);
void run_06015C98();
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

typedef struct { long x, y, z; } Place;
extern Moment ram_0603F8E4[];
extern char ram_0603F924[];             /* Places: 18 times ten */
#define PLACE(way, n) ((Place *)(ram_0603F924 + (short)((way) * 120) + (char)((char)(n) * 12)))
typedef struct {
    void (*routine)();
    long unknown_04[2];
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    long at[3];                         /* 14 */
    char unknown_20[44];
    Moving moving;                      /* 4C */
    char unknown_60[12];
    short now, unknown_6e, way;         /* 6C */
} Along;
extern long ram_0607FBF0[];
void transform_0601F224(long *v, long *to, long *m);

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

/* 06011B68: a puff that goes along one of 18 ways of ten places */
void step_06011B68(Along *t)
{
    Moving *m = &t->moving;
    long *at = t->at;
    Moment *p;
    Place from;

    switch (t->step) {
    case 0:
        p = ram_0603F8E4;
        m->moments = p;
        m->count = 8;
        m->left = p->time;
        m->now = 0;
        m->mode = 139;
        m->colour = 0xf17c;
        m->unknown_01 = 0;
        SHORT(t, 108) = 0;
        t->way %= 18;
        t->step++;
    case 1:
        from.x = PLACE(t->way, SHORT(t, 108))->x;
        from.y = PLACE(t->way, SHORT(t, 108))->y;
        from.z = PLACE(t->way, SHORT(t, 108))->z;
        SHORT(t, 108)++;
        transform_0601F224(&from.x, at, ram_0607FBF0);
        push_matrix();
        translate_top(at);
        draw_moving_nearer(m, 0);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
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
        draw_moving_at(m, &LONG(t->parent, 120));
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
    draw_moving_at(&m, &LONG(t, 120));
}

Task *add_06015C7C(Task *parent, long n)
{
    Task *t = add_task(parent, run_06015C98);

    LONG(t, 20) = n;
    return t;
}

/* 06015C98: goes through a list of routines, each called for so many pictures, or until it changes the place itself */
typedef struct {
    short flags;                        /* 1: several routines; 2: the list goes on at another place */
    short count;                        /* 0: at once; -1: for ever; or where it goes on */
    void (**routine)();
} Part;

typedef struct {
    short unknown_00, now, kind;
    short unknown_06;
    Part *parts;                        /* 08 */
    long *at;                           /* 0C */
    long unknown_10;
} Script;

typedef struct {
    short flags, kind, all, pictures, now, unknown_0a;
    Part *parts;                        /* 0C */
} Run;

typedef struct {
    void (*routine)(Task *t);
    long unknown_04[2];
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    Script *script;                     /* 14 */
    Run run;                            /* 18 */
    char unknown_28[6];
    short turn_x, turn_y, turn_z;       /* 2E */
    long at[3];                         /* 34 */
    long unknown_40[12];
    long unknown_70;                    /* 70 */
    long unknown_74[48];
    long unknown_134;                   /* 134 */
} Runner;

void run_06015C98(Runner *t)
{
    Run *r = &t->run;
    Script *s;
    Part *p;
    void (**f)(Runner *t);

    r->all++;
    t->run.flags &= ~1;
    switch (t->step) {
    case 0:
        s = t->script;
        if (s != 0) {
            r->kind = s->kind;
            r->now = s->now;
            r->parts = s->parts;
            if (s->at != 0) {
                t->turn_x = 0;
                t->turn_y = 0;
                t->turn_z = 0;
                t->at[0] = s->at[0];
                t->at[1] = s->at[1];
                t->at[2] = s->at[2];
            }
            t->unknown_70 = s->unknown_10;
        }
        t->unknown_134 = 0x271000;
        t->step++;
    case 1:
again:
        p = &r->parts[r->now];
        if (p->flags & 2) {
            r->now = p->count;
            r->pictures = 0;
            goto again;
        }
        if (!(p->flags & 1 ? 1 : 0)) {
            ((void (*)(Runner *))p->routine)(t);
            if (t->routine == 0) return;
        } else {
            f = p->routine;
            do {
                (*f)(t);
                if (t->routine == 0) return;
                f++;
            } while (*f != 0);
        }
        if (p->count == 0) {
            r->now++;
            goto again;
        }
        if (p->count == -1) r->pictures++;
        else if (++r->pictures >= p->count) {
            r->now++;
            r->pictures = 0;
        }
    }
}

void step_0601CF54(Task *t)
{
    switch (t->step) {
    case 0:
        ram_0604AF20[0] = 0;
        t->step++;
    case 1:
        if (ram_0604AF20[0] >= 1023) {
            text_x = 15;
            text_y = 20;
            print_060274F4(ram_06045B14);
        }
    }
}

long count_0601CFB4(long n)
{
    long first = ram_0604AF20[0] + 1;

    ram_0604AF20[0] += n;
    if (ram_0604AF20[0] >= 1023) {
        text_x = 15;
        text_y = 20;
        print_060274F4(ram_06045B14);
    }
    return first;
}

