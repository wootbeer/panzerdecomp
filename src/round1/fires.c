/* 060A1668: guns and splashes that go by a list, and what flies along a path in three parts. */
#include "collide.h"
#include "task.h"
#define TASK \
    TaskRoutine routine; \
    Task *next; \
    void *memory; \
    char is_over, step, unknown_0e[2]; \
    Task *parent;
typedef struct { TASK long at[3]; } Puff;  /* 14 */
typedef struct {                        /* a shot */
    TASK
    void *kind;                         /* 14 */
    char unknown_18[4];
    long at[3], by[3];                  /* 1C, 28 */
    char unknown_34[48];
    long speed;                         /* 64 */
} Shot;
typedef struct { short what; char side, volume; } Sound;
extern Sound sounds[32];        /* waiting to be played; what -1: no more */
extern short last_sound, first_sound;
#define PLAY(n, loud) { \
    Sound *s = &sounds[last_sound++]; \
    s->what = n; \
    s->side = 0; \
    s->volume = loud; \
    sounds[last_sound].what = -1; \
}
typedef long Matrix[12];
extern Matrix *top_matrix;
Task *add_task(void *parent, void *routine);
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *at);
void rotate_top_xyz(short *angle);
int is_in_view(long width, long depth);
int share_06023208(void *shape);
int share_06023388(void *shape);
typedef struct {
    TASK
    char unknown_14[84];
    long at[3];                         /* 68 */
} Flash;
typedef struct { char unknown_00[64]; long at[3]; } Gun;
typedef struct { long after, x, z; short what, unknown_0e; } Fire;
typedef struct { long after, x, z; } Splash;
typedef struct {                        /* goes through a list */
    TASK
    long unknown_14;
    Fire *next_one;                     /* 18 */
    short wait, left;                   /* 1C */
} Firing;
typedef struct {
    TASK
    long unknown_14;
    Splash *next_one;                   /* 18 */
    short wait, left;                   /* 1C */
} Splashing;
typedef struct {
    TASK
    long at[3], high;                   /* 14, 20 */
    char unknown_24[12];
    short what, sound;                  /* 30: what is heard, -1: nothing */
} Barrel;
typedef struct {
    long after;
    void *routine;
    long size, at[3];                   /* 08, 0C */
    short angle[3], unknown_1e;         /* 18 */
} Coming;
typedef struct {
    TASK
    Coming *list, *next_one;            /* 14 */
    long size, at[3];                   /* 1C, 20 */
    short angle[3];                     /* 2C */
    short wait, left, now;              /* 32, 34, 36 */
} Flying;
typedef struct { long *x, *y, *z; short *turn_x, *turn_y, *turn_z; } Path;
typedef struct { Path a, b, c; } Paths;  /* of the three parts */
typedef struct { TASK char unknown_14[4]; long left; } Waiting;
extern long ram_06049F28[];
extern Fire ram_060C9EF4[], ram_060CA46C[];
extern Splash ram_060CA0AC[];
extern long ram_060CAD2C[3];
extern char ram_060CA07C[];
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void rotate_top_x(int a);
void rotate_top_y(int a);
void rotate_top_z(int a);
void scale_top_x(long s);
void scale_top_y(long s);
void scale_top_z(long s);
void step_0601D070(Task *t);
void step_0601B890(Task *t);
void step_0609D6A4(Task *t);
void step_060A1914(Task *t);
void step_060A7F10(Task *t);
void add_060A340A(Waiting *t);
void step_060A1D54(Barrel *t);
void fire_060A18E4(Firing *t);
void shoot_060A1AD8(Barrel *t, long *by);
void splash_060A203A(Flying *t, Path *p);
void draw_060A2094(Flying *t, Path *p);
void draw_060A215C(Flying *t, Path *p);
void draw_060A2224(Flying *t, Path *p);

void flash_060A1668(Task *t, Gun *g)
{
    Flash *f = (Flash *)add_task(t, step_0601D070);
    long *at = g->at;

    f->at[0] = at[0];
    f->at[1] = at[1];
    f->at[2] = at[2] + -2560;
    PLAY(25, 80)
}

void end_060A16E4(Task *t)
{
    ram_06049F28[0] = 1;
    t->routine = 0;
}

/* nine shots, one after the other. */
void step_060A1852(Firing *t)
{
    switch (t->step) {
    case 0:
        t->left = 9;
        t->wait = (t->next_one = ram_060C9EF4)->after;
        t->step++;
    case 1:
        while (t->wait <= 0) {
            fire_060A18E4(t);
            if (--t->left <= 0) {
                t->step++;
                break;
            }
            t->next_one++;
            t->wait = t->next_one->after;
        }
        t->wait--;
        break;
    case 2:
        t->routine = 0;
        break;
    }
}

void fire_060A18E4(Firing *t)
{
    Fire *f = t->next_one;
    Barrel *b = (Barrel *)add_task(t, step_060A1914);

    b->at[0] = f->x;
    b->at[1] = 0;
    b->at[2] = f->z;
    b->high = 10240;
    b->what = 0;
    b->sound = f->what;
}

void shoot_060A1AD8(Barrel *t, long *by)
{
    Shot *s;

    if (t->sound >= 0) PLAY(t->sound, 127)
    s = (Shot *)add_task(t, step_0601B890);
    s->kind = ram_060CA07C;
    s->at[0] = t->at[0];
    s->at[1] = t->at[1] + t->high;
    s->at[2] = t->at[2];
    s->by[0] = by[0];
    s->by[1] = by[1];
    s->by[2] = by[2];
}

/* a shot that reaches the water */
int splash_060A1B46(Shot *t)
{
    Puff *p;

    if (t->at[1] < 0) {
        p = (Puff *)add_task(t, step_0609D6A4);
        p->at[0] = t->at[0];
        p->at[1] = t->at[1];
        p->at[2] = t->at[2];
        PLAY(24, 90)
        return 1;
    }
    return 0;
}

void step_060A1BB8(Splashing *t)
{
    Puff *p;

    switch (t->step) {
    case 0:
        t->left = 80;
        t->wait = (t->next_one = ram_060CA0AC)->after;
        t->step++;
    case 1:
        while (t->wait <= 0) {
            p = (Puff *)add_task(t, step_0609D6A4);
            p->at[0] = t->next_one->x;
            p->at[1] = 0;
            p->at[2] = t->next_one->z;
            if (--t->left <= 0) {
                t->step++;
                break;
            }
            t->next_one++;
            t->wait = t->next_one->after;
        }
        t->wait--;
        break;
    case 2:
        t->routine = 0;
        break;
    }
}

void step_060A1C68(Firing *t)
{
    Fire *f;
    Barrel *b;

    switch (t->step) {
    case 0:
        t->left = 140;
        t->wait = (t->next_one = ram_060CA46C)->after;
        t->step++;
    case 1:
        while (t->wait <= 0) {
            f = t->next_one;
            b = (Barrel *)add_task(t, step_060A1D54);
            b->at[0] = f->x;
            b->at[1] = 0xc800;
            b->at[2] = f->z;
            b->sound = f->what;
            if (--t->left <= 0) {
                t->step++;
                break;
            }
            t->next_one++;
            t->wait = t->next_one->after;
        }
        t->wait--;
        break;
    case 2:
        t->wait = 40;
        t->step++;
    case 3:
        if (--t->wait <= 0) {
            add_task(t, step_060A7F10);
            t->routine = 0;
        }
    }
}

void step_060A1D54(Barrel *t)
{
    shoot_060A1AD8(t, ram_060CAD2C);
    t->routine = 0;
}

/* starts what a list says, each at its place */
void step_060A1D6A(Flying *t)
{
    Coming *c;
    Flying *f;

    switch (t->step) {
    case 0:
        t->next_one = t->list;
        t->step++;
    case 1:
        while (t->wait <= 0) {
            c = t->next_one;
            f = (Flying *)add_task(t, c->routine);
            f->at[0] = t->at[0] + c->at[0];
            f->at[1] = t->at[1] + c->at[1];
            f->at[2] = t->at[2] + c->at[2];
            f->angle[0] = c->angle[0];
            f->angle[1] = c->angle[1];
            f->angle[2] = c->angle[2];
            f->size = c->size;
            if (--t->left <= 0) {
                t->step++;
                break;
            }
            t->next_one++;
            t->wait = t->next_one->after;
        }
        t->wait--;
        break;
    case 2:
        t->routine = 0;
        break;
    }
}

void step_060A1E2E(Flying *t)
{
    Paths *p;

    push_matrix();
    translate_top(t->at);
    rotate_top_xyz(t->angle);
    p = (Paths *)0x28d4a0;
    switch (t->step) {
    case 0:
        draw_060A2094(t, &p->a);
        draw_060A215C(t, &p->b);
        draw_060A2224(t, &p->c);
        if (t->now >= 19) {
            splash_060A203A(t, &p->a);
            t->step++;
        }
        break;
    case 1:
        draw_060A215C(t, &p->b);
        draw_060A2224(t, &p->c);
        if (t->now >= 23) {
            splash_060A203A(t, &p->b);
            t->step++;
        }
        break;
    case 2:
        draw_060A2224(t, &p->c);
        if (t->now >= 38) {
            splash_060A203A(t, &p->c);
            t->routine = 0;
        }
        break;
    }
    pop_matrix();
    t->now++;
}

void step_060A1F02(Flying *t)
{
    Paths *p;

    push_matrix();
    translate_top(t->at);
    rotate_top_xyz(t->angle);
    p = (Paths *)0x28d990;
    switch (t->step) {
    case 0:
        draw_060A2094(t, &p->a);
        draw_060A215C(t, &p->b);
        if (t->now >= 19) {
            splash_060A203A(t, &p->b);
            t->step++;
        }
        break;
    case 1:
        draw_060A2094(t, &p->a);
        if (t->now >= 31) {
            splash_060A203A(t, &p->a);
            t->routine = 0;
        }
        break;
    }
    pop_matrix();
    t->now++;
}

void step_060A1F9E(Flying *t)
{
    Paths *p;

    push_matrix();
    translate_top(t->at);
    rotate_top_xyz(t->angle);
    p = (Paths *)0x28de68;
    switch (t->step) {
    case 0:
        draw_060A2094(t, &p->a);
        draw_060A2224(t, &p->b);
        if (t->now >= 25) {
            splash_060A203A(t, &p->b);
            t->step++;
        }
        break;
    case 1:
        draw_060A2094(t, &p->a);
        if (t->now >= 33) {
            splash_060A203A(t, &p->a);
            t->routine = 0;
        }
        break;
    }
    pop_matrix();
    t->now++;
}

void splash_060A203A(Flying *t, Path *p)
{
    Puff *f = (Puff *)add_task(t, step_0609D6A4);

    f->at[0] = t->at[0] + p->x[t->now];
    f->at[1] = t->at[1] + p->y[t->now];
    f->at[2] = t->at[2] + p->z[t->now];
}

void draw_060A2094(Flying *t, Path *p)
{
    push_matrix();
    translate_top_x(p->x[t->now]);
    translate_top_y(p->y[t->now]);
    translate_top_z(p->z[t->now]);
    rotate_top_z(p->turn_z[t->now]);
    rotate_top_y(p->turn_y[t->now]);
    rotate_top_x(p->turn_x[t->now]);
    scale_top_x(t->size);
    scale_top_y(t->size);
    scale_top_z(t->size);
    share_06023388((void *)0x2d6ea8);
    pop_matrix();
}

void draw_060A215C(Flying *t, Path *p)
{
    push_matrix();
    translate_top_x(p->x[t->now]);
    translate_top_y(p->y[t->now]);
    translate_top_z(p->z[t->now]);
    rotate_top_z(p->turn_z[t->now]);
    rotate_top_y(p->turn_y[t->now]);
    rotate_top_x(p->turn_x[t->now]);
    scale_top_x(t->size);
    scale_top_y(t->size);
    scale_top_z(t->size);
    share_06023388((void *)0x2d6fe0);
    pop_matrix();
}

void draw_060A2224(Flying *t, Path *p)
{
    push_matrix();
    translate_top_x(p->x[t->now]);
    translate_top_y(p->y[t->now]);
    translate_top_z(p->z[t->now]);
    rotate_top_z(p->turn_z[t->now]);
    rotate_top_y(p->turn_y[t->now]);
    rotate_top_x(p->turn_x[t->now]);
    scale_top_x(t->size);
    scale_top_y(t->size);
    scale_top_z(t->size);
    share_06023388((void *)0x2d7118);
    pop_matrix();
}

void step_060A22EC(Waiting *t)
{
    switch (t->step) {
    case 0:
        add_060A340A(t);
        t->step++;
    case 1:
        break;
    case 2:
        t->left = 240;
        t->step++;
    case 3:
        if (--t->left <= 0) t->routine = 0;
        break;
    }
}
