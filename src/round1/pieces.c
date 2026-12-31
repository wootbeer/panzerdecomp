/* 0609D346: what goes off, and what falls into the water when an enemy of the first episode breaks. */
#include "collide.h"
#include "task.h"
typedef struct { signed char time, unknown_01[7]; } Moment;
typedef struct {
    signed char state, unknown_01, count, left, now, unknown_05;
    unsigned short mode, colour;        /* 06 */
    short unknown_0a;
    Moment *moments;                    /* 0C */
    long unknown_10;
} Moving;
typedef struct {
    long at[3], speed[3], unknown_18[4], pull[3], unknown_34;
} Motion;
#define TASK \
    TaskRoutine routine; \
    Task *next; \
    void *memory; \
    char is_over, step, unknown_0e[2];
typedef struct {                        /* what goes off, or falls */
    TASK
    Task *parent;
    Motion motion;                      /* 14 */
    short angle[3];                     /* 4C */
    short spin[3];                      /* 52 */
    char unknown_58[12];
    void *shape;                        /* 64 */
} Falling;
typedef struct {
    TASK
    Task *parent;
    long at[3];                         /* 14 */
    long speed[3];                      /* 20 */
    char unknown_2c[32];
    Moving moving;                      /* 4C */
} Puff;
typedef struct Gun {
    TaskRoutine routine;
    char unknown_04[236];
    long at[3];                         /* F0 */
    short angle[3];                     /* FC */
    char unknown_102[30];
    short swing[3];                     /* 120 */
} Gun;
typedef struct {
    TASK
    Gun *parent;
    char unknown_14[56];
    Moving moving;                      /* 4C */
    char unknown_60[12];
    Body body;                          /* 6C */
} Flame;
typedef struct {                        /* a part of what breaks */
    void *shape;
    long pull[3], speed[3], by[3];      /* 04 */
    short spin[3], angle[3];            /* 28 */
    char kind, unknown_35[3];
} Part;
typedef struct {                        /* what breaks */
    TASK
    Task *parent;
    char unknown_14[12];
    long speed[3];                      /* 20 */
    char unknown_2c[32];
    short angle[3];                     /* 4C */
    char unknown_52[6];
    long at[3];                         /* 58 */
} Breaking;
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
typedef struct { char unknown_00[48]; long speed[3]; } Way;
extern Way ram_0607CF48;
typedef long Matrix[12];
extern Matrix *top_matrix;
extern long ram_0607FB7C[3], ram_0607FCE0[], ram_06049F2C[];
extern Moment ram_060C2A34[], ram_060C2AF0[], ram_060C2B9C[], ram_060C2C7C[], ram_060C2D3C[], ram_060C2E14[];
Task *add_task(void *parent, void *routine);
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *v);
void translate_top_y(long y);
void translate_top_z(long z);
void rotate_top_x(int a);
void rotate_top_y(int a);
void rotate_top_z(int a);
void rotate_top_zxy(short *angles);
void transform_0601F224(long *v, long *to, long *m);
int draw_moving(Moving *m);
int next_picture(Moving *m);
void share_06023208(void *shape);
void share_06023388(void *shape);
void step_0609D6A4(Puff *t);
void step_0609DA20(Falling *t);
void step_0609DB28(Falling *t);

#define START_MOVING(m, n, mode_, colour_) ( \
        m->moments = p, \
        m->count = n, \
        m->left = p->time, \
        m->now = 0, \
        m->mode = mode_, \
        m->colour = colour_, \
        m->unknown_01 = 0);
#define COPY(to, v) { (to)[0] = (v)[0]; (to)[1] = (v)[1]; (to)[2] = (v)[2]; }

/* the fire of a gun: it goes with who fires */
void step_0609D346(Flame *t)
{
    Moving *m = &t->moving;
    Moment *p;
    Gun *gun;

    if (t->parent->routine == 0) {
        t->routine = 0;
        return;
    }
    gun = t->parent;
    switch (t->step) {
    case 0:
        p = ram_060C2A34;
        START_MOVING(m, 11, 136, 0xf0b4)
        t->step++;
    case 1:
        push_matrix();
        translate_top(gun->at);
        rotate_top_y((short)(gun->angle[1] + gun->swing[1]));
        rotate_top_x((short)(gun->angle[0] + gun->swing[0]));
        rotate_top_z((short)(gun->angle[2] + gun->swing[2]));
        translate_top_y(-6307);
        translate_top_z(-523);
        draw_moving(m);
        pop_matrix();
        if (next_picture(m) & 1) t->routine = 0;
    }
}

/* the same, and it can hit */
void step_0609D434(Flame *t)
{
    Moving *m = &t->moving;
    Moment *p;
    Gun *gun;
    long seen[3];
    Matrix *top;

    if (t->parent->routine == 0) {
        t->routine = 0;
        return;
    }
    gun = t->parent;
    switch (t->step) {
    case 0:
        p = ram_060C2AF0;
        START_MOVING(m, 10, 136, 0xf0b8)
        t->body.place.group = 4;
        add_child(0, &t->body);
        t->step++;
    case 1:
        if (t->body.is_hit) {
            t->routine = 0;
            return;
        }
        push_matrix();
        translate_top(gun->at);
        rotate_top_y((short)(gun->angle[1] + gun->swing[1]));
        rotate_top_x((short)(gun->angle[0] + gun->swing[0]));
        rotate_top_z((short)(gun->angle[2] + gun->swing[2]));
        translate_top_y(-1479);
        translate_top_z(2313);
        draw_moving(m);
        top = top_matrix;
        seen[0] = (*top)[9];
        seen[1] = (*top)[10];
        seen[2] = (*top)[11];
        add_to_layer(&t->body, seen);
        {
            Body *b = &t->body;

            b->place.c = 1;
            b->place.d = 16;
            b->place.at[0] = 0;
            b->place.at[1] = 0;
            b->place.at[2] = 0;
        }
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_sphere(&t->body, seen, 3840);
        pop_matrix();
        if (next_picture(m) & 1) t->routine = 0;
    }
}

void step_0609D602(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060C2B9C;
        START_MOVING(m, 9, 136, 0xf0bc)
        t->step++;
    case 1:
        push_matrix();
        translate_top(at);
        draw_moving(m);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}

void step_0609D6A4(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060C2C7C;
        START_MOVING(m, 15, 136, 0xf0bc)
        t->step++;
    case 1:
        push_matrix();
        translate_top(at);
        draw_moving(m);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}

void step_0609D728(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        PLAY(18, 80)
        p = ram_060C2D3C;
        START_MOVING(m, 7, 136, 0xf0e8)
        t->step++;
    case 1:
        push_matrix();
        translate_top(at);
        draw_moving(m);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}

void step_0609D7F2(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        PLAY(19, 80)
        at[3] = 0;
        at[4] = 0;
        at[5] = ram_0607FB7C[2] >> 1;
        p = ram_060C2E14;
        START_MOVING(m, 16, 136, 0xf0e4)
        t->step++;
    case 1:
        at[0] += at[3];
        at[1] += at[4];
        at[2] += at[5];
        push_matrix();
        translate_top(at);
        draw_moving(m);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}

/* a part of what breaks, from where the matrix is */
void add_part_0609D8E4(Breaking *t, Part *from)
{
    Falling *p;
    Matrix *m;
    long seen[3];

    switch (from->kind) {
    case 3:
        p = (Falling *)add_task(t, step_0609DB28);
        break;
    default:
        p = (Falling *)add_task(t, step_0609DA20);
        break;
    }
    translate_top(from->by);
    m = top_matrix;
    seen[0] = (*m)[9];
    seen[1] = (*m)[10];
    seen[2] = (*m)[11];
    transform_0601F224(seen, p->motion.at, ram_0607FCE0);
    p->shape = from->shape;
    p->motion.speed[0] = t->speed[0] + from->speed[0] + ram_0607CF48.speed[0];
    p->motion.speed[1] = t->speed[1] + from->speed[1];
    p->motion.speed[2] = t->speed[2] + from->speed[2] + ram_0607CF48.speed[2];
    p->motion.pull[0] = from->pull[0];
    p->motion.pull[1] = from->pull[1];
    p->motion.pull[2] = from->pull[2];
    p->spin[0] = from->spin[0];
    p->spin[1] = from->spin[1];
    p->spin[2] = from->spin[2];
    p->angle[0] = from->angle[0];
    p->angle[1] = from->angle[1];
    p->angle[2] = from->angle[2];
}

/* it falls into the water */
void step_0609DA20(Falling *t)
{
    Motion *m = &t->motion;
    Puff *p;

    m->speed[0] += m->pull[0];
    m->speed[1] += m->pull[1];
    m->speed[2] += m->pull[2];
    m->at[0] += m->speed[0];
    m->at[1] += m->speed[1];
    m->at[2] += m->speed[2];
    t->angle[0] += t->spin[0];
    t->angle[1] += t->spin[1];
    t->angle[2] += t->spin[2];
    if (m->at[1] > 0) {
        push_matrix();
        translate_top(m->at);
        rotate_top_zxy(t->angle);
        share_06023208(t->shape);
        pop_matrix();
    } else {
        p = (Puff *)add_task(t, step_0609D6A4);
        p->at[0] = t->motion.at[0];
        p->at[1] = t->motion.at[1];
        p->at[2] = t->motion.at[2];
        t->routine = 0;
        PLAY(24, 90)
    }
}

void step_0609DB28(Falling *t)
{
    Motion *m = &t->motion;
    Puff *p;

    m->speed[0] += m->pull[0];
    m->speed[1] += m->pull[1];
    m->speed[2] += m->pull[2];
    m->at[0] += m->speed[0];
    m->at[1] += m->speed[1];
    m->at[2] += m->speed[2];
    t->angle[0] += t->spin[0];
    t->angle[1] += t->spin[1];
    t->angle[2] += t->spin[2];
    if (m->at[1] > 0) {
        push_matrix();
        translate_top(m->at);
        rotate_top_zxy(t->angle);
        share_06023388(t->shape);
        pop_matrix();
    } else {
        p = (Puff *)add_task(t, step_0609D6A4);
        p->at[0] = t->motion.at[0];
        p->at[1] = t->motion.at[1];
        p->at[2] = t->motion.at[2];
        t->routine = 0;
        PLAY(24, 90)
    }
}

