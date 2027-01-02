/* 0609A804, 0609CC14-0609D86E: what flies along its way and shoots, what flies past and shoots, and what comes down in front of the dragon, turns, and dives at it */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#define DEPTH (*(long *)((char *)top_matrix + 44))
typedef struct { long at[3], speed[3], more[4], push[3]; } Flight;
typedef struct {
    TASK
    Task *parent;
    long unknown_14, stage, time;       /* 14 */
    Flight flight;                      /* 20 */
    long unknown_54;
    short angle[4];                     /* 58 */
    Body body;                          /* 60 */
    long away;                          /* E0: how far before the dragon: when it passes it is heard */
    short flags;                        /* E4 */
} Diver;
typedef struct { long at[3]; short round; long speed[3], time; short turn; long time_left; short first_wait, wait, shots; } Plan;
typedef struct {
    TASK
    Task *parent;
    Plan *plan;                         /* 14 */
    long stage, time;
    struct { long at[3], speed[3]; } flight;
    long unknown_38[9];
    short angle[2];                     /* 5C */
    Body body;                          /* 60 */
    long unknown_e0, away;
    short wait, shots;                  /* E8 */
    short flags;                        /* EC */
} Raider;
typedef struct { TASK Task *parent; long at[3], speed[3]; } Smoke;
typedef struct { TASK long unknown_10[3], at[3], speed[3]; } Fired;
extern long ram_0607FB84[];
void share_06023408(void *shape, long shade);
int is_in_view(long width, long depth);
long shade_0609C96A(long depth);
void angles_of(long *v, short *to);
void step_0601B678(Smoke *t), break_0601B748(Smoke *t);
void step_0601BFFC(Fired *t);
long fixed_mul(long a, long b), square_root(long x), fixed_mul_div(long a, long b, long c);

/* it is heard as it passes the dragon, either way */
#define HEARD(t, f) \
    if (t->away == 0) t->away = ram_0607FB70[2] - f->at[2]; \
    else if (t->away > 0) { \
        t->away = ram_0607FB70[2] - f->at[2]; \
        if (t->away < 0) PLAY(13, 127) \
    } else { \
        t->away = ram_0607FB70[2] - f->at[2]; \
        if (t->away > 0) PLAY(13, 127) \
    }

/* it falls, and is then drawn forward faster and faster */
#define COMES \
    case 0: \
        f->speed[0] = 0; \
        f->speed[1] = -640; \
        f->speed[2] = 0; \
        f->push[0] = 0; \
        f->push[1] = 0; \
        f->push[2] = 19; \
        t->time = 30; \
        t->stage++; \
    case 1: \
        if (--t->time <= 0) t->stage++; \
        ADD(f->speed, f->push) \
        ADD(f->at, f->speed) \
        break;

/* where it is, what it can hit, and how it is drawn */
#pragma inline(part_can_hit)
static void part_can_hit(Body *b, int kind, int power, long *from)
{
    switch (kind) {
    case 0:
        b->place.c = 4;
        break;
    case 1:
        b->place.c = 6;
        break;
    case 2:
        b->place.c = 8;
        break;
    }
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

#define IS_SHOWN(turns) \
    HEARD(t, f) \
    push_matrix(); \
    translate_top(f->at); \
    turns; \
    { \
        Matrix *m = top_matrix; \
 \
        seen[0] = (*m)[9]; \
        seen[1] = (*m)[10]; \
        seen[2] = (*m)[11]; \
    } \
    add_to_layer(&t->body, seen); \
    part_can_hit(&t->body, 0, 30, 0); \
    t->body.is_hit = 0; \
    t->body.tests = 1; \
    set_sphere(&t->body, seen, 0x780); \
    add_target(t, f->at, &t->flags, 0, seen); \
    if (is_in_view(*(long *)0x29a680, *(long *)0x29a67c)) { \
        if (DEPTH > 0x3c00) share_06023408((void *)0x29a804, shade_0609C96A(DEPTH)); \
        else share_06023408((void *)0x29a654, shade_0609C96A(DEPTH)); \
    } \
    pop_matrix(); \
    show_on_radar(f->at, 0x176);

/* it flies past as its plan says, and fires ahead a few times */
#define LENGTH(v) square_root(fixed_mul((v)[0], (v)[0]) + fixed_mul((v)[1], (v)[1]) + fixed_mul((v)[2], (v)[2]))
void step_0609CC14(Raider *t)
{
    Plan *plan = t->plan;
    Flight *f = (Flight *)&t->flight;
    long at[3];
    long *seen = at;

    switch (t->step) {
    case 0:
        ram_06082940->shown++;
        COPY(f->at, plan->at)
        t->angle[0] = 0;
        t->body.place.group = 2;
        add_child((char)0, &t->body);
        t->stage = 0;
        t->time = 0;
        t->wait = plan->first_wait;
        t->shots = plan->shots;
        t->away = 0;
        t->step++;
    case 1:
        if (ram_0607CF48.number == plan->round) t->routine = 0;
        if (t->body.is_hit == 0) {
            if (t->shots > 0) {
                if (--t->wait <= 0) {
                    Fired *p;
                    long n;

                    PLAY(15, 127)
                    p = (Fired *)add_task(t, step_0601BFFC);
                    COPY(p->at, f->at)
                    at[0] = f->speed[0] << 4;
                    at[1] = f->speed[1] << 4;
                    at[2] = f->speed[2] << 4;
                    n = LENGTH(at);
                    p->speed[0] = fixed_mul_div(f->speed[0], 0x3800, n);
                    p->speed[1] = fixed_mul_div(f->speed[1], 0x3800, n);
                    p->speed[2] = fixed_mul_div(f->speed[2], 0x3800, n);
                    t->wait = plan->wait;
                    t->shots--;
                }
            }
            switch (t->stage) {
            case 0:
                COPY(f->speed, plan->speed)
                t->time = plan->time;
                t->stage++;
            case 1:
                if (--t->time <= 0) t->stage++;
                ADD(f->at, f->speed)
                break;
            case 2:
                t->time = plan->time_left;
                t->stage++;
            case 3:
                if (--t->time <= 0) t->routine = 0;
                t->angle[0] += plan->turn;
                ADD(f->at, f->speed)
                break;
            }
            IS_SHOWN(rotate_top_z(t->angle[0]))
        } else {
            ram_06082940->gone++;
            t->step = 4;
        }
        break;
    case 4: {
        Smoke *p = (Smoke *)add_task(t, step_0601B678);

        COPY(p->at, f->at)
        COPY(p->speed, f->speed)
        p = (Smoke *)add_task(t, break_0601B748);
        COPY(p->at, f->at)
        PLAY(14, 127)
        t->routine = 0;
        break;
    }
    case 5:
        break;
    }
}

/* it goes along with the dragon in six stretches, one of several ways, and shoots when its plan says */
typedef struct { long what; short wait; } Shot;
typedef struct { char first_wait; long at[3]; short round; long way; Shot *shots; } Route;
typedef struct {
    TASK
    Task *parent;
    Route *route;                       /* 14 */
    long stage, time;
    Flight flight;                      /* 20 */
    long unknown_54;
    short angle[4];                     /* 58 */
    Body body;                          /* 60 */
    char first_wait;                    /* E0 */
    Shot *shots;                        /* E4 */
    short wait;                         /* E8 */
    short flags;                        /* EA */
} Rover;
typedef struct { TASK long unknown_10, *kind, unknown_18, at[3], speed[3], unknown_34[12], size; } Thrown;
extern long ram_060BCEEC[][4], ram_060BCF0C[][4];
void rotate_top_zxy(short *v);
void step_0601B890(Thrown *t);
#define GOES ADD(f->at, f->speed) f->at[2] += ram_0607FB7C[2];
#define GOES_ROUND if (--t->time <= 0) t->stage++; ADD(f->speed, f->push) GOES
void step_0609A804(Rover *t)
{
    Route *route = t->route;
    Flight *f = &t->flight;
    long seen[6];

    switch (t->step) {
    case 0:
        ram_06082940->shown++;
        t->first_wait = route->first_wait;
        f->at[2] = route->at[2];
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->step++;
    case 1:
        f->at[2] += ram_0607FB7C[2];
        if (t->first_wait-- > 0) break;
        f->at[0] = route->at[0];
        f->at[1] = route->at[1];
        t->stage = 0;
        t->shots = route->shots;
        if (t->shots) t->wait = t->shots->wait;
        t->step++;
    case 2:
        if (ram_0607CF48.number == route->round) {
            t->routine = 0;
            return;
        }
        if (t->body.is_hit == 0) {
            switch (t->stage) {
            case 0:
                f->speed[0] = ram_060BCEEC[route->way][0];
                f->speed[1] = 0;
                f->speed[2] = 0x188;
                t->time = 85;
                t->stage++;
            case 1:
                if (--t->time <= 0) t->stage++;
                GOES
                break;
            case 2:
                f->speed[0] = ram_060BCEEC[route->way][1];
                f->speed[2] = 0x260;
                f->push[0] = ram_060BCF0C[route->way][0];
                f->push[1] = 0;
                f->push[2] = -18;
                t->time = 16;
                t->stage++;
            case 3:
                GOES_ROUND
                break;
            case 4:
                f->speed[0] = 0;
                f->speed[2] = 0xa0;
                f->push[0] = ram_060BCF0C[route->way][1];
                f->push[2] = -5;
                t->time = 32;
                t->stage++;
            case 5:
                GOES_ROUND
                break;
            case 6:
                f->speed[0] = ram_060BCEEC[route->way][2];
                f->speed[2] = 0;
                f->push[0] = ram_060BCF0C[route->way][2];
                f->push[2] = -5;
                t->time = 32;
                t->stage++;
            case 7:
                GOES_ROUND
                break;
            case 8:
                f->speed[0] = 0;
                f->speed[2] = -320;
                f->push[0] = ram_060BCF0C[route->way][3];
                f->push[2] = -80;
                t->time = 16;
                t->stage++;
            case 9:
                GOES_ROUND
                break;
            case 10:
                f->speed[0] = ram_060BCEEC[route->way][3];
                f->speed[2] = -749;
                t->time = 85;
                t->stage++;
            case 11:
                if (--t->time <= 0) t->routine = 0;
                GOES
                break;
            }
            angles_of(f->speed, t->angle);
            push_matrix();
            translate_top(f->at);
            rotate_top_zxy(t->angle);
            {
                Matrix *m = top_matrix;

                seen[0] = (*m)[9];
                seen[1] = (*m)[10];
                seen[2] = (*m)[11];
            }
            add_to_layer(&t->body, seen);
            part_can_hit(&t->body, 0, 30, 0);
            t->body.is_hit = 0;
            t->body.tests = 1;
            set_sphere(&t->body, seen, 0x780);
            add_target(t, f->at, &t->flags, 0, seen);
            if (is_in_view(*(long *)0x29a058, *(long *)0x29a054)) {
                if (seen[2] < 0x3200) share_06023408((void *)0x29a02c, shade_0609C96A(DEPTH));
                else share_06023408((void *)0x29a200, shade_0609C96A(DEPTH));
            }
            pop_matrix();
            show_on_radar(f->at, 0x176);
            {
                Shot *shot = t->shots;

                if (shot == 0) break;
                if (shot->what == 2) break;
            }
            if (--t->wait < 0) {
                PLAY(15, 127)
                switch (t->shots->what) {
                case 0: {
                    Thrown *p = (Thrown *)add_task(t, step_0601B890);

                    p->kind = (long *)0x234008;
                    COPY(p->at, f->at)
                    p->speed[0] = f->speed[0] << 1;
                    p->speed[1] = f->speed[1] << 1;
                    p->speed[2] = (f->speed[2] << 1) + ram_0607FB7C[2];
                    break;
                }
                case 1: {
                    Thrown *p = (Thrown *)add_task(t, step_0601B890);

                    p->kind = (long *)0x234068;
                    p->size = 0x200;
                    COPY(p->at, f->at)
                    break;
                }
                }
                t->shots++;
                t->wait = t->shots->wait;
            }
        } else {
            ram_06082940->gone++;
            t->step = 3;
        }
        break;
    case 3: {
        Smoke *p = (Smoke *)add_task(t, step_0601B678);

        COPY(p->at, f->at)
        p = (Smoke *)add_task(t, break_0601B748);
        COPY(p->at, f->at)
        PLAY(14, 127)
        t->routine = 0;
        break;
    }
    case 4:
        break;
    }
}

void step_0609D0CE(Diver *t)
{
    Flight *f = &t->flight;
    long at[3];
    long *seen = at;

    switch (t->step) {
    case 0:
        t->body.place.group = 2;
        add_child((char)0, &t->body);
        ram_06082940->shown++;
        t->away = 0;
        t->step++;
    case 1:
        if (t->body.is_hit == 0) {
            switch (t->stage) {
            COMES
            case 2:
                f->speed[0] = (ram_0607FB70[0] - f->at[0]) / 40;
                f->speed[1] = (ram_0607FB70[1] - f->at[1]) / 40;
                f->speed[2] = (ram_0607FB70[2] - f->at[2]) / 40;
                angles_of(f->speed, t->angle);
                t->angle[0] -= 0x1c7;
                f->speed[2] += ram_0607FB84[0];
                t->time = 160;
                t->stage++;
            case 3:
                if (--t->time <= 0) t->routine = 0;
                ADD(f->at, f->speed)
                break;
            }
            IS_SHOWN(rotate_top_y(t->angle[1]); rotate_top_x(t->angle[0]))
        } else {
            Smoke *p = (Smoke *)add_task(t, step_0601B678);

            COPY(p->at, f->at)
            p = (Smoke *)add_task(t, break_0601B748);
            COPY(p->at, f->at)
            PLAY(14, 127)
            ram_06082940->gone++;
            t->routine = 0;
        }
        break;
    }
}

/* the same, but it also fires at the dragon as it dives */
void step_0609D480(Diver *t)
{
    Flight *f = &t->flight;
    long at[3];
    long *seen = at;

    switch (t->step) {
    case 0:
        t->body.place.group = 2;
        add_child((char)0, &t->body);
        ram_06082940->shown++;
        t->away = 0;
        t->step++;
    case 1:
        if (t->body.is_hit == 0) {
            switch (t->stage) {
            COMES
            case 2:
                {
                    Fired *p = (Fired *)add_task(t, step_0601BFFC);

                    COPY(p->at, f->at)
                    p->speed[0] = (ram_0607FB70[0] - f->at[0]) / 22;
                    p->speed[1] = (ram_0607FB70[1] - f->at[1]) / 22;
                    p->speed[2] = (ram_0607FB70[2] - f->at[2]) / 22;
                    f->speed[0] = p->speed[0] >> 1;
                    f->speed[1] = p->speed[1] >> 1;
                    f->speed[2] = p->speed[2] >> 1;
                }
                angles_of(f->speed, t->angle);
                t->angle[0] -= 0x1c7;
                f->speed[2] += ram_0607FB84[0];
                t->time = 160;
                t->stage++;
            case 3:
                if (--t->time <= 0) t->routine = 0;
                ADD(f->at, f->speed)
                break;
            }
            IS_SHOWN(rotate_top_y(t->angle[1]); rotate_top_x(t->angle[0]))
        } else {
            Smoke *p = (Smoke *)add_task(t, step_0601B678);

            COPY(p->at, f->at)
            COPY(p->speed, f->speed)
            p = (Smoke *)add_task(t, break_0601B748);
            COPY(p->at, f->at)
            PLAY(14, 127)
            ram_06082940->gone++;
            t->routine = 0;
        }
        break;
    }
}

/* it comes up from behind, goes half round to one side and back, and goes on ahead, and shoots now and then */
typedef struct { long at[3]; short round; long way, rise; short first_wait, wait, shots; } Loop;
typedef struct { long at[3], speed[3], far; short turn[2], by[3]; long push[3]; } Looped;
typedef struct {
    TASK
    Task *parent;
    Loop *loop;                         /* 14 */
    long stage, time;
    Looped flight;                      /* 20 */
    long unknown_54;
    short angle[4];                     /* 58 */
    Body body;                          /* 60 */
    short picture, wait, shots;         /* E0 */
    long away, unknown_ec;              /* E8 */
    short flags;                        /* F0 */
} Looper;
typedef struct { TASK long unknown_10[3], at[3], unknown_28[15], size; } Shell;
extern short ram_060C1E84[], ram_060C1E88[];
void step_0601C352(Shell *t);
void draw_0609CA46(void *a, void *b, short picture, long c, long d);
#define SINES ((struct { long sine[1024], cosine[4096]; } *)0x200000)
#define SINE(a) SINES->sine[(a) & 0xfff]
#define COSINE(a) SINES->cosine[(a) & 0xfff]
#define ROUND(op) \
    if (--t->time <= 0) t->stage++; \
    f->turn[0] += f->by[1]; \
    f->turn[1] += f->by[2]; \
    f->speed[1] = fixed_mul(f->far, SINE(f->turn[0])); \
    flat = fixed_mul(f->far, COSINE(f->turn[0])); \
    f->speed[0] = fixed_mul(flat, SINE(f->turn[1])); \
    f->speed[2] = fixed_mul(flat, COSINE(f->turn[1])); \
    ADD(f->at, f->speed) \
    f->at[1] += loop->rise; \
    f->at[2] += ram_0607FB84[0]; \
    t->angle[1] = f->turn[1]; \
    t->angle[2] op f->by[2]; \
    break;
void step_0609E37C(Looper *t)
{
    Loop *loop = t->loop;
    Looped *f = &t->flight;
    long seen[6];
    long flat;

    switch (t->step) {
    case 0:
        ram_06082940->shown++;
        COPY(f->at, loop->at)
        t->angle[0] = 0;
        t->angle[1] = -0x800;
        t->angle[2] = 0;
        t->body.place.group = 2;
        add_child((char)0, &t->body);
        t->stage = 0;
        t->picture = 0;
        t->shots = loop->shots;
        t->wait = loop->first_wait;
        t->away = 0;
        t->step++;
    case 1:
        if (ram_0607CF48.number == loop->round) {
            t->routine = 0;
            return;
        }
        if (t->body.is_hit == 0) {
            if (t->shots > 0) {
                if (--t->wait <= 0) {
                    Shell *p;

                    PLAY(15, 127)
                    p = (Shell *)add_task(t, step_0601C352);
                    p->size = 0x200;
                    COPY(p->at, f->at)
                    t->shots--;
                    t->wait = loop->wait;
                }
            }
            switch (t->stage) {
            case 0:
                f->speed[0] = 0;
                f->speed[1] = 0;
                f->speed[2] = ram_0607FB84[0] - 811;
                f->push[0] = 0;
                f->push[1] = 0;
                f->push[2] = 5;
                t->time = 88;
                t->stage++;
            case 1:
                if (--t->time <= 0) t->stage++;
                ADD(f->speed, f->push)
                ADD(f->at, f->speed)
                break;
            case 2:
                f->far = 0x160;
                f->turn[0] = 0;
                f->turn[1] = -0x800;
                f->by[0] = 0;
                f->by[1] = 0;
                f->by[2] = ram_060C1E88[loop->way];
                t->time = 40;
                t->stage++;
            case 3:
                ROUND(-=)
            case 4:
                f->far = 0x160;
                f->turn[0] = 0;
                f->turn[1] = ram_060C1E84[loop->way];
                f->by[0] = 0;
                f->by[1] = 0;
                f->by[2] = ram_060C1E88[loop->way];
                t->time = 40;
                t->stage++;
            case 5:
                ROUND(+=)
            case 6:
                t->angle[1] = 0;
                f->speed[0] = 0;
                f->speed[1] = 0;
                f->speed[2] = ram_0607FB84[0] + 0x160;
                f->push[0] = 0;
                f->push[1] = 0;
                f->push[2] = 5;
                t->time = 88;
                t->stage++;
            case 7:
                if (--t->time <= 0) t->routine = 0;
                ADD(f->speed, f->push)
                ADD(f->at, f->speed)
                break;
            }
            HEARD(t, f)
            push_matrix();
            translate_top(f->at);
            rotate_top_y(t->angle[1]);
            rotate_top_z(t->angle[2]);
            {
                Matrix *m = top_matrix;

                seen[0] = (*m)[9];
                seen[1] = (*m)[10];
                seen[2] = (*m)[11];
            }
            add_to_layer(&t->body, seen);
            part_can_hit(&t->body, 0, 30, 0);
            t->body.is_hit = 0;
            t->body.tests = 1;
            set_sphere(&t->body, seen, 0x780);
            add_target(t, f->at, &t->flags, 0, seen);
            if (seen[2] < 0x3c00) draw_0609CA46((void *)0x29b160, (void *)0x29b504, t->picture, 0, 0);
            else if (is_in_view(*(long *)0x29b17c, *(long *)0x29b178)) share_06023408((void *)0x29b450, shade_0609C96A(DEPTH));
            pop_matrix();
            if (t->stage > 1) show_on_radar(f->at, 0x176);
            if (++t->picture >= 20) t->picture = 0;
        } else {
            ram_06082940->gone++;
            t->step = 2;
        }
        break;
    case 2: {
        Smoke *p = (Smoke *)add_task(t, step_0601B678);

        COPY(p->at, f->at)
        p = (Smoke *)add_task(t, break_0601B748);
        COPY(p->at, f->at)
        PLAY(14, 127)
        t->routine = 0;
        break;
    }
    case 3:
        break;
    }
}
