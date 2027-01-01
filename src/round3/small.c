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
typedef struct {
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    long now;                   /* 14 */
    long next_step;             /* 18 */
    long at[3];                 /* 1C */
    long by[2];                 /* 28 */
    long count;                 /* 30 */
    long unknown_34;
    long place[3];              /* 38 */
    long size[9];               /* 44 */
    long far;                   /* 68 */
    char unknown_6c[64];
    long seen[3];               /* AC */
    char unknown_b8[16];
    char stopped;               /* C8 */
    char unknown_c9[25];
    short angle;                /* E2 */
    void *look;                 /* E4 */
    char unknown_e8[61];
    char is_on;                 /* 125 */
} Large;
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
} Thrown;
#define SINES ((struct { long sine[1024], cosine[4096]; } *)0x200000)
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
extern long ram_060AC990[];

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
    Large *s;

    s = (Large *)add_task(t, step_060ABF9C);
    s->at[1] = t->place[0];
    s->at[2] = t->place[1] - 2560;
    s->by[0] = t->place[2];
    s->look = ram_060AC990;
    s->angle = ram_0607CF48.number + 7;
    s->step++;
}

void count_060AB2AE(Large *t)
{
    t->at[2]++;
}

void shoot_060AB2CC(Large *t)
{
    Thrown *s;
    short angle;

    PLAY(17, 127)
    s = (Thrown *)add_task(t, step_0601B890);
    s->by[0] = -791;
    angle = (10 - t->count) * 113 - 796;
    s->by[1] = (short)((unsigned long)(((long *)0x200000)[angle & 4095] * 2434) >> 16) + t->size[1];
    s->by[2] = (short)((unsigned long)(((long *)0x201000)[angle & 4095] * 2434) >> 16);
    s->at[0] = t->seen[0];
    s->at[1] = t->seen[1];
    s->at[2] = t->seen[2];
    s->shape = (void *)0x2c45d8;
}

int is_past_060AB6A6(Large *t)
{
    if (t->far > 256) return 1;
    if (t->stopped != 0) return 1;
    if (t->at[1] <= 0) {
        t->next_step = 0;
        return 2;
    }
    return 0;
}

void splash_060AB6D8(Large *t)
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
