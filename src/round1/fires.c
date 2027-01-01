/* 060A0F26: models whose every face can be hit; guns and splashes that go by a list, and what flies along a path in three parts. */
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
#define PLAY(n, loud) if (1) { \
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
typedef struct {                        /* a model's corners and faces */
    void *unknown_00;
    short (*points)[3];                 /* 04 */
    unsigned short count, unknown_0a;
    short (*faces)[4];                  /* 0C */
} Mesh;
typedef struct { long at[3]; short angle[3], unknown_12; Mesh *mesh; } Part;
typedef struct { Part **parts; short time; } Shell;     /* 0: the last */
typedef struct {                        /* a body for each face */
    TASK
    Shell *shell;                       /* 14 */
    Body *bodies[64];                   /* 18 */
    long before;                        /* 118 */
    short wait, count, left, parts;     /* 11C */
} Hull;
typedef struct { char unknown_00[72]; short flags, life; long unknown_4c, place[3]; } Way;
extern Way ram_0607CF48;
extern long ram_0607CF4C, ram_060C9B34[], ram_060C9D14[];
typedef struct { long a, b, c, unknown_0c, d, e; } Going;
extern Going ram_06049F20;
extern long ram_06049F34[];
extern Coming ram_060C9FAC[], ram_060CA00C[], ram_060CA02C[];
extern void *ram_060C9F84[];
extern long ram_060CA04C[3], ram_060CA058[3], ram_060CA064[3], ram_060CA070[3];
void draw_0602374C(void *shape, long **move, short now, long *parts, long *places, long *depths);
void rotate_top_zyx(short *angle);
void translate_top_by(long x, long y, long z);
void add_to_layer(Body *b, long *at);
void set_box(Body *b, Vector from, Vector to, long width);
void set_triangle(Body *b, Vector p0, Vector p1, Vector p2);
void flash_060A1668(Task *t, Gun *g);
void triangles_060A12D2(Hull *t, Mesh *m);
void boxes_060A148C(Hull *t, Mesh *m);
void step_060A1852(Firing *t);
void step_060A1BB8(Splashing *t);
void step_060A1C68(Firing *t);
void step_060A1D6A(Flying *t);
typedef struct { TASK char unknown_14[16]; long left; } Ending;  /* 24 */
extern long ram_06049F28[];
extern Fire ram_060C9EF4[], ram_060CA46C[];
extern Splash ram_060CA0AC[];
extern long ram_060CAD2C[3];
extern char ram_060CA07C[];
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void rotate_top_x(short a);
void rotate_top_y(short a);
void rotate_top_z(short a);
void scale_top_x(long s);
void scale_top_y(long s);
void scale_top_z(long s);
void step_0601D070(Task *t);
void step_0601B890(Task *t);
void step_0609D6A4(Task *t);
void step_060A1914(Barrel *t);
void step_060A7F10(Task *t);
void add_060A340A(Waiting *t);
void step_060A1D54(Barrel *t);
void fire_060A18E4(Firing *t);
void shoot_060A1AD8(Barrel *t, long *by);
void splash_060A203A(Flying *t, Path *p);
void draw_060A2094(Flying *t, Path *p);
void draw_060A215C(Flying *t, Path *p);
void draw_060A2224(Flying *t, Path *p);

/* what is made of triangles: of each four corners the first two and the last */
void step_060A0F26(Hull *t)
{
    Shell *s = t->shell;
    int i, n;

    switch (t->step) {
    case 0:
        t->before = ram_0607CF4C;
        t->wait = s->time;
        for (i = 0; s->parts[i]; i++) {
            t->parts++;
            n = s->parts[i]->mesh->count;
            if ((t->count += n) >= 64) {
                t->count -= n;
                t->parts--;
                break;
            }
        }
        new_bodies(t->count, t->bodies);
        i = t->count;
        while (--i >= 0) {
            t->bodies[i]->place.group = 5;
            add_child(0, t->bodies[i]);
        }
        t->step++;
    case 1:
        if (t->before > ram_0607CF4C) {
            if (--t->wait <= 0) {
                free_bodies_of(t->count, t->bodies);
                t->routine = 0;
            }
        }
        t->before = ram_0607CF4C;
        i = t->count;
        while (--i >= 0) {
            if (t->bodies[i]->is_hit) {
                flash_060A1668((Task *)t, (Gun *)t->bodies[i]);
                t->bodies[i]->is_hit = 0;
            }
        }
        n = t->parts;
        t->left = t->count;
        while (--n >= 0) {
            push_matrix();
            translate_top(s->parts[n]->at);
            rotate_top_zyx(s->parts[n]->angle);
            triangles_060A12D2(t, s->parts[n]->mesh);
            pop_matrix();
        }
        break;
    }
}

/* the same with boxes, across each face */
void step_060A1106(Hull *t)
{
    Shell *s = t->shell;
    int i, n;

    switch (t->step) {
    case 0:
        t->before = ram_0607CF4C;
        t->wait = s->time;
        for (i = 0; s->parts[i]; i++) {
            t->parts++;
            n = s->parts[i]->mesh->count;
            if ((t->count += n) >= 64) {
                t->count -= n;
                t->parts--;
                break;
            }
        }
        new_bodies(t->count, t->bodies);
        i = t->count;
        while (--i >= 0) {
            t->bodies[i]->place.group = 5;
            add_child(0, t->bodies[i]);
        }
        t->step++;
    case 1:
        if (t->before > ram_0607CF4C) {
            if (--t->wait <= 0) {
                free_bodies_of(t->count, t->bodies);
                t->routine = 0;
            }
        }
        t->before = ram_0607CF4C;
        i = t->count;
        while (--i >= 0) {
            if (t->bodies[i]->is_hit) {
                flash_060A1668((Task *)t, (Gun *)t->bodies[i]);
                t->bodies[i]->is_hit = 0;
            }
        }
        n = t->parts;
        t->left = t->count;
        while (--n >= 0) {
            push_matrix();
            translate_top(s->parts[n]->at);
            rotate_top_zyx(s->parts[n]->angle);
            boxes_060A148C(t, s->parts[n]->mesh);
            pop_matrix();
        }
        break;
    }
}

#define SEEN(at) { \
    Matrix *m = top_matrix; \
    (at)[0] = (*m)[9]; \
    (at)[1] = (*m)[10]; \
    (at)[2] = (*m)[11]; }
/* where a corner is just now */
#pragma inline(translate, translate_middle, can_hit)
static void translate(short *v)
{
    translate_top_by(v[0], v[1], v[2]);
}
#define POINT_AT(a, at) { \
    short *c0 = a; \
    push_matrix(); \
    translate(c0); \
    SEEN(at) \
    pop_matrix(); }
/* and what is halfway between two */
static void translate_middle(short *v, short *w)
{
    translate_top_by((v[0] + w[0]) / 2, (v[1] + w[1]) / 2, (v[2] + w[2]) / 2);
}
#define MIDDLE_AT(a, b, at) { \
    short *c0 = a, *c1 = b; \
    push_matrix(); \
    translate_middle(c0, c1); \
    SEEN(at) \
    pop_matrix(); }
static void can_hit(Body *b, int how, int power, long *from)
{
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

void triangles_060A12D2(Hull *t, Mesh *m)
{
    long a[3], b[3], c[3];
    int n = m->count;

    while (--n >= 0) {
        short *face = m->faces[n];

        POINT_AT(m->points[face[0]], a)
        POINT_AT(m->points[face[1]], b)
        POINT_AT(m->points[face[3]], c)
        if (--t->left >= 0) {
            Body *x = t->bodies[t->left];

            add_to_layer(x, a);
            can_hit(x, 1, 10, 0);
            x->is_hit = 0;
            x->tests = 1;
            set_triangle(x, a, b, c);
        }
    }
}

void boxes_060A148C(Hull *t, Mesh *m)
{
    long from[3], to[3];
    int n = m->count;

    while (--n >= 0) {
        short *face = m->faces[n];

        MIDDLE_AT(m->points[face[0]], m->points[face[1]], from)
        MIDDLE_AT(m->points[face[2]], m->points[face[3]], to)
        if (--t->left >= 0) {
            Body *x = t->bodies[t->left];

            add_to_layer(x, from);
            can_hit(x, 1, 10, 0);
            x->is_hit = 0;
            x->tests = 1;
            set_box(x, from, to, 1280);
        }
    }
}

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

/* the end of it: shots all round, and the way sways */
void step_060A16F4(Ending *t)
{
    switch (t->step) {
    case 0:
        PLAY(30, 127)
        ram_0607CF48.flags |= 8;
        ram_0607CF48.place[2] = 0;
        ram_0607CF48.flags |= 4;
        ram_0607CF48.unknown_4c = 0;
        t->left = 120;
        add_task(t, step_060A1852);
        add_task(t, step_060A1C68);
        t->step++;
    case 1:
        if (--t->left <= 0) t->step++;
        ram_0607CF48.place[0] = ram_060C9B34[t->left];
        ram_0607CF48.place[1] = ram_060C9D14[t->left];
        break;
    case 2:
        ram_0607CF48.place[0] = 0;
        ram_0607CF48.place[1] = 0;
        ram_0607CF48.flags &= -9;
        t->step++;
        break;
    case 3: {
        Going *g = &ram_06049F20;

        if (g->d) {
            ram_0607CF48.flags &= -5;
            g->e = 1;
            {
                Sound *s = &sounds[first_sound--];

                s->what = 30;
                s->side = 2;
                s->volume = 0;
                sounds[first_sound].what = -1;
            }
            add_task(t, step_060A1BB8);
            t->routine = 0;
        }
    }
    }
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

/* a barrel that bursts: four shots, and three lists of splinters */
void step_060A1914(Barrel *t)
{
    Flying *f;

    if (ram_06049F34[0]) {
        t->routine = 0;
        return;
    }
    switch (t->step) {
    case 0:
        shoot_060A1AD8(t, ram_060CA04C);
        shoot_060A1AD8(t, ram_060CA058);
        shoot_060A1AD8(t, ram_060CA064);
        shoot_060A1AD8(t, ram_060CA070);
        f = (Flying *)add_task(t, step_060A1D6A);
        f->list = ram_060C9FAC;
        f->left = 3;
        f->at[0] = t->at[0];
        f->at[2] = t->at[2];
        t->step++;
        break;
    case 1:
        if (t->what == 2) {
            PLAY(29, 127)
            f = (Flying *)add_task(t, step_060A1D6A);
            f->list = ram_060CA00C;
            f->left = 1;
            f->at[0] = t->at[0];
            f->at[2] = t->at[2];
            t->step++;
        }
        break;
    case 2:
        if (t->what == 7) {
            PLAY(29, 127)
            f = (Flying *)add_task(t, step_060A1D6A);
            f->list = ram_060CA02C;
            f->left = 1;
            f->at[0] = t->at[0];
            f->at[2] = t->at[2];
            t->step++;
        }
        break;
    case 3:
        break;
    }
    push_matrix();
    translate_top(t->at);
    {
        long *move = 0;
        long parts = 0, places = 0, depths = 0;

        draw_0602374C(ram_060C9F84[t->what], &move, 0, &parts, &places, &depths);
    }
    pop_matrix();
    if (++t->what >= 10) t->what--;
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
    default:
        break;
    }
}
