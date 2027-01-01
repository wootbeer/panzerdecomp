/* 0609DC30: the small enemies of the first episode. Each kind has its own beginning, step, look and end, called by the lists that
   main/puff.c goes through; what is left of them flies apart. */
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
    long at[3], speed[3], unknown_18, from[3], unknown_28[21];
} Motion;
#define TASK \
    TaskRoutine routine; \
    Task *next; \
    void *memory; \
    char is_over, step, unknown_0e[2];
typedef struct {                        /* what goes off, or falls */
    TASK
    Task *parent;
    long at[3];                         /* 14 */
    long speed[3];                      /* 20 */
    long unknown_2c[4];
    long pull[3];                       /* 3C */
    long unknown_48;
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
typedef struct {                        /* a shot, main/shot.c */
    TASK
    Task *parent;
    char unknown_14[8];
    struct { long at[3], step[3]; } flight;     /* 1C */
    char unknown_34[48];
    long speed;                         /* 64 */
} Shot;
#define ENEMY \
    TASK \
    Task *parent; \
    long unknown_14; \
    short flags;                        /* 18: 1: it was hit */ \
    short unknown_1a, unknown_1c, unknown_1e; \
    short hits;                         /* 20 */ \
    char unknown_22[82]; \
    long old_at[3], speed[3];           /* 74 */ \
    long unknown_8c; \
    long from[3];                       /* 90 */ \
    char unknown_9c[84]; \
    long at[3];                         /* F0 */ \
    short angle[3];                     /* FC */ \
    char unknown_102[30]; \
    short swing[3];                     /* 120 */ \
    short unknown_126; \
    void *shape;                        /* 128 */ \
    long *move;                         /* 12C */ \
    long depths;                        /* 130 */ \
    long drawn_at[3];                   /* 134 */ \
    long unknown_140; \
    short unknown_144, unknown_146, now, unknown_14a[3];        /* 144 */ \
    Body *body;                         /* 150 */
typedef struct {
    ENEMY
    long place[3];                      /* 154 */
    short can_be_shot, life[1];
} Ball;
typedef struct {
    ENEMY
    short can_be_shot, unknown_156;     /* 154 */
    long blow[3];                       /* 158: where it was hit */
    short wait, burst;                  /* 164 */
    short until, life;                   /* 168 */
} Flyer;
typedef struct {
    ENEMY
    short can_be_shot, unknown_156;
    long blow[3];
    short wait[1], burst;                  /* 164 */
    short until[2];            /* 168 */
    char fires, volume;                 /* 16C */
} Walker;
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
extern Counts ram_06082940[8];          /* of each round */
typedef struct { char unknown_00[48]; long speed[3]; } Way;
extern Way ram_0607CF48;
typedef long Matrix[12];
extern Matrix *top_matrix;
extern long ram_0607FB7C[3], ram_0607FCE0[], ram_06049F2C[];
typedef struct { long a, b, c, unknown_0c, d, e; } Going;
extern Going ram_06049F20;
extern Moment ram_060C2D3C[], ram_060C2E14[], ram_060C2BE8[], ram_060C2C90[];
extern Part ram_060C52FC, ram_060C5334, ram_060C536C, ram_060C53A4, ram_060C53DC;
extern Part ram_060C7320, ram_060C7358, ram_060C7390, ram_060C73C8, ram_060C7400;
extern void *ram_060C3F94[];
extern long ram_060C3FE4[];
extern void *ram_060C52EC[2];
extern long ram_060C52F4[2];
extern long ram_060C7310[4];
extern char ram_060C7308[5];
Task *add_task(void *parent, void *routine);
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *v);
void rotate_top_x(short a);
void rotate_top_y(short a);
void rotate_top_z(short a);
void rotate_top_zxy(short *angles);
void scale_top_x(long s);
void scale_top_y(long s);
void scale_top_z(long s);
void transform_0601F224(long *v, long *to, long *m);
int draw_moving(Moving *m);
int next_picture(Moving *m);
void share_06023208(void *shape);
void share_06023388(void *shape);
void draw_0602374C(void *shape, long **move, short now, long *parts, long *places, long *depths);
int add_target(void *a, void *b, short *flags, void *d, long *at);
void show_on_radar(long *at, int picture);
char aim_0601BF1C(long *from, long speed, long *to);
void step_0609CE30(Shot *t);
typedef struct {                        /* shots.c */
    TASK
    Task *parent;
    long at[3], speed[3];               /* 14, 20 */
    char unknown_2c[196];
    char was_hit;                       /* F0 */
} Shell;
typedef struct {
    TASK
    Task *parent;
    long at[3], speed[3];               /* 14, 20 */
    Shell *shell, *part[4];             /* 2C */
    long wait;                          /* 40 */
} Bursting;
char aim_0601BF1C(long *from, long speed, long *to);
void step_0609D04C(Shell *t);
void step_0609D1AE(Shell *t);
void step_0609D346(Task *t);
void step_0609D434(Task *t);
void add_part_0609D8E4(Breaking *t, Part *from);
void step_0609D728(Puff *t);
void step_0609D7F2(Puff *t);
void step_0609E134(Bursting *t);
void step_0609E376(Bursting *t);
void step_0609F118(Task *t);
void step_0609D6A4(Puff *t);
void step_0609DA20(Falling *t);
void step_0609DB28(Falling *t);
void break_0609E85C(Flyer *t);
void break_0609ECFC(Flyer *t);
void step_0609E8F8(Breaking *t);
void step_0609F028(Breaking *t);
void shoot_0609EF38(Walker *t);
void shoot_0609EFB0(Walker *t);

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

void init_0609DC30(Task *t)
{
    ram_06049F20.a = 0;
    ram_06049F20.b = 0;
    ram_06049F20.c = 0;
    ram_06049F20.d = 0;
    ram_06049F20.e = 0;
    t->routine = 0;
}

/* a sound that goes on while there is any of them */
void step_0609DC42(Task *t)
{
    Going *g = &ram_06049F20;

    if (g->b) {
        if (g->a <= 0) {
            Sound *s = &sounds[first_sound--];

            s->what = 21;
            s->side = 2;
            s->volume = 0;
            sounds[first_sound].what = -1;
            g->b = 0;
        }
    } else if (g->a > 0) {
        PLAY(21, 60)
        g->b = 1;
    }
}

void start_waves(Task *t)
{
    ram_06049F2C[0] = 1;
    t->routine = 0;
}

void stop_waves(Task *t)
{
    ram_06049F2C[0] = 0;
    t->routine = 0;
}

void init_ball(Ball *t)
{
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = 0;
    t->life[0] = 30;
    t->can_be_shot = 1;
    t->body = new_body();
    t->body->place.group = 2;
    add_child(0, t->body);
    ram_06082940[0].shown++;
}

void draw_ball(Ball *t)
{
    long *move;
    long parts, places, depths;
    short a[3];
    Matrix *m;

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    push_matrix();
    translate_top(t->old_at);
    rotate_top_y(a[1]);
    rotate_top_x(a[0]);
    rotate_top_z(a[2]);
    m = top_matrix;
    t->drawn_at[0] = (*m)[9];
    t->drawn_at[1] = (*m)[10];
    t->drawn_at[2] = (*m)[11];
    scale_top_x(32768);
    scale_top_y(32768);
    scale_top_z(32768);
    move = 0;
    parts = 0;
    places = 0;
    depths = t->depths;
    draw_0602374C(ram_060C3F94[t->now], &move, 0, &parts, &places, &depths);
    pop_matrix();
}

void move_ball(Ball *t)
{
    long *m = t->old_at;
    long v[3];

    v[0] = fixed_mul(m[3], ram_060C3FE4[t->now]);
    v[1] = fixed_mul(m[4], ram_060C3FE4[t->now]);
    v[2] = fixed_mul(m[5], ram_060C3FE4[t->now]);
    m[0] = t->place[0] += v[0];
    m[1] = t->place[1] += v[1];
    m[2] = t->place[2] += v[2];
}

void hit_ball(Ball *t)
{
    Puff *p;

    if (t->body->is_hit) {
        if ((t->life[0] -= t->body->hit.d) <= 0) {
            if (!(t->flags & 1 ? 1 : 0)) {
                t->hits = 3;
                t->unknown_1e = 0;
                t->flags |= 1;
            }
        } else {
            p = (Puff *)add_task(t, step_0609D728);
            p->at[0] = t->place[0];
            p->at[1] = t->place[1];
            p->at[2] = t->place[2];
        }
    }
}

#define CAN_HIT(t, how, power) { \
    Body *b = t->body; \
    b->place.c = how; \
    b->place.d = power; \
    if (t->from) { \
        b->place.at[0] = t->from[0]; \
        b->place.at[1] = t->from[1]; \
        b->place.at[2] = t->from[2]; \
    } else { \
        b->place.at[0] = 0; \
        b->place.at[1] = 0; \
        b->place.at[2] = 0; \
    } \
    t->body->is_hit = 0; \
    t->body->tests = 1; }

void step_ball(Ball *t)
{
    add_to_layer(t->body, t->drawn_at);
    CAN_HIT(t, 4, 32)
    set_sphere(t->body, t->drawn_at, 1280);
    add_target(t, t->drawn_at, &t->can_be_shot, 0, t->drawn_at);
    show_on_radar(t->place, 374);
}

/* called as if it gave something back: otherwise it would be jumped to */
#define FREE_BODY(b) ((int (*)(Body *))free_body)(b)

void end_ball(Ball *t)
{
    ((long *)t)[0] = 0;
    free_body(t->body);
}

void break_ball(Ball *t)
{
    Puff *p = (Puff *)add_task(t, step_0609D7F2);

    p->at[0] = t->place[0];
    p->at[1] = t->place[1];
    p->at[2] = t->place[2];
    t->routine = 0;
    free_body(t->body);
    PLAY(18, 80)
    ram_06082940[0].gone++;
}

void place_ball(Ball *t)
{
    t->place[0] = t->old_at[0];
    t->place[1] = t->old_at[1];
    t->place[2] = t->old_at[2];
}

/* a shell that bursts into four: two of its kind */
void step_0609E134(Bursting *t)
{
    long none[3];

    switch (t->step) {
    case 0:
        t->shell = (Shell *)add_task(t, step_0609D04C);
        t->shell->at[0] = t->at[0];
        t->shell->at[1] = t->at[1];
        t->shell->at[2] = t->at[2];
        t->shell->speed[0] = 0;
        t->shell->speed[1] = 0;
        t->shell->speed[2] = 0;
        t->step++;
    case 1:
        if (t->shell->routine == 0) {
            t->routine = 0;
            return;
        }
        if (t->shell->was_hit) {
            t->at[0] = t->shell->at[0];
            t->at[1] = t->shell->at[1];
            t->at[2] = t->shell->at[2];
            t->step++;
        }
        break;
    case 2:
        t->part[0] = (Shell *)add_task(t, step_0609D1AE);
        t->part[0]->at[0] = t->at[0];
        t->part[0]->at[1] = t->at[1];
        t->part[0]->at[2] = t->at[2];
        t->part[0]->speed[0] = -102;
        t->part[0]->speed[1] = -102;
        t->part[0]->speed[2] = 0;
        t->part[1] = (Shell *)add_task(t, step_0609D1AE);
        t->part[1]->at[0] = t->at[0];
        t->part[1]->at[1] = t->at[1];
        t->part[1]->at[2] = t->at[2];
        t->part[1]->speed[0] = -102;
        t->part[1]->speed[1] = 102;
        t->part[1]->speed[2] = 0;
        t->part[2] = (Shell *)add_task(t, step_0609D1AE);
        t->part[2]->at[0] = t->at[0];
        t->part[2]->at[1] = t->at[1];
        t->part[2]->at[2] = t->at[2];
        t->part[2]->speed[0] = 102;
        t->part[2]->speed[1] = -102;
        t->part[2]->speed[2] = 0;
        t->part[3] = (Shell *)add_task(t, step_0609D1AE);
        t->part[3]->at[0] = t->at[0];
        t->part[3]->at[1] = t->at[1];
        t->part[3]->at[2] = t->at[2];
        t->part[3]->speed[0] = 102;
        t->part[3]->speed[1] = 102;
        t->part[3]->speed[2] = 0;
        t->wait = 10;
        t->step++;
        break;
    case 3:
        if (--t->wait <= 0) t->step++;
        if (t->part[0] && t->part[0]->routine == 0) t->part[0] = 0;
        if (t->part[1] && t->part[1]->routine == 0) t->part[1] = 0;
        if (t->part[2] && t->part[2]->routine == 0) t->part[2] = 0;
        if (t->part[3] && t->part[3]->routine == 0) t->part[3] = 0;
        break;
    case 4:
        none[0] = none[1] = none[2] = 0;
        if (t->part[0]) {
            t->part[0]->speed[0] = none[0];
            t->part[0]->speed[1] = none[1];
            t->part[0]->speed[2] = none[2];
        }
        if (t->part[1]) {
            t->part[1]->speed[0] = none[0];
            t->part[1]->speed[1] = none[1];
            t->part[1]->speed[2] = none[2];
        }
        if (t->part[2]) {
            t->part[2]->speed[0] = none[0];
            t->part[2]->speed[1] = none[1];
            t->part[2]->speed[2] = none[2];
        }
        if (t->part[3]) {
            t->part[3]->speed[0] = none[0];
            t->part[3]->speed[1] = none[1];
            t->part[3]->speed[2] = none[2];
        }
        t->routine = 0;
        break;
    }
}

/* this one goes for the dragon at first, and its parts go on that way */
void step_0609E376(Bursting *t)
{
    long none[3];

    switch (t->step) {
    case 0:
        t->shell = (Shell *)add_task(t, step_0609D04C);
        t->shell->at[0] = t->at[0];
        t->shell->at[1] = t->at[1];
        t->shell->at[2] = t->at[2];
        t->wait = 0;
        t->step++;
    case 1:
        if (t->shell->routine == 0) {
            t->routine = 0;
            return;
        }
        if (++t->wait <= 60) aim_0601BF1C(t->shell->at, 256, t->shell->speed);
        if (t->shell->was_hit) {
            t->at[0] = t->shell->at[0];
            t->at[1] = t->shell->at[1];
            t->at[2] = t->shell->at[2];
            t->speed[0] = t->shell->speed[0];
            t->speed[1] = t->shell->speed[1];
            t->speed[2] = t->shell->speed[2];
            t->step++;
        }
        break;
    case 2:
        t->part[0] = (Shell *)add_task(t, step_0609D1AE);
        t->part[0]->at[0] = t->at[0];
        t->part[0]->at[1] = t->at[1];
        t->part[0]->at[2] = t->at[2];
        t->part[0]->speed[0] = -102;
        t->part[0]->speed[1] = -102;
        t->part[0]->speed[2] = 0;
        t->part[1] = (Shell *)add_task(t, step_0609D1AE);
        t->part[1]->at[0] = t->at[0];
        t->part[1]->at[1] = t->at[1];
        t->part[1]->at[2] = t->at[2];
        t->part[1]->speed[0] = -102;
        t->part[1]->speed[1] = 102;
        t->part[1]->speed[2] = 0;
        t->part[2] = (Shell *)add_task(t, step_0609D1AE);
        t->part[2]->at[0] = t->at[0];
        t->part[2]->at[1] = t->at[1];
        t->part[2]->at[2] = t->at[2];
        t->part[2]->speed[0] = 102;
        t->part[2]->speed[1] = -102;
        t->part[2]->speed[2] = 0;
        t->part[3] = (Shell *)add_task(t, step_0609D1AE);
        t->part[3]->at[0] = t->at[0];
        t->part[3]->at[1] = t->at[1];
        t->part[3]->at[2] = t->at[2];
        t->part[3]->speed[0] = 102;
        t->part[3]->speed[1] = 102;
        t->part[3]->speed[2] = 0;
        t->wait = 10;
        t->step++;
        break;
    case 3:
        if (--t->wait <= 0) t->step++;
        if (t->part[0] && t->part[0]->routine == 0) t->part[0] = 0;
        if (t->part[1] && t->part[1]->routine == 0) t->part[1] = 0;
        if (t->part[2] && t->part[2]->routine == 0) t->part[2] = 0;
        if (t->part[3] && t->part[3]->routine == 0) t->part[3] = 0;
        break;
    case 4:
        if (t->part[0]) {
            t->part[0]->speed[0] = t->speed[0];
            t->part[0]->speed[1] = t->speed[1];
            t->part[0]->speed[2] = t->speed[2];
        }
        if (t->part[1]) {
            t->part[1]->speed[0] = t->speed[0];
            t->part[1]->speed[1] = t->speed[1];
            t->part[1]->speed[2] = t->speed[2];
        }
        if (t->part[2]) {
            t->part[2]->speed[0] = t->speed[0];
            t->part[2]->speed[1] = t->speed[1];
            t->part[2]->speed[2] = t->speed[2];
        }
        if (t->part[3]) {
            t->part[3]->speed[0] = t->speed[0];
            t->part[3]->speed[1] = t->speed[1];
            t->part[3]->speed[2] = t->speed[2];
        }
        t->routine = 0;
        break;
    }
}

void add_0609E0E8(Ball *t)
{
    Puff *p = (Puff *)add_task(t, step_0609E134);

    p->at[0] = t->at[0];
    p->at[1] = t->at[1];
    p->at[2] = t->at[2];
}

void add_0609E10E(Ball *t)
{
    Puff *p = (Puff *)add_task(t, step_0609E376);

    p->at[0] = t->at[0];
    p->at[1] = t->at[1];
    p->at[2] = t->at[2];
}

/* the second kind */
void init_0609E5D0(Flyer *t)
{
    int n;

    ram_06082940[0].shown++;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = 0;
    t->wait = 1;
    t->can_be_shot = 1;
    t->body = new_body();
    t->body->place.group = 2;
    n = add_child(0, t->body);          /* as in main/creature.c */
}

/* the further away, the simpler its shape */
void draw_0609E634(Flyer *t)
{
    long *move;
    long parts, places, depths;
    short a[3];
    Matrix *m;
    int i;
    void **shape = ram_060C52EC;

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    push_matrix();
    translate_top(t->at);
    rotate_top_y(a[1]);
    rotate_top_x(a[0]);
    rotate_top_z(a[2]);
    m = top_matrix;
    t->drawn_at[0] = (*m)[9];
    t->drawn_at[1] = (*m)[10];
    t->drawn_at[2] = (*m)[11];
    for (i = 0; t->drawn_at[2] > ram_060C52F4[i]; i++, shape++) ;
    t->shape = *shape;
    move = t->move;
    parts = 0;
    places = 0;
    depths = t->depths;
    draw_0602374C(t->shape, &move, t->now, &parts, &places, &depths);
    pop_matrix();
}

void hit_0609E742(Flyer *t)
{
    Puff *p;

    if (t->body->is_hit) {
        if (t->body->hit.group != 0) {
            p = (Puff *)add_task(t, step_0609D7F2);
            p->at[0] = t->at[0];
            p->at[1] = t->at[1];
            p->at[2] = t->at[2];
        }
        break_0609E85C(t);
    }
}

void step_0609E7A8(Flyer *t)
{
    add_to_layer(t->body, t->drawn_at);
    CAN_HIT(t, 4, 32)
    set_sphere(t->body, t->drawn_at, 2560);
    add_target(t, t->drawn_at, &t->can_be_shot, 0, t->drawn_at);
    show_on_radar(t->at, 374);
}

void break_0609E85C(Flyer *t)
{
    int n;
    Breaking *b = (Breaking *)add_task(t, step_0609E8F8);

    b->at[0] = t->at[0];
    b->at[1] = t->at[1];
    b->at[2] = t->at[2];
    b->speed[0] = t->blow[0];
    b->speed[1] = 0;
    b->speed[2] = t->blow[2];
    b->angle[0] = t->angle[0];
    b->angle[1] = t->angle[1];
    b->angle[2] = t->angle[2];
    ram_06082940[0].gone++;
    t->routine = 0;
    n = FREE_BODY(t->body);
}

void end_0609E8CE(Flyer *t)
{
    ((long *)t)[0] = 0;
    free_body(t->body);
}

#define PART(n) { push_matrix(); add_part_0609D8E4(t, n); pop_matrix(); }

void step_0609E8F8(Breaking *t)
{
    push_matrix();
    translate_top(t->at);
    PART(&ram_060C52FC)
    PART(&ram_060C5334)
    PART(&ram_060C536C)
    PART(&ram_060C53A4)
    PART(&ram_060C53DC)
    pop_matrix();
    t->routine = 0;
}

int is_in_water_0609E96E(Flyer *t)
{
    if (t->at[1] < 0) return 1;
    return 0;
}

int has_no_parent_0609E9A8(Flyer *t)
{
    if ((t->parent->routine != 0) == 1) {
        if (((Flyer *)t->parent)->is_over) return 1;
    } else return 1;
    return 0;
}

int has_no_parent_0609E9CC(Flyer *t)
{
    if ((t->parent->routine != 0) == 1) {
        if (((Flyer *)t->parent)->is_over) return 1;
    } else return 1;
    return 0;
}

/* a shot at the dragon, as if from somewhere else */
void shoot_0609E9F0(Flyer *t, long speed, long *from)
{
    Shot *s = (Shot *)add_task(t, step_0609CE30);
    long d[3];

    d[0] = t->at[0] - from[0];
    d[1] = t->at[1] - from[1];
    d[2] = t->at[2] - from[2];
    aim_0601BF1C(d, speed, s->flight.step);
    s->speed = speed;
    s->flight.at[0] = t->at[0];
    s->flight.at[1] = t->at[1];
    s->flight.at[2] = t->at[2];
    s->step = 1;
}

/* the third kind */
void init_0609EA74(Flyer *t)
{
    int n;

    ram_06082940[0].shown++;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = 0;
    t->life = 10;
    t->can_be_shot = 1;
    t->body = new_body();
    t->body->place.group = 2;
    n = add_child(0, t->body);          /* as in main/creature.c */
}

void draw_0609EADC(Flyer *t)
{
    long *move;
    long parts, places, depths;
    short a[3];
    Matrix *m;

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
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
    depths = 0;
    draw_0602374C((void *)0x299254, &move, t->now, &parts, &places, &depths);
    pop_matrix();
}

void hit_0609EBC0(Flyer *t)
{
    Puff *p;

    if (t->body->is_hit) {
        if (t->body->hit.group != 0) {
            p = (Puff *)add_task(t, step_0609D7F2);
            p->at[0] = t->at[0];
            p->at[1] = t->at[1];
            p->at[2] = t->at[2];
        }
        {
            long *from = t->body->hit.at;

            t->blow[0] = from[0];
            t->blow[1] = from[1];
            t->blow[2] = from[2];
        }
        break_0609ECFC(t);
    }
}

void step_0609EC20(Flyer *t)
{
    add_to_layer(t->body, t->drawn_at);
    CAN_HIT(t, 4, 32)
    set_sphere(t->body, t->drawn_at, 1792);
    add_target(t, t->drawn_at, &t->can_be_shot, 0, t->drawn_at);
    show_on_radar(t->at, 374);
}

void end_0609ECC8(Flyer *t)
{
    ((long *)t)[0] = 0;
    free_body(t->body);
}

void break_0609ECFC(Flyer *t)
{
    int n;
    Breaking *b = (Breaking *)add_task(t, step_0609F028);

    b->at[0] = t->at[0];
    b->at[1] = t->at[1];
    b->at[2] = t->at[2];
    b->speed[0] = t->blow[0] / 8;
    b->speed[1] = 0;
    b->speed[2] = t->blow[2] / 8;
    b->angle[0] = t->angle[0];
    b->angle[1] = t->angle[1];
    b->angle[2] = t->angle[2];
    ram_06082940[0].gone++;
    t->routine = 0;
    n = FREE_BODY(t->body);
}

void break_0609ED98(Flyer *t)
{
    int n;
    Puff *p;
    Breaking *b;

    p = (Puff *)add_task(t, step_0609D7F2);
    p->at[0] = t->at[0];
    p->at[1] = t->at[1];
    p->at[2] = t->at[2];
    b = (Breaking *)add_task(t, step_0609F118);
    b->at[0] = t->at[0];
    b->at[1] = t->at[1];
    b->at[2] = t->at[2];
    b->speed[0] = t->blow[0] / 4;
    b->speed[1] = 0;
    b->speed[2] = t->blow[2] / 4;
    b->angle[0] = t->angle[0];
    b->angle[1] = t->angle[1];
    b->angle[2] = t->angle[2];
    t->routine = 0;
    n = FREE_BODY(t->body);
}

void step_0609EE48(Walker *t)
{
    if (t->burst) {
        if (++t->burst >= 11) t->burst = 0;
    }
    if (--t->wait[0] <= 0) {
        if (t->at[1] <= 2560) {
            t->wait[0] = 61;
            shoot_0609EF38(t);
            t->burst = 1;
        }
    }
}

void start_firing_0609EE9A(Walker *t)
{
    t->fires = 1;
}

void step_0609EEAC(Walker *t)
{
    if (t->fires) {
        if (--t->until[0] <= 0) {
            t->until[0] = 10;
            shoot_0609EFB0(t);
        }
    }
}

/* the further away, the lower */
void set_volume_0609EECE(Walker *t)
{
    long *far = ram_060C7310;
    char *volumes = ram_060C7308;

    if (t->drawn_at[2] < far[0]) t->volume = volumes[0];
    else if (t->drawn_at[2] < far[1]) t->volume = volumes[1];
    else if (t->drawn_at[2] < far[2]) t->volume = volumes[2];
    else if (t->drawn_at[2] < far[3]) t->volume = volumes[3];
    else t->volume = volumes[4];
}

void shoot_0609EF38(Walker *t)
{
    Puff *p = (Puff *)add_task(t, step_0609D346);

    p->speed[0] = t->speed[0];
    p->speed[1] = t->speed[1];
    p->speed[2] = t->speed[2];
    p->at[0] = t->at[0];
    p->at[1] = t->at[1];
    p->at[2] = t->at[2];
    PLAY(17, t->volume)
}

void shoot_0609EFB0(Walker *t)
{
    Puff *p = (Puff *)add_task(t, step_0609D434);

    p->speed[0] = t->speed[0];
    p->speed[1] = t->speed[1];
    p->speed[2] = t->speed[2];
    p->at[0] = t->at[0];
    p->at[1] = t->at[1];
    p->at[2] = t->at[2];
    PLAY(17, t->volume)
}

void step_0609F028(Breaking *t)
{
    push_matrix();
    translate_top(t->at);
    rotate_top_y(t->angle[1]);
    rotate_top_x(t->angle[0]);
    rotate_top_z(t->angle[2]);
    push_matrix();
    add_part_0609D8E4(t, &ram_060C7320);
    PART(&ram_060C7358)
    PART(&ram_060C7390)
    push_matrix();
    add_part_0609D8E4(t, &ram_060C73C8);
    PART(&ram_060C7400)
    pop_matrix();
    pop_matrix();
    pop_matrix();
    t->routine = 0;
}
