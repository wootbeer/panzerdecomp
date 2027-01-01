/* 060A0480: what stands along the way: drawn until it is behind; and a model that is hit or has been there long enough, and falls to bits. */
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
typedef struct { char unknown_00[24]; long depth, width; void *shape; } Shape;
typedef struct {
    long at[3];
    short angle[3];                     /* 0C */
    Shape **shapes;                     /* 14: the nearer the finer */
    long last;                          /* 18: the part of the way where it goes, 0: a while from now */
} Spot;
typedef struct {
    TASK
    Spot *place;                       /* 14 */
    Shape **shapes;                     /* 18 */
    short last;                         /* 1C */
} Prop;
typedef struct { short number; } Way;
extern Way ram_0607CF48;
typedef struct { long *x, *y, *z; short *turn_x, *turn_y, *turn_z; } Path;  /* 0: it stays where the model has it */
typedef struct {                        /* a model's corners and faces */
    void *unknown_00;
    short (*points)[3];                 /* 04 */
    unsigned short count, unknown_0a;
    short (*faces)[4];                  /* 0C */
} Mesh;
typedef struct {
    long unknown_00, at[3];             /* 04 */
    short angle[3], unknown_16;         /* 10 */
    long width, depth;                  /* 18 */
    void *shape;                        /* 20 */
} Model;
typedef struct {                        /* where it stands, and how it looks from near and far */
    long at[3];
    short angle[3], unknown_12;         /* 0C */
    Model **models;                     /* 14 */
    long at_2[3];                       /* 18 */
    short angle_2[3], unknown_2a;       /* 24 */
    Model **shades;                     /* 2C */
    Model *whole;                       /* 30: its four corners are what can be hit */
    Path *paths;                        /* 34: of the models, unused, of the shades */
    long unknown_38;
    short time;                         /* 3C: -1: for good */
} Stand;
typedef struct {
    TASK
    Stand *stand;                       /* 14 */
    Body body;                          /* 18 */
    long now;                           /* 98 */
    short wait, until;                  /* 9C */
} Crumbling;
extern long ram_06049F34[], ram_060C9AC4[];
extern long ram_0607FCE0[12];
extern TaskRoutine ram_060C9AF4[8], ram_060C9B14[8];
void translate_top_by(long x, long y, long z);
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void rotate_top_x(short a);
void rotate_top_y(short a);
void rotate_top_z(short a);
void rotate_top_zyx(short *angle);
void transform_0601F224(long *v, long *to, long *m);
void add_to_layer(Body *b, long *at);
void set_box(Body *b, Vector from, Vector to, long width);
void crumble_060A07E4(Crumbling *t, Stand *c, Model *m);
void draw_060A0A72(Crumbling *t, Stand *c);
int draw_060A0B62(Crumbling *t, Stand *c, Model *m);
void draw_060A0E16(Crumbling *t, Stand *c, Model *m);

void step_060A0480(Prop *t)
{
    Spot *p = t->place;
    Shape *shape;
    long seen[3];
    int i;

    switch (t->step) {
    case 0:
        t->shapes = p->shapes;
        if (p->last) t->last = p->last;
        else t->last = ram_0607CF48.number + 14;
        t->step++;
    case 1:
        if (ram_0607CF48.number >= t->last || ram_06049F34[0]) {
            t->routine = 0;
            return;
        }
        push_matrix();
        translate_top(p->at);
        {
            Matrix *m = top_matrix;

            seen[0] = (*m)[9];
            seen[1] = (*m)[10];
            seen[2] = (*m)[11];
        }
        for (i = 0; seen[2] > ram_060C9AC4[i]; i++) ;
        if (shape = t->shapes[i]) {
            rotate_top_xyz(p->angle);
            if (is_in_view(shape->width, shape->depth)) share_06023208(shape->shape);
        }
        pop_matrix();
        break;
    }
}

void step_060A057E(Prop *t)
{
    Spot *p = t->place;
    Shape *shape;
    long seen[3];
    int i;

    switch (t->step) {
    case 0:
        t->shapes = p->shapes;
        if (p->last) t->last = p->last;
        else t->last = ram_0607CF48.number + 12;
        t->step++;
    case 1:
        if (ram_0607CF48.number >= t->last || ram_06049F34[0]) {
            t->routine = 0;
            return;
        }
        push_matrix();
        translate_top(p->at);
        {
            Matrix *m = top_matrix;

            seen[0] = (*m)[9];
            seen[1] = (*m)[10];
            seen[2] = (*m)[11];
        }
        for (i = 0; seen[2] > ram_060C9AC4[i]; i++) ;
        if (shape = t->shapes[i]) {
            rotate_top_xyz(p->angle);
            if (is_in_view(shape->width, shape->depth)) share_06023388(shape->shape);
        }
        pop_matrix();
        break;
    }
}

/* to where the model is just now */
#define MOVE(t, p, m) \
    if ((p)->x == 0) translate_top_x((m)->at[0]); \
    else translate_top_x((p)->x[(t)->now]); \
    if ((p)->y == 0) translate_top_y((m)->at[1]); \
    else translate_top_y((p)->y[(t)->now]); \
    if ((p)->z == 0) translate_top_z((m)->at[2]); \
    else translate_top_z((p)->z[(t)->now]); \
    if ((p)->turn_z == 0) rotate_top_z((m)->angle[2]); \
    else rotate_top_z((p)->turn_z[(t)->now]); \
    if ((p)->turn_y == 0) rotate_top_y((m)->angle[1]); \
    else rotate_top_y((p)->turn_y[(t)->now]); \
    if ((p)->turn_x == 0) rotate_top_x((m)->angle[0]); \
    else rotate_top_x((p)->turn_x[(t)->now]);
#define SEEN(at) { \
    Matrix *m = top_matrix; \
    (at)[0] = (*m)[9]; \
    (at)[1] = (*m)[10]; \
    (at)[2] = (*m)[11]; }

#pragma inline(translate, translate_middle, can_hit)
static void translate(short *v)
{
    translate_top_by(v[0], v[1], v[2]);
}

static void translate_middle(short *v, short *w)
{
    translate_top_by((v[0] + w[0]) / 2, (v[1] + w[1]) / 2, (v[2] + w[2]) / 2);
}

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
/* where what is halfway between two corners is just now */
#define MIDDLE_AT(a, b, at) { \
    short *c0 = a, *c1 = b; \
    push_matrix(); \
    translate_middle(c0, c1); \
    SEEN(at) \
    pop_matrix(); }

void step_060A066E(Crumbling *t)
{
    Stand *c = t->stand;

    switch (t->step) {
    case 0:
        t->until = ram_0607CF48.number + 12;
        if (c->time == -1) t->wait = 0x7fff;
        else t->wait = c->time;
        t->body.place.group = 5;
        add_child(0, &t->body);
        t->step++;
    case 1:
        if (t->body.is_hit) t->step++;
        else if (--t->wait <= 0) t->step++;
        break;
    case 2:
        PLAY(27, 80)
        t->is_over = 1;
        t->step++;
    case 3:
        if (++t->now >= 59) t->step++;
        break;
    case 4:
        PLAY(23, 90)
        crumble_060A07E4(t, c, *c->models);
        t->routine = 0;
        return;
    }
    if (ram_0607CF48.number >= t->until) t->routine = 0;
    draw_060A0A72(t, c);
}

/* eight pieces along each of two sides of what can be hit */
void crumble_060A07E4(Crumbling *t, Stand *c, Model *m)
{
    long ends[4][3];
    long at[3];
    Path *p = c->paths;
    Mesh *mesh = (Mesh *)c->whole->shape;
    short *face = mesh->faces[0];
    long x, z, dx, dz;
    long (*e)[3];
    int i;
    Puff *f;

    push_matrix();
    translate_top(c->at);
    rotate_top_zyx(c->angle);
    push_matrix();
    MOVE(t, p, m)
    i = 0;
    for (e = ends; e < &ends[4]; e++) {
        short *c0 = mesh->points[face[i++]];

        push_matrix();
        translate(c0);
        SEEN(at)
        transform_0601F224(at, *e, ram_0607FCE0);
        pop_matrix();
    }
    pop_matrix();
    pop_matrix();
    dx = (ends[1][0] - ends[2][0]) / 8;
    dz = (ends[1][2] - ends[2][2]) / 8;
    x = ends[2][0];
    z = ends[2][2];
    i = 8;
    while (i--) {
        f = (Puff *)add_task(t, ram_060C9AF4[i]);
        f->at[0] = x;
        f->at[1] = 0;
        f->at[2] = z;
        x += dx;
        z += dz;
    }
    dx = (ends[3][0] - ends[0][0]) / 8;
    dz = (ends[3][2] - ends[0][2]) / 8;
    x = ends[0][0];
    z = ends[0][2];
    i = 8;
    while (i--) {
        f = (Puff *)add_task(t, ram_060C9B14[i]);
        f->at[0] = x;
        f->at[1] = 0;
        f->at[2] = z;
        x += dx;
        z += dz;
    }
}

void draw_060A0A72(Crumbling *t, Stand *c)
{
    long seen[3];
    int i, shown = 0;

    push_matrix();
    translate_top(c->at);
    rotate_top_zyx(c->angle);
    SEEN(seen)
    for (i = 0; seen[2] > ram_060C9AC4[i]; i++) ;
    if (c->models[i]) shown = draw_060A0B62(t, c, c->models[i]);
    pop_matrix();
    if (shown && c->shades && c->shades[i]) {
        push_matrix();
        translate_top(c->at_2);
        rotate_top_zyx(c->angle_2);
        draw_060A0E16(t, c, c->shades[i]);
        pop_matrix();
    }
}

/* draws it, and sets what can be hit; gives back whether it was in view */
int draw_060A0B62(Crumbling *t, Stand *c, Model *m)
{
    long from[3], to[3];
    int shown = 0;
    Path *p;

    push_matrix();
    p = c->paths;
    MOVE(t, p, m)
    if (is_in_view(m->depth, m->width)) {
        share_06023208(m->shape);
        shown = 1;
    }
    t->body.is_hit = 0;
    if (shown) {
        Mesh *mesh = (Mesh *)c->whole->shape;
        short *face = mesh->faces[0];

        MIDDLE_AT(mesh->points[face[0]], mesh->points[face[1]], from)
        MIDDLE_AT(mesh->points[face[2]], mesh->points[face[3]], to)
        add_to_layer(&t->body, from);
        can_hit(&t->body, 1, 10, 0);
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_box(&t->body, from, to, 1280);
    }
    pop_matrix();
    return shown;
}

void draw_060A0E16(Crumbling *t, Stand *c, Model *m)
{
    Path *p = &c->paths[2];

    push_matrix();
    MOVE(t, p, m)
    share_06023208(m->shape);
    pop_matrix();
}
