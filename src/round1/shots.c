/* 0609CE30: the shots of the small enemies: a ball that flies straight on, a shell that bursts (enemy.c), and what it bursts into. */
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
#define TASK \
    TaskRoutine routine; \
    Task *next; \
    void *memory; \
    char is_over, step, unknown_0e[2]; \
    Task *parent;
typedef struct { char c[10]; } Ten;     /* a picture */
typedef struct { long at[3], step[3]; } Flight;
typedef struct {
    TASK
    char unknown_14[8];
    Flight flight;                      /* 1C */
    char unknown_34[48];
    long speed, age;                    /* 64 */
    Body body;                          /* 6C */
    char unknown_ec[12];
    long now;                        /* F8: the picture */
} Shot;
typedef struct { TASK void *film; long unknown_18; Flight flight; } Remains;
typedef struct {
    TASK
    long at[3], speed[3];               /* 14, 20 */
    char unknown_2c[32];
    Moving moving;                      /* 4C */
    char unknown_60[12];
    Body body;                          /* 6C */
    long left[1];                       /* EC */
    char was_hit;                       /* F0 */
} Shell;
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
extern long ram_0607FB7C[3];
extern Ten ram_060C2844[8];
extern short ram_060C2894[8];
extern Moment ram_060C28F4[], ram_060C2984[];
Task *add_task(void *parent, void *routine);
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *v);
void transform_0601F2BC(long *v, long *to, Matrix *m);
int draw_moving(Moving *m);
int next_picture(Moving *m);
char aim_0601BF1C(long *from, long speed, long *to);
void draw_0601D34A(long *place, Ten *s, int control, int mode, short colour, void *shades);
void step_0601BCC8(Remains *t);
void step_0609D7F2(Task *t);
#define START_MOVING(m, n, mode_, colour_) ( \
        m->moments = p, \
        m->count = n, \
        m->left = p->time, \
        m->now = 0, \
        m->mode = mode_, \
        m->colour = colour_, \
        m->unknown_01 = 0);
#define COPY(to, v) { (to)[0] = (v)[0]; (to)[1] = (v)[1]; (to)[2] = (v)[2]; }
#define ADD(to, v) { (to)[0] += (v)[0]; (to)[1] += (v)[1]; (to)[2] += (v)[2]; }
#define FROM(to, a, b) { (to)[0] = (a)[0] - (b)[0]; (to)[1] = (a)[1] - (b)[1]; (to)[2] = (a)[2] - (b)[2]; }

/* what whoever is hit gets to know; from here on it can hit */
#define CAN_HIT(t, v, how, power) { \
    Body *b = &(t)->body; \
    b->place.c = how; \
    b->place.d = power; \
    if (v) { \
        long *w = v; \
        b->place.at[0] = w[0]; \
        b->place.at[1] = w[1]; \
        b->place.at[2] = w[2]; \
    } else { \
        b->place.at[0] = 0; \
        b->place.at[1] = 0; \
        b->place.at[2] = 0; \
    } \
    (t)->body.is_hit = 0; \
    (t)->body.tests = 1; }

/* a picture is ten bytes, and its number a char */
#define PICTURE(table, n) (&(table)[(char)(n)])

#pragma inline(harms)
static void harms(Body *b, int how, int power, long *from)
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

void step_0609CE30(Shot *t)
{
    Vector seen, v;
    Flight *f = &t->flight;
    Matrix *m = top_matrix;

    switch (t->step) {
    case 0:
        aim_0601BF1C(f->at, t->speed, f->step);
        t->step++;
    case 1:
        PLAY(15, 80)
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->step++;
    case 2:
        if (t->age > 200 || f->at[1] < 0) {
            t->routine = 0;
            return;
        }
        if (t->body.is_hit != 0) {
            if (t->body.hit.group == 1) {
                Remains *r = (Remains *)add_task(t, step_0601BCC8);

                r->film = (void *)0x233ff8;
                COPY(r->flight.at, f->at)
                COPY(r->flight.step, f->step)
            }
            t->routine = 0;
            return;
        }
        ADD(f->at, f->step)
        FROM(v, f->step, ram_0607FB7C)
        transform_0601F2BC(f->at, seen, m);
        add_to_layer(&t->body, seen);
        CAN_HIT(t, v, 1, 17)
        set_sphere(&t->body, seen, 512);
        draw_0601D34A(seen, PICTURE(ram_060C2844, t->now), 4096, 136, ram_060C2894[t->now], 0);
        t->age++;
        if (++t->now >= 8) t->now = 0;
    }
}

void step_0609D04C(Shell *t)
{
    long seen[3];
    Matrix *n;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        PLAY(16, 80)
        p = ram_060C28F4;
        START_MOVING(m, 8, 136, 0xf1f0)
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->left[0] = 200;
        t->step++;
    case 1:
        if (--t->left[0] <= 0) t->routine = 0;
        ADD(t->at, t->speed)
        if (t->body.is_hit) {
            t->was_hit = 1;
            t->step++;
            return;
        }
        break;
    case 2:
        t->routine = 0;
        return;
    }
    push_matrix();
    translate_top(t->at);
    draw_moving(m);
    n = top_matrix;
    seen[0] = (*n)[9];
    seen[1] = (*n)[10];
    seen[2] = (*n)[11];
    add_to_layer(&t->body, seen);
    harms(&t->body, 1, 20, 0);
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_sphere(&t->body, seen, 1024);
    pop_matrix();
    next_picture(m);
}

void step_0609D1AE(Shell *t)
{
    long seen[3];
    Matrix *n;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060C2984;
        START_MOVING(m, 8, 136, 0xf1f0)
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->left[0] = 10;
        t->step++;
    case 1:
        if (--t->left[0] <= 0) t->step++;
        break;
    case 2:
        t->left[0] = 190;
        t->step++;
    case 3:
        if (--t->left[0] <= 0) t->routine = 0;
    }
    ADD(t->at, t->speed)
    if (t->body.is_hit) {
        if (t->body.hit.group == 1) {
            Shell *s = (Shell *)add_task(t, step_0609D7F2);

            COPY(s->at, t->at)
        }
        t->routine = 0;
        return;
    }
    push_matrix();
    translate_top(t->at);
    draw_moving(m);
    n = top_matrix;
    seen[0] = (*n)[9];
    seen[1] = (*n)[10];
    seen[2] = (*n)[11];
    add_to_layer(&t->body, seen);
    harms(&t->body, 1, 20, 0);
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_sphere(&t->body, seen, 1024);
    pop_matrix();
    next_picture(m);
}
