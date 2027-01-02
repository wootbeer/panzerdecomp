/* 060AB240: small routines of a large one: a switch, a shot that goes round it, a splash */
#include "task.h"
#include "drawing.h"
#include "enemy.h"
#include "collide.h"
typedef struct {
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    long at[3];                 /* 14 */
    long from[3];               /* 20 */
    char unknown_2c[32];
    Moving moving;              /* 4C */
} Splash;
struct Order;
struct Large;
typedef struct {
    long at[3];
    short angle[3], when;       /* 0C */
    void (*draw)(struct Large *t);      /* 14 */
    void (*act)(struct Large *t);
    struct Order *orders;       /* 1C */
    short until;
} Coming;
typedef struct Large {
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    Coming *from;               /* 14 */
    long leg;                   /* 18: of its way */
    long left;                  /* 1C: how long that goes on; an angle where it sways */
    struct Order *orders;       /* 20 */
    long phase;                 /* 24 */
    long wait;                  /* 28 */
    void (*shoot)(struct Large *t);     /* 2C */
    long count, between;        /* 30 */
    long place[3];              /* 38 */
    long speed[3];              /* 44 */
    long unknown_50[4];
    long pull[3];               /* 60: what is added to the speed */
    long unknown_6c;
    short angle[3], unknown_76; /* 70 */
    Body *part[7];              /* 78: what can be hit */
    long mouth[3];              /* 94: where that is */
    long unknown_a0[3];
    long seen[3];               /* AC: where its shots come from */
    long places[7][3];          /* B8 */
    short can_be_shot[7], unknown_11a;  /* 10C */
    long age;                   /* 11C */
    short picture, life;        /* 120 */
    char unknown_124, is_on;
    short open;                 /* 126: how far its mouth is */
    long is_torn;               /* 128 */
    short torn_picture, unknown_12e;
    long counted;               /* 130: 1 while it lives, 2 when it is shot */
    char targets;               /* 134: how many of its places can be aimed at */
} Large;
typedef struct Order { long wait; void (*shoot)(Large *t); long count, between; } Order;
typedef struct {
    TASK
    Task *parent;
    long unknown_14, next_step; /* 18 */
    long at[3];                 /* 1C; the second is its life, or its height */
    char unknown_28[64];
    long far;                   /* 68 */
    Body body;                  /* 6C */
} Target;
typedef struct {
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    void *shape;                /* 14 */
    long unknown_18;
    long at[3];                 /* 1C */
    long by[3];                 /* 28 */
    char unknown_34[48];
    long pace;                  /* 64 */
    char unknown_68[132];
    long unknown_ec, unknown_f0;
} Thrown;
typedef struct { long at[3], speed[3], unknown_18[4], pull[3]; } Course;
typedef struct { TASK Task *parent; char unknown_14[12]; Course course; } Falling;      /* 20 */
typedef struct { TASK Task *parent; long unknown_14, left; void *pictures; long *at; } Trail;
typedef struct { long sine[1024], cosine[4096]; } Sines;
#define SINES ((Sines *)0x200000)
extern Moment ram_060C344C[];
void step_0601B890(Task *t);
typedef struct { long at[3]; short angle[3], when; void (*look)(); } Stand;
typedef struct Standing {
    TASK
    Task *parent;
    Stand *stand;               /* 14 */
    long unknown_18[2];
    long at[3];                 /* 20 */
    long unknown_2c[11];
    short angle[3];             /* 58 */
    short unknown_5e;
    Body body;                  /* 60 */
    short can_be_shot, when;    /* E0 */
    void (*look)(struct Standing *t);   /* E4 */
} Standing;
typedef struct { TASK Task *parent; long at[3]; } Puff;
void step_060ABF9C(Standing *t);
void draw_060AC134(Standing *t);
void step_0601B678();
void break_0601B748();
#define PUFF(step_) \
    p = (Puff *)add_task(t, step_); \
    p->at[0] = m->at[0]; \
    p->at[1] = m->at[1]; \
    p->at[2] = m->at[2];
void step_060AB726(Splash *t);
void go_060AC990(Standing *t);
void go_060AD2E6(Standing *t);
void go_060AD410(Standing *t);
void go_060AD536(Standing *t);
void step_0601C944(Task *t);
void step_0601CAFC(Task *t);
void step_0601CD10(Task *t);
void step_0601C79C(Task *t);
void step_0601B340(Task *t);
extern Moment ram_060C32C4[];
extern long ram_0607FB70[];
#define FROM_IT \
    s->at[0] = t->seen[0]; \
    s->at[1] = t->seen[1]; \
    s->at[2] = t->seen[2];
#define THROW(step_) \
    PLAY(17, 127) \
    s = (Thrown *)add_task(t, step_);
#define SEND(go_, next) { \
    Standing *s; \
\
    s = (Standing *)add_task(t, step_060ABF9C); \
    s->at[0] = t->place[0]; \
    s->at[1] = t->place[1] - 2560; \
    s->at[2] = t->place[2]; \
    s->look = go_; \
    s->when = ram_0607CF48.number + next; \
    s->step++; \
}

typedef struct { TASK Task *parent; long is_on[3]; } Hums;
typedef struct { long is_there, on[3]; } Humming;
extern Humming ram_0604AF20;
extern short first_sound;
typedef struct { long at[3]; short angle[3], until; } Spot;
typedef struct { long by[3]; } Step;
typedef struct {                /* what stands there with eight places to aim at */
    TASK
    Task *parent;
    Spot *stand;                /* 14 */
    long at[3];                 /* 18 */
    short angle[3];             /* 24 */
    Body body;                  /* 2C */
    short life[1], can_be_shot[8];      /* AC, AE */
    long places[8][3];          /* C0 */
    char now;                   /* 120 */
} Standing8;
typedef struct { long at[4][3]; short until; } Streaks;
typedef struct { TASK Task *parent; Streaks *at; long age; } Streak;
typedef struct { TASK Task *parent; char unknown_14[84]; long at[3]; } Flash;    /* 68 */
typedef struct { short at[4]; } Flat;
extern Step ram_060C34A8[8];
extern Moment ram_060C3508[];
extern Shades ram_060C3658[5];
void step_0601D070(Task *t);
void transform_0601F2BC(long *v, long *to, Matrix *m);
void project(long *v, short *to);
void draw_shaded_line(Flat *p, long depth, unsigned short colour, Shades *shades);
#define STOP(n) if (1) { \
    Sound *s = &sounds[first_sound--]; \
    s->what = n; \
    s->side = 2; \
    s->volume = 0; \
    sounds[first_sound].what = -1; \
}
#define HUM(now_, n) \
    if (now_ != 0) { \
        if (*on == 0) PLAY(n, 127) \
    } else { \
        if (*on != 0) STOP(n) \
    } \
    *on++ = now_;

typedef struct { long unknown_00[6], deep, wide; void *shape; long unknown_24[2]; } Piece;
typedef struct { long at[3], radius; } Ball;
typedef struct { TASK Task *parent; long at[3], speed[3]; } Parted;
extern long ram_0607FB7C[3];
extern Ball ram_060C3000[7], ram_060C30EC[7], ram_060C31D8[7];
extern long ram_060C3070[10], ram_060C315C[10], ram_060C3248[10];        /* which of them are aimed at */
extern long ram_060C3098[3], ram_060C3184[3], ram_060C3270[3];
extern short ram_060C30A4[2][18], ram_060C3190[2][18], ram_060C327C[2][18];
#define TURNS(a) ((short *)(a))
#define WHERE(at) { \
    Matrix *m = top_matrix; \
    (at)[0] = (*m)[9]; \
    (at)[1] = (*m)[10]; \
    (at)[2] = (*m)[11]; \
}
#define PIECE(shape_, n) \
    if (is_in_view(((Piece *)shape_)[n].wide, ((Piece *)shape_)[n].deep)) share_06023208(((Piece *)shape_)[n].shape);
#define PART_HARMS(n) \
    { \
        Body *b = t->part[n]; \
\
        b->place.c = 6; \
        b->place.d = 30; \
        if (by) { \
            long *from = by; \
\
            b->place.at[0] = from[0]; \
            b->place.at[1] = from[1]; \
            b->place.at[2] = from[2]; \
        } else { \
            b->place.at[0] = 0; \
            b->place.at[1] = 0; \
            b->place.at[2] = 0; \
        } \
    } \
    if (1) { \
        t->part[n]->is_hit = 0; \
        t->part[n]->tests = 1; \
    }
#define FROM_LARGE \
    p->at[0] = m->at[0]; \
    p->at[1] = m->at[1]; \
    p->at[2] = m->at[2];
#define GO \
    m->at[0] += m->speed[0]; \
    m->at[1] += m->speed[1]; \
    m->at[2] += m->speed[2];
#define SPEED \
    m->speed[0] += m->pull[0]; \
    m->speed[1] += m->pull[1]; \
    m->speed[2] += m->pull[2];
/* one leg of its way: so long, so fast */
#define LEG(n, wait_, x, y, z) \
    case n: \
        t->left = wait_; \
        m->speed[0] = x; \
        y \
        m->speed[2] = z; \
        t->leg++; \
    case n + 1: \
        if (--t->left <= 0) t->leg++;
#define LEVEL m->speed[1] = 0;
#define TORN(z, y, x) \
    rotate_top_z(TURNS(z)[t->torn_picture]); \
    rotate_top_y(TURNS(y)[t->torn_picture]); \
    rotate_top_x(TURNS(x)[t->torn_picture]);
#define WHERE_SHOTS(from) \
    transform_0601F2BC(from, at, top_matrix); \
    transform_0601F224(at, t->seen, ram_0607FD10);
#define WHERE_MOUTH \
    WHERE(at) \
    transform_0601F224(at, t->mouth, ram_0607FD10);
/* it can be hit, and aimed at, in seven places */
#define HIT_PLACES(balls, aims) \
    m = top_matrix; \
    transform_0601F2BC(balls[0].at, at, m); \
    add_to_layer(t->part[0], at); \
    PART_HARMS(0) \
    set_sphere(t->part[0], at, balls[0].radius); \
    for (i = 1; i < 7; i++) { \
        transform_0601F2BC(balls[i].at, at, m); \
        PART_HARMS(i) \
        set_sphere(t->part[i], at, balls[i].radius); \
        transform_0601F224(at, t->places[i], ram_0607FD10); \
    } \
    for (i = 0; i < t->targets; i++) { \
        transform_0601F2BC(balls[aims[i]].at, at, m); \
        add_target(t, t->places[aims[i]], &t->can_be_shot[aims[i]], 0, at); \
    }
#define AHEAD(shape) \
    push_matrix(); \
    translate_top_x(-2000); \
    translate_top_y(6763); \
    translate_top_z(TURNS(0x2c29f8)[t->picture]); \
    rotate_top_z(130); \
    PIECE(shape, 1) \
    pop_matrix(); \
    push_matrix(); \
    translate_top_x(-1398); \
    translate_top_y(7895); \
    translate_top_z(241); \
    rotate_top_z(TURNS(0x2c2a34)[t->picture]); \
    PIECE(shape, 2) \
    pop_matrix(); \
    push_matrix(); \
    translate_top_x(2000); \
    translate_top_y(6763); \
    translate_top_z(241); \
    rotate_top_z(TURNS(0x2c2ae8)[t->picture]); \
    PIECE(shape, 3) \
    pop_matrix(); \
    push_matrix(); \
    translate_top_x(1398); \
    translate_top_y(7895); \
    translate_top_z(241); \
    rotate_top_z(TURNS(0x2c2b24)[t->picture]); \
    PIECE(shape, 4) \
    pop_matrix();
#define MOUTH(shape, turns) \
    if (t->is_on == 1) { \
        if (t->open < 17) t->open++; \
    } else { \
        if (t->open > 0) t->open--; \
    } \
    push_matrix(); \
    translate_top_x(-756); \
    translate_top_y(-914); \
    rotate_top_z(((short *)turns)[t->open]); \
    PIECE(shape, 10) \
    pop_matrix(); \
    push_matrix(); \
    translate_top_x(756); \
    translate_top_y(-914); \
    rotate_top_z(((short *)turns + t->open)[18]); \
    PIECE(shape, 11) \
    pop_matrix(); \
    pop_matrix();
#define BEHIND(shape) \
    push_matrix(); \
    translate_top_x(-4154); \
    translate_top_y(3141); \
    translate_top_z(-3157); \
    rotate_top_y(TURNS(0x2c2a70)[t->picture]); \
    PIECE(shape, 5) \
    pop_matrix(); \
    push_matrix(); \
    translate_top_x(-2885); \
    translate_top_y(4758); \
    translate_top_z(-3157); \
    rotate_top_y(TURNS(0x2c2aac)[t->picture]); \
    PIECE(shape, 6) \
    pop_matrix(); \
    push_matrix(); \
    translate_top_x(2885); \
    translate_top_y(4758); \
    translate_top_z(-3157); \
    rotate_top_y(TURNS(0x2c2b60)[t->picture]); \
    PIECE(shape, 7) \
    pop_matrix(); \
    push_matrix(); \
    translate_top_x(4154); \
    translate_top_y(3141); \
    translate_top_z(-3157); \
    rotate_top_y(TURNS(0x2c2b9c)[t->picture]); \
    PIECE(shape, 8) \
    pop_matrix();
#define DRAW_LARGE(shape, balls, aims, shots, turns) { \
    Course *c = (Course *)t->place; \
    Matrix *m; \
    long at[3]; \
    long by[3]; \
    int i; \
\
    by[0] = c->speed[0] - ram_0607FB7C[0]; \
    by[1] = c->speed[1] - ram_0607FB7C[1]; \
    by[2] = c->speed[2] - ram_0607FB7C[2]; \
    rotate_top_y(t->angle[1]); \
    PIECE(shape, 0) \
    HIT_PLACES(balls, aims) \
    AHEAD(shape) \
    push_matrix(); \
    translate_top_y(-1179); \
    translate_top_z(321); \
    WHERE_SHOTS(shots) \
    PIECE(shape, 12) \
    pop_matrix(); \
    push_matrix(); \
    translate_top_y(-3032); \
    translate_top_z(-375); \
    WHERE_MOUTH \
    PIECE(shape, 9) \
    MOUTH(shape, turns) \
    BEHIND(shape) \
}
int is_in_view(long wide, long deep);
void share_06023208(void *shape);
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void rotate_top_x(short angle);
void rotate_top_y(short angle);
void rotate_top_z(short angle);
extern Matrix ram_0607FD10, ram_0607FCE0;
void transform_0601F224(long *v, long *to, Matrix m);
void step_0609CE48(Task *t);
void step_0609D0F4(Task *t);
void step_0609CDB0(Task *t);
void step_0609D3B6(Task *t);
void step_060AB606(Falling *t);
void step_060AAEEC(Large *t);

/* the sounds that go on as long as something does */
void step_060A8B08(Hums *t)
{
    long *on = t->is_on;

    switch (t->step) {
    case 0:
        ram_0604AF20.is_there = 3;
        ram_0604AF20.on[0] = 0;
        ram_0604AF20.on[1] = 0;
        ram_0604AF20.on[2] = 0;
        t->step++;
    case 1:
        HUM(ram_0604AF20.on[0], 14)
        HUM(ram_0604AF20.on[1], 15)
        HUM(ram_0604AF20.on[2], 22)
        break;
    }
}

/* the large one itself: comes, is shot to pieces, falls and sinks */
void step_060A8C9C(Large *t)
{
    Course *m = (Course *)t->place;
    Coming *from = t->from;
    int i;

    switch (t->step) {
    case 0:
        ram_06082940[0].shown++;
        ram_0604AF20.on[1]++;
        t->counted = 1;
        m->at[0] = from->at[0];
        m->at[1] = from->at[1];
        m->at[2] = from->at[2];
        t->angle[1] = from->angle[1];
        new_bodies(7, t->part);
        t->part[0]->place.group = 2;
        add_child((void *)0, t->part[0]);
        for (i = 1; i < 7; i++) add_child(t->part[0], t->part[i]);
        t->life = 210;
        t->orders = from->orders;
        t->step++;
    case 1:
        if (ram_0607CF48.number == from->when) t->step = 4;
        from->act(t);
        if (t->part[0]->is_hit) {
            long *hit;
            Flash *s;
            Puff *p;

            for (i = 1; i < 7; i++) {
                if (t->part[i]->is_hit) {
                    hit = t->part[i]->touched;
                    break;
                }
            }
            switch (t->part[i]->hit.c) {
            case 0:
                t->life -= 6;
                break;
            case 6:
                t->life -= 30;
                break;
            }
            s = (Flash *)add_task(t, step_0601D070);
            s->at[0] = hit[0];
            s->at[1] = hit[1];
            s->at[2] = hit[2];
            p = (Puff *)add_task(t, step_0609CE48);
            transform_0601F224(hit, p->at, ram_0607FCE0);
            PLAY(18, 127)
        }
        step_060AAEEC(t);
        push_matrix();
        translate_top(m->at);
        from->draw(t);
        pop_matrix();
        show_on_radar(m->at, 375);
        if (++t->picture >= 30) t->picture = 0;
        if (t->life <= 0) {
            if (t->counted == 1) {
                ram_06082940[0].gone++;
                ram_0604AF20.on[1]--;
                ram_0604AF20.on[2]++;
                t->counted = 2;
            }
            if (ram_0607CF48.number >= from->until) t->step = 2;
            if (++t->age >= 18) {
                Puff *p = (Puff *)add_task(t, step_0609D0F4);

                FROM_LARGE
                t->age = 0;
            }
        }
        if (t->is_torn == 1) t->torn_picture++;
        break;
    case 2: {
        Parted *p = (Parted *)add_task(t, step_0609CDB0);

        p->at[0] = m->at[0];
        p->at[1] = m->at[1];
        p->at[2] = m->at[2];
        p->speed[0] = m->speed[0];
        p->speed[1] = m->speed[1];
        p->speed[2] = m->speed[2];
        PLAY(19, 127)
        m->pull[0] = 0;
        m->pull[1] = -6;
        m->pull[2] = 0;
        t->age = 0;
        for (i = 0; i < 7; i++) t->can_be_shot[i] |= 2;
        t->step++;
    }
    case 3:
        if (m->at[1] < 0) {
            Puff *p = (Puff *)add_task(t, step_0609D3B6);

            p->at[0] = m->at[0];
            p->at[1] = 0;
            p->at[2] = m->at[2];
            PLAY(20, 127)
            t->step = 4;
        }
        SPEED
        GO
        if (++t->age >= 6) {
            Puff *p = (Puff *)add_task(t, step_0609D0F4);

            FROM_LARGE
            t->age = 0;
        }
        push_matrix();
        translate_top(m->at);
        rotate_top_y(t->angle[1]);
        {
            long *move = (long *)0x2c2bd8;
            long parts = 0, places = 0, depths = 0;

            draw_0602374C((void *)0x2c1668, &move, t->picture, &parts, &places, &depths);
        }
        pop_matrix();
        break;
    case 4:
        switch (t->counted) {
        case 1:
            ram_0604AF20.on[1]--;
            break;
        case 2:
            ram_0604AF20.on[2]--;
            break;
        }
        free_bodies_of(7, t->part);
        t->routine = 0;
        break;
    }
}

/* two ways to come, leg by leg */
void go_060A91AA(Large *t)
{
    Course *m = (Course *)t->place;

    switch (t->leg) {
    case 0:
        t->left = 146;
        t->targets = 3;
        m->speed[0] = -210;
        m->speed[1] = 0;
        m->speed[2] = -560;
        t->leg++;
    case 1:
        if (--t->left <= 0) t->leg++;
        GO
        break;
    LEG(2, 73, 0, LEVEL, -805)
        GO
        break;
    LEG(4, 36, -419, LEVEL, -1399)
        GO
        break;
    LEG(6, 36, -349, LEVEL, -699)
        GO
        break;
    LEG(8, 73, 35, LEVEL, -350)
        GO
        break;
    LEG(10, 73, 35, LEVEL, -490)
        GO
        break;
    LEG(12, 36, -419, LEVEL, -1119)
        GO
        break;
    LEG(14, 36, 559, LEVEL, -1259)
        GO
        break;
    LEG(16, 73, 0, LEVEL, -770)
        GO
        break;
    LEG(18, 36, -1259, LEVEL, -699)
        SPEED
        GO
        t->angle[1] += 18;
        break;
    case 20:
        t->left = 36;
        m->speed[0] = -2449;
        m->speed[1] = 0;
        m->speed[2] = -1399;
        t->leg++;
    case 21:
        GO
        break;
    }
}

void go_060A94E4(Large *t)
{
    Course *m = (Course *)t->place;
    int i;

    switch (t->leg) {
    case 0:
        t->targets = 2;
        t->left = 36;
        m->speed[0] = 139;
        m->speed[1] = 0;
        m->speed[2] = -1049;
        t->leg++;
    case 1:
        if (--t->left <= 0) t->leg++;
        GO
        break;
    LEG(2, 36, 349, , -699)
        GO
        break;
    LEG(4, 36, -279, , -1679)
        GO
        break;
    LEG(6, 36, -209, , -1469)
        GO
        break;
    case 8:
        t->targets = 4;
        t->left = 26;
        m->speed[0] = 142;
        m->speed[2] = -972;
        t->leg++;
    case 9:
        if (--t->left <= 0) t->leg++;
        GO
        break;
    case 10:
        t->is_torn = 1;
        t->left = 84;
        m->speed[0] = -437;
        m->speed[2] = -1016;
        t->leg++;
    case 11:
        if (--t->left <= 0) t->leg++;
        GO
        break;
    LEG(12, 72, 170, , -1051)
        GO
        break;
    case 14: {
        Falling *s;

        PLAY(20, 127)
        s = (Falling *)add_task(t, step_060AB606);
        s->course.at[0] = m->at[0];
        s->course.at[1] = m->at[1];
        s->course.at[2] = m->at[2];
        s->course.speed[0] = m->speed[0] = 170;
        s->course.speed[1] = m->speed[1] = -192;
        s->course.speed[2] = m->speed[2] = 0;
        s->course.pull[0] = m->pull[0] = 0;
        s->course.pull[1] = m->pull[1] = -6;
        s->course.pull[2] = m->pull[2] = 0;
        t->step = 3;
        for (i = 0; i < 7; i++) t->can_be_shot[i] |= 2;
        t->leg++;
    }
    case 15:
        break;
    }
}

/* up and down */
void sway_060A97CC(Large *t)
{
    t->targets = 4;
    t->place[1] += ((long *)0x200000)[(t->left += 113) & 4095] >> 8;
}

void draw_060A9804(Large *t)
{
    DRAW_LARGE(0x2c1668, ram_060C3000, ram_060C3070, ram_060C3098, ram_060C30A4)
}

/* the same, which is torn apart */
void draw_060A9F30(Large *t)
{
    Course *c = (Course *)t->place;
    Matrix *m;
    long at[3];
    long by[3];
    int i;

    by[0] = c->speed[0] - ram_0607FB7C[0];
    by[1] = c->speed[1] - ram_0607FB7C[1];
    by[2] = c->speed[2] - ram_0607FB7C[2];
    if (t->is_torn == 1) {
        TORN(0x2c4130, 0x2c3eb2, 0x2c3c34)
        PIECE(0x2c1668, 0)
    } else {
        rotate_top_y(t->angle[1]);
        PIECE(0x2c1668, 0)
    }
    HIT_PLACES(ram_060C30EC, ram_060C315C)
    AHEAD(0x2c1668)
    push_matrix();
    translate_top_y(-1179);
    translate_top_z(321);
    if (t->is_torn == 1) {
        TORN(0x2c323c, 0x2c2fbe, 0x2c2d40)
        WHERE_SHOTS(ram_060C3184)
        PIECE(0x2c1668, 12)
    } else {
        WHERE_SHOTS(ram_060C3184)
        PIECE(0x2c1668, 12)
    }
    pop_matrix();
    push_matrix();
    translate_top_y(-3032);
    translate_top_z(-375);
    if (t->is_torn == 1) {
        TORN(0x2c39b6, 0x2c3738, 0x2c34ba)
        WHERE_MOUTH
        PIECE(0x2c1668, 9)
    } else {
        WHERE_MOUTH
        PIECE(0x2c1668, 9)
    }
    MOUTH(0x2c1668, ram_060C3190)
    BEHIND(0x2c1668)
}

void draw_060AA804(Large *t)
{
    DRAW_LARGE(0x2c23e4, ram_060C31D8, ram_060C3248, ram_060C3270, ram_060C327C)
}

/* its orders: each is how long to wait, and what to shoot how many times how often; it ends where no more is to be shot */
void step_060AAEEC(Large *t)
{
    switch (t->phase) {
    case 0:
        t->wait = *((long *)t->orders)++;
        t->shoot = (void (*)(Large *))*((long *)t->orders)++;
        t->count = *((long *)t->orders)++;
        t->between = *((long *)t->orders)++;
        t->phase++;
    case 1:
        if (--t->wait <= 0) {
            if (t->count-- > 0) {
                t->shoot(t);
                t->wait = t->between;
            } else {
                t->phase = 0;
            }
            break;
        }
    }
}

void shoot_060AAFAA(Large *t)
{
    Thrown *s;

    THROW(step_0601CAFC)
    FROM_IT
    s->pace = 512;
}

void shoot_060AB014(Large *t)
{
    Thrown *s;

    THROW(step_0601CD10)
    FROM_IT
    s->pace = 512;
    s->unknown_ec = 0;
    s->unknown_f0 = 20;
}

void shoot_060AB08C(Large *t)
{
    Thrown *s;

    THROW(step_0601C944)
    FROM_IT
    s->pace = 896;
}

void shoot_060AB0F8(Large *t)
{
    Thrown *s;

    THROW(step_0601C79C)
    FROM_IT
    s->by[0] = ram_0607FB70[0] - t->seen[0] >> 7;
    s->by[1] = (ram_0607FB70[1] - t->seen[1] >> 6) + 76;
    s->by[2] = (ram_0607FB70[2] - t->seen[2] >> 6) + 51;
}

void shoot_060AB1A8(Large *t)
{
    Thrown *s;

    THROW(step_0601C79C)
    FROM_IT
    s->by[0] = ram_0607FB70[0] - t->seen[0] >> 6;
    s->by[1] = ram_0607FB70[1] - t->seen[1] >> 6;
    s->by[2] = (ram_0607FB70[2] - t->seen[2] >> 6) - 166;
}

void start_060AB240(Large *t)
{
    t->is_on = 1;
}

void stop_060AB264(Large *t)
{
    t->is_on = 0;
}

void send_060AB26C(Large *t)
{
    SEND(go_060AC990, 7)
}

void count_060AB2AE(Large *t)
{
    t->phase++;
}

void shoot_060AB2CC(Large *t)
{
    Thrown *s;
    short angle;

    PLAY(17, 127)
    s = (Thrown *)add_task(t, step_0601B890);
    s->by[0] = -791;
    angle = (10 - t->count) * 113 - 796;
    s->by[1] = (short)((unsigned long)(((long *)0x200000)[angle & 4095] * 2434) >> 16) + t->speed[1];
    s->by[2] = (short)((unsigned long)(((long *)0x201000)[angle & 4095] * 2434) >> 16);
    s->at[0] = t->seen[0];
    s->at[1] = t->seen[1];
    s->at[2] = t->seen[2];
    s->shape = (void *)0x2c45d8;
}

void shoot_060AB390(Large *t)
{
    Thrown *s;
    short angle;

    THROW(step_0601B890)
    s->by[0] = 1280;
    angle = (10 - t->count) * 113 - 796;
    s->by[1] = (short)((unsigned long)(SINES->sine[angle & 4095] * 2217) >> 16) + t->speed[1];
    s->by[2] = (short)((unsigned long)(SINES->cosine[angle & 4095] * 2217) >> 16);
    FROM_IT
    s->shape = (void *)0x2c45d8;
}

void shoot_060AB458(Large *t)
{
    Thrown *s;
    short angle;
    int a;

    THROW(step_0601B890)
    angle = (10 - t->count) * 113 - 796;
    a = angle;
    s->by[1] = (short)((unsigned long)(SINES->sine[a & 4095] * 2560) >> 16) + t->speed[1];
    s->by[2] = (short)((unsigned long)(SINES->cosine[a & 4095] * 2560) >> 16);
    FROM_IT
    s->shape = (void *)0x2c45d8;
}

void send_060AB528(Large *t)
{
    SEND(go_060AD2E6, 5)
}

void send_060AB56A(Large *t)
{
    SEND(go_060AD410, 5)
}

void send_060AB5C4(Large *t)
{
    SEND(go_060AD536, 5)
}

/* what is left of it: down to the water, with smoke behind it */
void step_060AB606(Falling *t)
{
    Trail *s;

    switch (t->step) {
    case 0:
        s = (Trail *)add_task(t, step_0601B340);
        s->pictures = ram_060C32C4;
        s->left = 22;
        s->at = t->course.at;
        t->step++;
    case 1:
        if (t->course.at[1] <= 0) t->routine = 0;
        t->course.speed[0] += t->course.pull[0];
        t->course.speed[1] += t->course.pull[1];
        t->course.speed[2] += t->course.pull[2];
        t->course.at[0] += t->course.speed[0];
        t->course.at[1] += t->course.speed[1];
        t->course.at[2] += t->course.speed[2];
        break;
    }
}

int is_past_060AB6A6(Target *t)
{
    if (t->far > 256) return 1;
    if (t->body.is_hit != 0) return 1;
    if (t->at[1] <= 0) {
        t->next_step = 0;
        return 2;
    }
    return 0;
}

void splash_060AB6D8(Target *t)
{
    Splash *s;

    PLAY(24, 127)
    s = (Splash *)add_task(t, step_060AB726);
    s->at[0] = t->at[0];
    s->at[1] = t->at[1];
    s->at[2] = t->at[2];
    t->routine = 0;
}

void step_060AB726(Splash *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060C344C;
        m->moments = p;
        m->count = 4;
        m->left = p->time;
        m->now = 0;
        m->mode = 139;
        m->colour = 0xf16c;
        m->unknown_01 = 0;
        t->step++;
    case 1:
        push_matrix();
        translate_top(at);
        draw_moving_nearer(m, 0);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}

#define HERE { \
    Matrix *m = top_matrix; \
\
    seen[0] = (*m)[9]; \
    seen[1] = (*m)[10]; \
    seen[2] = (*m)[11]; \
}
#define PUT \
    push_matrix(); \
    translate_top(t->at); \
    rotate_top_zxy(t->angle);
#define DRAW(how) \
    if (seen[2] < 0x15e00) { \
        long *move = (long *)how, parts = 0, places = 0, depths = 0; \
\
        draw_0602374C((void *)0x2c9cec, &move, t->now, &parts, &places, &depths); \
    } else if (is_in_view(*(long *)0x2ca0f0, *(long *)0x2ca0ec)) { \
        share_06023208((void *)0x2ca0c4); \
    }

void step_060AB7DC(Standing8 *t)
{
    Spot *s = t->stand;
    long seen[3];
    int n;

    if (ram_0607CF48.number == s->until) {
        t->step = 3;
        return;
    }
    switch (t->step) {
    case 0:
        t->at[0] = s->at[0];
        t->at[1] = s->at[1];
        t->at[2] = s->at[2];
        t->angle[0] = s->angle[0];
        for (n = 0; n < 8; n++) {
            t->places[n][0] = t->at[0] + ram_060C34A8[n].by[0];
            t->places[n][1] = t->at[1] + ram_060C34A8[n].by[1];
            t->places[n][2] = t->at[2] + ram_060C34A8[n].by[2];
        }
        t->angle[1] = s->angle[1];
        t->angle[2] = s->angle[2];
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->life[0] = 90;
        t->step++;
    case 1:
        if (t->body.is_hit != 0) {
            switch (t->body.hit.c) {
            case 0:
                t->life[0] -= 6;
                break;
            case 6:
                t->life[0] -= 30;
                break;
            }
            if (t->life[0] <= 0) {
                {
                    Trail *s;

                    s = (Trail *)add_task(t, step_0601B340);
                    s->pictures = ram_060C3508;
                    s->left = 14;
                    s->at = t->at;
                }
                {
                    Puff *s;

                    s = (Puff *)add_task(t, break_0601B748);
                    s->at[0] = t->at[0];
                    s->at[1] = t->at[1];
                    s->at[2] = t->at[2];
                }
                PLAY(20, 127)
                t->now = 0;
                t->step = 2;
                for (n = 0; n < 8; n++) t->can_be_shot[n] |= 2;
            } else {
                long *at = t->body.touched;
                Flash *s;

                s = (Flash *)add_task(t, step_0601D070);
                s->at[0] = at[0];
                s->at[1] = at[1];
                s->at[2] = at[2];
                PLAY(18, 127)
            }
        }
        PUT
        HERE
        add_to_layer(&t->body, seen);
        HARMS(&t->body, 4, 0, (long *)0)
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_sphere(&t->body, seen, 5120);
        for (n = 0; n < 8; n++) add_target(t, t->places[n], &t->can_be_shot[n], 0, seen);
        DRAW(0x2ca1f0)
        pop_matrix();
        show_on_radar(t->at, 374);
        if ((t->now & 15) == 0) PLAY(25, 127)
        if (++t->now >= 40) t->now = 0;
        break;
    case 2:
        PUT
        HERE
        DRAW(0x2ca4a8)
        pop_matrix();
        if (t->now < 59) t->now++;
        break;
    case 3:
        t->routine = 0;
        break;
    }
}

/* where it is seen from is never set: what was on the stack decides which of the two it is */
void step_060ABCCC(Standing8 *t)
{
    Spot *s = t->stand;
    long seen[3];

    if (ram_0607CF48.number == s->until) {
        t->step = 3;
        return;
    }
    switch (t->step) {
    case 0:
        t->at[0] = s->at[0];
        t->at[1] = s->at[1];
        t->at[2] = s->at[2];
        t->angle[0] = s->angle[0];
        t->angle[1] = s->angle[1];
        t->angle[2] = s->angle[2];
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->step++;
    case 1:
        PUT
        if (is_in_view(*(long *)0x2ca894, *(long *)0x2ca890)) {
            if (seen[2] < 38400) share_06023208((void *)0x2ca868);
            else share_06023208((void *)0x2caaa4);
        }
        pop_matrix();
        break;
    case 2:
        PUT
        share_06023208((void *)0x2ca868);
        pop_matrix();
        break;
    case 3:
        t->routine = 0;
        break;
    }
}

#define IS_ON(p) (p)[0] > -512 && (p)[0] < 512 && (p)[1] > -512 && (p)[1] < 512
/* two lines of light, in twenty shades one after the other */
void step_060ABDF4(Streak *t)
{
    Streaks *s = t->at;
    long seen[4][3];
    short flat[4][2];
    Matrix *m;
    int n;

    if (ram_0607CF48.number == s->until) t->routine = 0;
    m = top_matrix;
    for (n = 0; n < 4; n++) {
        transform_0601F2BC(s->at[n], seen[n], m);
        project(seen[n], flat[n]);
    }
    if (seen[0][2] > 0 && IS_ON(flat[0]) && IS_ON(flat[1])) draw_shaded_line((Flat *)flat[0], seen[0][2], 0x8244, &ram_060C3658[t->age >> 2]);
    if (seen[2][2] > 0 && IS_ON(flat[2]) && IS_ON(flat[3])) draw_shaded_line((Flat *)flat[2], seen[2][2], 0x8244, &ram_060C3658[t->age >> 2]);
    if (++t->age >= 20) t->age = 0;
}

/* one of a list: it goes when its time has come, or when it is hit */
void step_060ABF9C(Standing *t)
{
    Puff *p;
    Motion *m = (Motion *)t->at;

    switch (t->step) {
    case 0:
        {
            Stand *s = t->stand;

            m->at[0] = s->at[0];
            m->at[1] = s->at[1];
            m->at[2] = s->at[2];
            t->angle[0] = s->angle[0];
            t->angle[1] = s->angle[1];
            t->angle[2] = s->angle[2];
            t->look = s->look;
            t->when = s->when;
            t->step++;
        }
    case 1:
        ram_06082940->shown++;
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->step++;
    case 2:
        if (ram_0607CF48.number == t->when) t->step = 5;
        if (t->body.is_hit != 0) {
            ram_06082940->gone++;
            t->step = 3;
        }
        t->look(t);
        push_matrix();
        translate_top(m->at);
        rotate_top_zxy(t->angle);
        draw_060AC134(t);
        pop_matrix();
        show_on_radar(m->at, 374);
        break;
    case 3:
        PUFF(step_0601B678)
        PUFF(break_0601B748)
        PLAY(19, 127)
        t->step = 5;
        break;
    case 4:
        break;
    case 5:
        t->routine = 0;
        break;
    }
}

void draw_060AC134(Standing *t)
{
    long *at = t->at;
    long seen[3];

    {
        Matrix *m = top_matrix;

        seen[0] = (*m)[9];
        seen[1] = (*m)[10];
        seen[2] = (*m)[11];
    }
    add_to_layer(&t->body, seen);
    HARMS(&t->body, 4, 30, (long *)0)
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_sphere(&t->body, seen, 1920);
    add_target(t, at, &t->can_be_shot, 0, seen);
    if (is_in_view(*(long *)0x2d83b0, *(long *)0x2d83ac)) {
        if (seen[2] < 12800) share_06023208((void *)0x2d8384);
        else share_06023208((void *)0x2d8558);
    }
}
