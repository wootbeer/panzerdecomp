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
typedef struct Large {
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    long unknown_14[2], turn;   /* 1C */
    struct Order *orders;       /* 20 */
    long phase;                 /* 24 */
    long wait;                  /* 28 */
    void (*shoot)(struct Large *t);     /* 2C */
    long count, between;        /* 30 */
    long place[3];              /* 38 */
    long speed[3];              /* 44 */
    char unknown_50[92];
    long seen[3];               /* AC */
    char unknown_b8[109];
    char is_on;                 /* 125 */
    char unknown_126[14], unknown_134;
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

/* up and down */
void sway_060A97CC(Large *t)
{
    t->unknown_134 = 4;
    t->place[1] += ((long *)0x200000)[(t->turn += 113) & 4095] >> 8;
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
        }
        break;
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

    THROW(step_0601B890)
    angle = (10 - t->count) * 113 - 796;
    s->by[1] = (short)((unsigned long)(SINES->sine[angle & 4095] * 2560) >> 16) + t->speed[1];
    s->by[2] = (short)((unsigned long)(SINES->cosine[angle & 4095] * 2560) >> 16);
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
