/* 060932EC: one that flies, and shoots */
#include "foe.h"
typedef struct {
    TASK
    Task *parent;
    void *look;                         /* 14 */
    long unknown_18;
    long at[3], by[3];                  /* 1C */
    long speed;                         /* 34 */
    short angle[2];                     /* 38 */
} Arrow;
extern long ram_060B3898[];
long fixed_mul(long a, long b);
#define TABLE ((SineTable *)0x200000)
/* the same product, called through a pointer: that alone exchanges the registers of its address and the table's */
#define MULTIPLY ((long (*)(long, long))fixed_mul)
#define START_SHOT(size, x, y) \
    s = (Arrow *)add_task(t, step_0601B890); \
    s->at[0] = t->at[0]; \
    s->at[1] = t->at[1]; \
    s->at[2] = t->at[2]; \
    s->speed = size; \
    s->angle[0] = x; \
    s->angle[1] = y; \
    s->by[1] = MULTIPLY(s->speed, TABLE->sine[s->angle[0] & 4095]); \
    n = MULTIPLY(s->speed, TABLE->cosine[s->angle[0] & 4095]); \
    s->by[0] = MULTIPLY(n, TABLE->sine[s->angle[1] & 4095]); \
    s->by[2] = MULTIPLY(n, TABLE->cosine[s->angle[1] & 4095]); \
    s->by[0] += ram_0607CF48.speed[0]; \
    s->by[1] += ram_0607CF48.speed[1]; \
    s->by[2] += ram_0607CF48.speed[2];

void init_060932EC(Flyer *t)
{
    int n;

    t->shape = (void *)0x285fa8;
    START_FLYER(0, 1)
    ram_06082940->shown++;
    t->body.place.group = 2;
    n = add_child(0, &t->body);
}

void step_06093342(Flyer *t)
{
    WAIT
}

void step_06093390(Flyer *t)
{
    FLYER_CAN_BE_HIT(1280, t->speed)
}

void hit_06093440(Flyer *t)
{
    if (t->body.is_hit != 0 && t->body.hit.group == 1) GO_ON(t, t->done = 4)
}

/* far away, a simpler one */
void draw_0609347A(Flyer *t)
{
    short a[3];
    Matrix *m;

    TURNED(a)
    if (t->drawn_at[2] <= 0x6400) DRAW(0x285fa8, t->move, t->now)
    else DRAW(0x286158, 0, 0)
    pop_matrix();
}

void break_06093598(Flyer *t)
{
    Puff *p;

    PUFF(Puff, p, step_0601B678)
    PUFF(Puff, p, break_0601B748)
    PLAY(14, 127)
    ram_06082940->gone++;
    t->routine = 0;
}

/* a shot of the tenth kind, the way it looks */
void shoot_06093638(Flyer *t)
{
    Arrow *s;
    long n;

    START_SHOT(0xa00, -t->angle[0], t->angle[1])
    s->look = ram_060B3898;
    PLAY(15, 127)
}

void nothing_06093758(Flyer *t)
{
}
