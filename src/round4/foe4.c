/* 060A0D18: one that comes up to a height */
#include "foe.h"
typedef struct {
    TASK
    Task *parent;
    long time;                          /* 14 */
    long at[3];                         /* 18 */
    short angle[2];                     /* 24 */
    long unknown_28;
    Body body;                          /* 2C */
} Aimer;
extern long ram_0604BF20;               /* how many of them are aiming */
extern short ram_0607FB08[], ram_060C3960[4];
void step_060A1006(Aimer *t), aim_060A1238(Aimer *t);
void draw_060A295C(Vector *ends, short look);
long square_root(long x);
#define STOP(n) { \
    Sound *s = &sounds[first_sound--]; \
    s->what = n; \
    s->side = 2; \
    s->volume = 0; \
    sounds[first_sound].what = -1; \
}
#define SIGNED(a) (((a) & 4095) >= 2048 ? ((a) & 4095) + -4096 : (a) & 4095)
#define TURN_TO(x, to, by) \
    if (SIGNED((to) - (x)) < 0) { \
        if (SIGNED((to) - (x) + by) >= 0) (x) = (to); \
        else (x) -= by; \
    } else { \
        if (SIGNED((to) - (x) - by) <= 0) (x) = (to); \
        else (x) += by; \
    }
#define LENGTH(v) square_root(fixed_mul((v)[0], (v)[0]) + fixed_mul((v)[1], (v)[1]) + fixed_mul((v)[2], (v)[2]))
void shoot_060A04C4(Task *t, long *at, long speed, Turn *angle);

int is_up_060A0D18(Flyer *t, long y)
{
    if (t->at[1] < y) {
        t->at[1] = y;
        t->old_at[1] = y;
        ((Falls *)t)->unknown_e8 = 0;
        ((Falls *)t)->pull[1] = 0;
        t->speed[1] = 0;
        return 1;
    }
    return 0;
}

void init_060A0D42(Flyer *t)
{
    int n;

    START_FLYER(0x2d1764, 0, 1, 2)
    ram_06082940->shown++;
}

void init_060A0DB0(Flyer *t)
{
    int n;

    START_FLYER(0x2d1d88, 0, 1, 2)
    ram_06082940->shown++;
}

void step_060A0E0A(Flyer *t)
{
    CAN_BE_HIT(30, 1536)
    show_on_radar(t->at, 374);
}

void hit_060A0EB0(Flyer *t)
{
    GONE_IF_HIT
}

void break_060A0F00(Flyer *t)
{
    Burst *p;
    Motion *m = (Motion *)t->old_at;

    PUFF(Burst, p, step_0601B678, t->at)
    p->speed[0] = m->speed[0];
    p->speed[1] = m->speed[1];
    p->speed[2] = m->speed[2];
    PUFF(Burst, p, break_0601B748, m->at)
    PLAY(22, 127)
    t->routine = 0;
    ram_06082940->gone++;
}

void follow_060A0F84(Flyer *t)
{
    Motion *m = (Motion *)t->old_at;

    m->at[0] = ((Flyer *)t->parent)->at[0];
    m->at[1] = ((Flyer *)t->parent)->at[1] + 384;
    m->at[2] = ((Flyer *)t->parent)->at[2];
}

int is_level_060A0FC4(Flyer *t, long d)
{
    if (abs(ram_0607FB70[1] - t->at[1]) < d) return 1;
    return 0;
}

void add_060A0FF6(Flyer *t)
{
    Task *p = add_task(t, step_060A1006);
}

/* it aims a beam at the dragon for 70 frames and shoots along it, and once more after that */
#define GIVE_UP \
    if (t->parent->routine == 0) { \
        t->step = 3; \
        if (--ram_0604BF20 == 0) STOP(19) \
        return; \
    } \
    t->at[0] = ((Flyer *)t->parent)->at[0]; \
    t->at[1] = ((Flyer *)t->parent)->at[1]; \
    t->at[2] = ((Flyer *)t->parent)->at[2]; \
    aim_060A1238(t);
void step_060A1006(Aimer *t)
{
    switch (t->step) {
    case 0:
        t->time = 0;
        t->body.place.group = 4;
        add_child(0, &t->body);
        PLAY(19, 127)
        ram_0604BF20++;
        t->step++;
    case 1:
        GIVE_UP
        if (++t->time > 70) {
            shoot_060A04C4((Task *)t, t->at, 1280, (Turn *)t->angle);
            t->time = 0;
            t->step++;
        }
        break;
    case 2:
        GIVE_UP
        if (++t->time > 4) {
            if (--ram_0604BF20 == 0) STOP(19)
            shoot_060A04C4((Task *)t, t->at, 1600, (Turn *)t->angle);
            t->time = 0;
            t->step++;
        }
        break;
    case 3:
        t->routine = 0;
        break;
    }
    if (ram_0607FB08[0] < 0) {
        STOP(19)
        ram_0604BF20 = 0;
    }
}

/* it turns towards the dragon by 51 a frame, and the beam gets longer for 40 */
void aim_060A1238(Aimer *t)
{
    Vector ends[2];
    Vector *e = ends;
    Vector d;
    short a[3];
    long n;
    Matrix *m;

    d[0] = ram_0607FB70[0] - t->at[0];
    d[1] = ram_0607FB70[1] - t->at[1];
    d[2] = ram_0607FB70[2] - t->at[2];
    n = LENGTH(d) * (t->time < 40 ? t->time : 40) / 40;
    angles_of(d, a);
    TURN_TO(t->angle[0], a[0], 51)
    TURN_TO(t->angle[1], a[1], 51)
    push_matrix();
    translate_top(t->at);
    rotate_top_y(t->angle[1]);
    rotate_top_x((short)-t->angle[0]);
    m = top_matrix;
    e[0][0] = (*m)[9];
    e[0][1] = (*m)[10];
    e[0][2] = (*m)[11];
    translate_top_z(n);
    m = top_matrix;
    e[1][0] = (*m)[9];
    e[1][1] = (*m)[10];
    e[1][2] = (*m)[11];
    pop_matrix();
    draw_060A295C(ends, ram_060C3960[t->time & 3]);
    add_to_layer(&t->body, e[1]);
    HARMS(&t->body, 0, 0, (long *)0)
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_line(&t->body, e[1], e[0]);
}
