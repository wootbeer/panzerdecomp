/* 0609FA68: a foe that goes around in a rectangle, or past the dragon, as its list says, until it is shot or the way is at an end */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { long at[3], speed[3], unknown_18[4], pull[3]; } Flight;
struct Foe;
typedef struct {
    long at[3];
    short angle[3], until;              /* 0C */
    void (*go)(struct Foe *t), (*act)(struct Foe *t);   /* 14 */
} Start;
typedef struct Foe {
    TASK
    Task *parent;
    Start *from;                        /* 14 */
    long leg, left;                     /* 18 */
    long unknown_20[2];
    Flight flight;                      /* 28 */
    long unknown_5c;
    short angle[3], unknown_66;         /* 60 */
    Body body;                          /* 68 */
    short flags, unknown_ea[3];         /* E8 */
    short life, unknown_f2;             /* F0 */
    long is_counted;                    /* F4 */
} Foe;
typedef struct { TASK Task *parent; long at[3]; } Puff;
typedef struct { TASK Task *parent; long unknown_14[21], at[3]; } Spark;
extern long ram_0604AF24;               /* how many foes there are */
void step_0601D070(Task *t);
void step_0601B678(Task *t);
void break_0601B748(Task *t);
int is_struck_060A0A10(Foe *t);
void draw_0609FC14(Foe *t);

#define WAIT if (--t->left <= 0) t->leg++;
#define GO \
    f->at[0] += f->speed[0]; \
    f->at[1] += f->speed[1]; \
    f->at[2] += f->speed[2];
#define SPEED_UP \
    f->speed[0] += f->pull[0]; \
    f->speed[1] += f->pull[1]; \
    f->speed[2] += f->pull[2];

void step_0609FA68(Foe *t)
{
    Flight *f = &t->flight;
    Start *from = t->from;

    switch (t->step) {
    case 0:
        ram_06082940[0].shown++;
        f->at[0] = from->at[0];
        f->at[1] = from->at[1];
        f->at[2] = from->at[2];
        t->angle[0] = from->angle[0];
        t->angle[1] = from->angle[1];
        t->angle[2] = from->angle[2];
        t->life = 6;
        t->body.place.group = 2;
        add_child(0, &t->body);
        ram_0604AF24++;
        t->is_counted = 1;
        t->step++;
    case 1:
        if (ram_0607CF48.number == from->until) t->step = 4;
        if (is_struck_060A0A10(t) == 1) t->step = 2;
        from->go(t);
        from->act(t);
        push_matrix();
        translate_top(f->at);
        rotate_top_y(t->angle[1]);
        draw_0609FC14(t);
        pop_matrix();
        show_on_radar(f->at, 0x176);
        break;
    case 2:
        {
            Puff *p = (Puff *)add_task(t, step_0601B678);

            p->at[0] = f->at[0];
            p->at[1] = f->at[1];
            p->at[2] = f->at[2];
            p = (Puff *)add_task(t, break_0601B748);
            p->at[0] = f->at[0];
            p->at[1] = f->at[1];
            p->at[2] = f->at[2];
        }
        PLAY(19, 127)
        t->step = 4;
        break;
    case 3:
        break;
    case 4:
        if (t->is_counted == 1) ram_0604AF24--;
        t->routine = 0;
        break;
    }
}

void draw_0609FC14(Foe *t)
{
    long at[3];
    long *place = t->flight.at;

    {
        Matrix *m = top_matrix;

        at[0] = (*m)[9];
        at[1] = (*m)[10];
        at[2] = (*m)[11];
    }
    add_to_layer(&t->body, at);
    HARMS(&t->body, 4, 30, (long *)0)
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_sphere(&t->body, at, 0x780);
    add_target(t, place, &t->flags, 0, at);
    if (is_in_view(*(long *)0x2a0e4c, *(long *)0x2a0e48)) {
        if (at[2] < 0x3200) share_06023208((void *)0x2a0e20);
        else share_06023208((void *)0x2a1114);
    }
}

/* there, a quarter turn, back, half a turn, and so on */
#define AROUND(way, turn) \
    Flight *f = &t->flight; \
\
    switch (t->leg) { \
    case 0: \
        t->left = 14; \
        f->speed[0] = -(way); \
        f->speed[1] = 0; \
        t->leg++; \
    case 1: \
        WAIT \
        GO \
        break; \
    case 2: \
        t->left = 20; \
        t->leg++; \
    case 3: \
        WAIT \
        t->angle[1] += turn; \
        break; \
    case 4: \
        t->left = 14; \
        f->speed[0] = way; \
        t->leg++; \
    case 5: \
        WAIT \
        GO \
        break; \
    case 6: \
        t->left = 40; \
        t->leg++; \
    case 7: \
        WAIT \
        t->angle[1] -= turn; \
        break; \
    case 8: \
        t->left = 14; \
        t->leg++; \
    case 9: \
        WAIT \
        GO \
        break; \
    case 10: \
        t->left = 20; \
        t->leg++; \
    case 11: \
        WAIT \
        t->angle[1] += turn; \
        break; \
    case 12: \
        t->left = 14; \
        f->speed[0] = -(way); \
        t->leg++; \
    case 13: \
        if (--t->left <= 0) t->leg = 0; \
        GO \
        break; \
    }

void go_0609FCF4(Foe *t)
{
    AROUND(192, 102)
}

void go_0609FE88(Foe *t)
{
    AROUND(-192, -102)
}

/* to the dragon's side, and around it in four bends of 20 pictures */
void go_060A001C(Foe *t)
{
    Flight *f = &t->flight;
    long *by = ram_0607FB7C;

    switch (t->leg) {
    case 0:
        t->left = 20;
        f->speed[0] = (ram_0607CF48.at[0] - f->at[0] - 0xf00) / 20 + 0x100;
        f->speed[1] = 0;
        f->speed[2] = (ram_0607FB70[2] - f->at[2] + 0x2800) / 20 + by[2] - 0x100;
        f->pull[0] = 0;
        f->pull[1] = 0;
        f->pull[2] = -12;
        t->leg++;
    case 1:
        WAIT
        SPEED_UP
        GO
        break;
    case 2:
        t->left = 20;
        f->speed[0] = 0x100;
        f->speed[2] = by[2] - 0x200;
        f->pull[0] = -12;
        f->pull[2] = 12;
        t->leg++;
    case 3:
        WAIT
        SPEED_UP
        GO
        break;
    case 4:
        t->left = 20;
        f->speed[0] = 0;
        f->speed[2] = by[2] - 0x100;
        f->pull[0] = -12;
        f->pull[2] = 0;
        t->leg++;
    case 5:
        WAIT
        SPEED_UP
        GO
        break;
    case 6:
        t->left = 20;
        f->speed[0] = -128;
        f->speed[2] = by[2] - 128;
        f->pull[0] = -12;
        f->pull[2] = 0;
        t->leg++;
    case 7:
        WAIT
        SPEED_UP
        GO
        break;
    case 8:
        t->left = 20;
        f->speed[0] = -0x180;
        f->speed[2] = by[2] - 128;
        f->pull[0] = 0;
        f->pull[2] = -12;
        t->leg++;
    case 9:
        WAIT
        SPEED_UP
        GO
        break;
    case 10:
        t->leg++;
        break;
    case 11:
        GO
        break;
    }
}

/* straight on, and then it turns where it is and isn't counted any more */
#define ONCE(time, x, z) \
    Flight *f = &t->flight; \
\
    switch (t->leg) { \
    case 0: \
        t->left = time; \
        f->speed[0] = x; \
        f->speed[1] = 0; \
        f->speed[2] = z; \
        t->leg++; \
    case 1: \
        WAIT \
        GO \
        break; \
    case 2: \
        t->left = 60; \
        ram_0604AF24--; \
        t->is_counted = 0; \
        t->leg++; \
    case 3: \
        WAIT \
        t->angle[1] -= 34; \
        break; \
    }

void go_060A029C(Foe *t)
{
    ONCE(146, 437, 0)
}

void go_060A0338(Foe *t)
{
    ONCE(109, 0, -466)
}

void go_060A03C8(Foe *t)
{
    ONCE(109, 12, -517)
}

void nothing_060A0462(Foe *t)
{
}
