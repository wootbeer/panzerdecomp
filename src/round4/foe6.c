/* 060A2E84: the last kind, its shots, and what the lists of this episode call */
#include "foe.h"
extern void *ram_060C9510[];
extern long ram_060C9518[];
typedef struct {
    TASK
    Task *parent;
    long unknown_14;
    void *look;                         /* 18 */
    long at[3], by[3];                  /* 1C */
    long speed;                         /* 34 */
    short angle[2];                     /* 38 */
} Arrow;
void step_0601BFFC(Task *t);
/* the same product, called through a pointer: that alone exchanges the registers of its address and the table's */
#define MULTIPLY ((long (*)(long, long))fixed_mul)
#define START_SHOT(step, size, x, y) \
    s = (Arrow *)add_task(t, step); \
    s->at[0] = t->at[0]; \
    s->at[1] = t->at[1]; \
    s->at[2] = t->at[2]; \
    s->speed = size; \
    s->angle[0] = x; \
    s->angle[1] = y; \
    s->by[1] = MULTIPLY(s->speed, SINES->sine[s->angle[0] & 4095]); \
    n = MULTIPLY(s->speed, SINES->cosine[s->angle[0] & 4095]); \
    s->by[0] = MULTIPLY(n, SINES->sine[s->angle[1] & 4095]); \
    s->by[2] = MULTIPLY(n, SINES->cosine[s->angle[1] & 4095]); \
    s->by[0] += ram_0607CF48.speed[0]; \
    s->by[1] += ram_0607CF48.speed[1]; \
    s->by[2] += ram_0607CF48.speed[2];

void init_060A2E84(Flyer *t)
{
    int n;

    t->shape = (void *)0x2d5f5c;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = 0;
    t->life[0] = 1;
    t->can_be_shot = 1;
    t->body.place.group = 2;
    n = add_child(0, &t->body);
    ram_06082940->shown++;
}

void step_060A2ED0(Flyer *t)
{
    CAN_BE_HIT(32, 1024)
    show_on_radar(t->at, 374);
}

void hit_060A2F78(Flyer *t)
{
    GONE_IF_HIT
}

void break_060A2FC8(Flyer *t)
{
    Burst *p;
    Motion *m = (Motion *)t->old_at;

    PUFF(Burst, p, step_0601B678, m->at)
    PUFF(Burst, p, break_0601B748, m->at)
    PLAY(14, 127)
    t->routine = 0;
    ram_06082940->gone++;
}

/* the further away, the simpler its shape */
void draw_060A3054(Flyer *t)
{
    long *move;
    long parts, places, depths;
    short a[3];
    Matrix *m;
    int i;
    void **shape = ram_060C9510;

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
    for (i = 0; t->drawn_at[2] > ram_060C9518[i]; i++, shape++) ;
    t->shape = *shape;
    move = t->move;
    parts = 0;
    places = 0;
    depths = t->depths;
    draw_0602374C(t->shape, &move, t->now, &parts, &places, &depths);
    pop_matrix();
}

int is_near_060A3162(Flyer *t, long d, int axis)
{
    if (abs(t->at[axis] - (&ram_0607FB70[0])[axis]) < d) {
        PLAY(13, 127)
        return 1;
    }
    return 0;
}

/* it gets to the dragon's side in so many turns */
void go_060A31EE(Flyer *t, int n)
{
    t->speed[0] = (ram_0607FB70[0] - t->at[0]) / n;
}

void go_060A320A(Flyer *t, int n)
{
    t->speed[1] = (ram_0607FB70[1] - t->at[1]) / n;
}

void swing_060A323C(Flyer *t)
{
    short a = ((t->age >> 3) + t->time * 2 & 31) * 4096 >> 5;

    *(long *)&t->unknown_102[22] = fixed_mul(1280, SINES->sine[a & 4095]);
}

void go_060A328E(Flyer *t)
{
    GO_ON(t, t->done = 3)
}

void shoot_060A32C4(Flyer *t)
{
    Arrow *s;
    long n;

    START_SHOT(step_0601BFFC, 0xa00, -t->angle[0], t->angle[1])
    PLAY(15, 127)
}

void shoot_060A33DC(Flyer *t)
{
    Arrow *s = (Arrow *)add_task(t, step_0601BFFC);

    s->at[0] = t->old_at[0];
    s->at[1] = t->old_at[1];
    s->at[2] = t->old_at[2];
    s->speed = 1280;
    aim_06015100(s->at, ram_0607FB70, ram_0607FB7C);
}
