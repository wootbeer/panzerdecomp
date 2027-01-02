/* 0609F038: a foe that stands and turns to the dragon; one that goes around in a rectangle, or past the dragon, as its list says, until it is shot or the way is at an end */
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
    long act, time;                     /* 20 */
    Flight flight;                      /* 28 */
    long unknown_5c;
    short angle[3], unknown_66;         /* 60 */
    Body body;                          /* 68 */
    short flags, unknown_ea[3];         /* E8 */
    short life[1], unknown_f2;          /* F0 */
    long is_counted;                    /* F4 */
} Foe;
typedef struct { TASK Task *parent; long at[3]; } Puff;
typedef struct { TASK Task *parent; long unknown_14[21], at[3]; } Spark;
extern long ram_0604AF24[1];            /* how many foes there are */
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

#define WHERE(to) \
    { \
        Matrix *m = top_matrix; \
 \
        to[0] = (*m)[9]; \
        to[1] = (*m)[10]; \
        to[2] = (*m)[11]; \
    }
/* where it starts, and turned how */
#define BEGIN_AT(to) \
    to[0] = from->at[0]; \
    to[1] = from->at[1]; \
    to[2] = from->at[2]; \
    t->angle[0] = from->angle[0]; \
    t->angle[1] = from->angle[1]; \
    t->angle[2] = from->angle[2];
/* fire, and what flies apart */
#define BURST(from_) \
    { \
        Puff *p = (Puff *)add_task(t, step_0601B678); \
 \
        p->at[0] = from_[0]; \
        p->at[1] = from_[1]; \
        p->at[2] = from_[2]; \
        p = (Puff *)add_task(t, break_0601B748); \
        p->at[0] = from_[0]; \
        p->at[1] = from_[1]; \
        p->at[2] = from_[2]; \
    } \
    PLAY(19, 127)
#define DRAW_FAR(wide, deep, near, far) \
    long at[3]; \
    long *place = t->flight.at; \
 \
    WHERE(at) \
    add_to_layer(&t->body, at); \
    HARMS(&t->body, 4, 30, (long *)0) \
    t->body.is_hit = 0; \
    t->body.tests = 1; \
    set_sphere(&t->body, at, 0x780); \
    add_target(t, place, &t->flags, 0, at); \
    if (is_in_view(*(long *)wide, *(long *)deep)) { \
        if (at[2] < 0x3200) share_06023208((void *)near); \
        else share_06023208((void *)far); \
    }

/* the first kind: it stands where its list says, turns to the dragon with what it has on it, and that no faster than it can */
typedef struct Turning {
    TASK
    Task *parent;
    Start *from;                        /* 14 */
    long leg, left;                     /* 18 */
    long act, time;                     /* 20 */
    Flight flight;                      /* 28 */
    long unknown_5c, beside[3];         /* 5C */
    short angle[3], unknown_72;         /* 6C */
    long gun[3];                        /* 74 */
    short turned, unknown_82;           /* 80 */
    Body body;                          /* 84 */
    short flags, life[1];               /* 104 */
    long is_counted;                    /* 108 */
} Turning;
typedef struct { TASK Task *parent; long unknown_14[2], at[3], speed[3], unknown_34[12], fast; } Thrown;
extern long ram_0607FD10[], ram_0607FC80[], ram_0607FBC0[];
int angles_of(long *v, short *angles);
void transform_0601F2BC(long *v, long *to, Matrix *m);
int is_struck_0609F9DC(Turning *t);
void draw_0609F374(Turning *t);
void step_0601C352(Task *t);
void step_0609D49C(Task *t);

/* so far is it to the other side: a turn as a number from -2048 to 2047 */
#define TURN_OF(a) ((n = (a) & 0xfff) >= 2048 ? n - 4096 : n)
#define TURN_NO_FASTER(than) \
    if (TURN_OF(angles[1] - t->turned) < 0) { \
        if (TURN_OF(angles[1] - t->turned + than) >= 0) t->turned = angles[1]; \
        else t->turned -= than; \
    } else { \
        if (TURN_OF(angles[1] - t->turned - than) <= 0) t->turned = angles[1]; \
        else t->turned += than; \
    }

void step_0609F038(Turning *t)
{
    Flight *f = &t->flight;
    Start *from = t->from;
    long by[3];
    short angles[4];
    int n;

    switch (t->step) {
    case 0:
        ram_06082940[0].shown++;
        f->at[0] = from->at[0];
        f->at[1] = from->at[1];
        f->at[2] = from->at[2];
        t->angle[0] = from->angle[0];
        t->angle[1] = from->angle[1];
        t->angle[2] = from->angle[2];
        t->life[0] = 6;
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->step++;
    case 1:
        if (ram_0607CF48.number == from->until) t->step = 4;
        if (is_struck_0609F9DC(t) == 1) t->step = 2;
        from->go((Foe *)t);
        by[0] = t->gun[0] - ram_0607FB70[0];
        by[1] = t->gun[1] - ram_0607FB70[1];
        by[2] = t->gun[2] - ram_0607FB70[2];
        angles_of(by, angles);
        TURN_NO_FASTER(34)
        by[0] = ram_0607FB70[0] - f->at[0];
        by[1] = ram_0607FB70[1] - f->at[1];
        by[2] = ram_0607FB70[2] - f->at[2];
        angles_of(by, angles);
        angles[1] -= t->angle[1];
        TURN_NO_FASTER(22)
        push_matrix();
        translate_top(f->at);
        rotate_top_y(t->angle[1]);
        draw_0609F374(t);
        pop_matrix();
        from->act((Foe *)t);
        show_on_radar(f->at, 0x176);
        break;
    case 2:
        BURST(f->at)
        t->step = 4;
        break;
    case 3:
        break;
    case 4:
        if (t->is_counted == 1) ram_0604AF24[0]--;
        t->routine = 0;
        break;
    }
}

void draw_0609F374(Turning *t)
{
    Flight *f = &t->flight;
    long at[3], seen[3];

    WHERE(at)
    transform_0601F2BC((long *)0x2a04bc, seen, top_matrix);
    transform_0601F224(seen, t->gun, ram_0607FD10);
    add_to_layer(&t->body, at);
    HARMS(&t->body, 4, 30, (long *)0)
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_sphere(&t->body, at, 0x780);
    add_target(t, f->at, &t->flags, 0, at);
    if (is_in_view(*(long *)0x2a04a8, *(long *)0x2a04a4)) {
        if (at[2] < 0x3200) {
            share_06023208((void *)0x2a046c);
            push_matrix();
            translate_top((long *)0x2a04bc);
            rotate_top_y(t->turned);
            share_06023208((void *)0x2a047c);
            pop_matrix();
        } else share_06023208((void *)0x2a0748);
    }
}

/* how each comes up */
typedef struct { long unknown_00, count; } Foes;
extern Foes ram_0604AF20;

void go_0609F4B8(Turning *t)
{
    Flight *f = &t->flight;

    switch (t->leg) {
    case 0:
        t->left = 50;
        f->speed[0] = 0;
        f->speed[1] = 0;
        f->speed[2] = 512;
        ram_0604AF20.count++;
        t->is_counted = 1;
        t->leg++;
    case 1:
        WAIT
        GO
        break;
    case 2:
        ram_0604AF20.count--;
        t->is_counted = 0;
        t->leg++;
        break;
    }
}

void stay_0609F53C(Turning *t)
{
}

#define TRAIL_BEHIND(every) \
    if (!(t->left & every)) { \
        Puff *p = (Puff *)add_task(t, step_0609D49C); \
 \
        p->at[0] = f->at[0]; \
        p->at[1] = f->at[1]; \
        p->at[2] = f->at[2]; \
    }
void go_0609F540(Turning *t)
{
    Flight *f = &t->flight;

    switch (t->leg) {
    case 0:
        t->left = 40;
        f->speed[0] = 256;
        f->speed[1] = 0;
        f->speed[2] = -640;
        ram_0604AF20.count++;
        t->is_counted = 1;
        t->leg++;
    case 1:
        WAIT
        TRAIL_BEHIND(3)
        GO
        break;
    case 2:
        t->left = 20;
        f->speed[0] = -704;
        f->speed[1] = 0;
        f->speed[2] = -128;
        t->leg++;
    case 3:
        WAIT
        TRAIL_BEHIND(3)
        GO
        break;
    case 4:
        t->left = 10;
        f->speed[0] = -640;
        f->speed[1] = 0;
        f->speed[2] = -384;
        t->leg++;
    case 5:
        WAIT
        TRAIL_BEHIND(3)
        GO
        break;
    case 6:
        ram_0604AF20.count--;
        t->is_counted = 0;
        t->leg++;
        break;
    case 7:
        break;
    }
}

/* this one goes along with the dragon */
void go_0609F6D2(Turning *t)
{
    Flight *f = &t->flight;

    switch (t->leg) {
    case 0:
        t->left = 28;
        t->leg++;
    case 1:
        WAIT
        break;
    case 2:
        t->left = 104;
        transform_0601F224(f->at, t->beside, ram_0607FC80);
        ram_0604AF24[0]++;
        t->is_counted = 1;
        t->leg++;
    case 3:
        WAIT
        TRAIL_BEHIND(3)
        transform_0601F224(t->beside, f->at, ram_0607FBC0);
        break;
    case 4:
        break;
    }
}

void stay_0609F794(Turning *t)
{
}

void stay_0609F798(Turning *t)
{
}

void stay_0609F79C(Turning *t)
{
}

/* and how it shoots: again and again, or three times */
#define SHOOT_FAST(speed) \
    { \
        Thrown *p; \
 \
        PLAY(16, 127) \
        p = (Thrown *)add_task(t, step_0601C352); \
        p->at[0] = t->gun[0]; \
        p->at[1] = t->gun[1]; \
        p->at[2] = t->gun[2]; \
        p->fast = speed; \
    }
void act_0609F7A0(Turning *t)
{
    switch (t->act) {
    case 0:
        t->time = 30;
        t->act++;
    case 1:
        if (--t->time <= 0) t->act++;
        break;
    case 2:
        SHOOT_FAST(640)
        t->act = 0;
        break;
    }
}

void act_0609F830(Turning *t)
{
    switch (t->act) {
    case 0:
        t->time = 30;
        t->act++;
    case 1:
        if (--t->time <= 0) {
            SHOOT_FAST(576)
            t->act++;
        }
        break;
    case 2:
        t->time = 20;
        t->act++;
    case 3:
        if (--t->time <= 0) {
            SHOOT_FAST(576)
            t->act++;
        }
        break;
    case 4:
        t->time = 30;
        t->act++;
    case 5:
        if (--t->time <= 0) {
            SHOOT_FAST(576)
            t->act++;
        }
        break;
    }
}

void stay_0609F9D4(Turning *t)
{
}

void stay_0609F9D8(Turning *t)
{
}

/* whether it was shot down; if it was only hit, it flashes there */
#define STRUCK \
    if (t->body.is_hit) { \
        switch (t->body.hit.c) { \
        case 0: \
            t->life[0] -= 6; \
            break; \
        case 6: \
            t->life[0] -= 30; \
            break; \
        } \
        if (t->life[0] > 0) { \
            long *from = t->body.touched; \
            Spark *p = (Spark *)add_task(t, step_0601D070); \
 \
            p->at[0] = from[0]; \
            p->at[1] = from[1]; \
            p->at[2] = from[2]; \
        } else { \
            ram_06082940[0].gone++; \
            return 1; \
        } \
    } \
    return 0;

int is_struck_0609F9DC(Turning *t)
{
    STRUCK
}

void step_0609FA68(Foe *t)
{
    Flight *f = &t->flight;
    Start *from = t->from;

    switch (t->step) {
    case 0:
        ram_06082940[0].shown++;
        BEGIN_AT(f->at)
        t->life[0] = 6;
        t->body.place.group = 2;
        add_child(0, &t->body);
        ram_0604AF24[0]++;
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
        BURST(f->at)
        t->step = 4;
        break;
    case 3:
        break;
    case 4:
        if (t->is_counted == 1) ram_0604AF24[0]--;
        t->routine = 0;
        break;
    }
}

void draw_0609FC14(Foe *t)
{
    DRAW_FAR(0x2a0e4c, 0x2a0e48, 0x2a0e20, 0x2a1114)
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
        ram_0604AF24[0]--; \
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

/* the shots: a round one where it looks, one at the dragon, and one that follows */
typedef struct { TASK Task *parent; long *kind; long unknown_18, at[3], speed[3]; } Shot;
typedef struct { TASK Task *parent; long unknown_14[2], at[3]; long unknown_28[15], size; } Ball;
void step_0601B890(Task *t);
void step_0601C184(Task *t);
long fixed_mul(long a, long b);
#define SINE(a) ((long *)0x200000)[(a) & 0xfff]
#define COSINE(a) ((long *)0x201000)[(a) & 0xfff]
#define WAIT_TO_ACT(then) if (--t->time <= 0) then;
#define PUT(to) \
    to[0] = t->flight.at[0]; \
    to[1] = t->flight.at[1]; \
    to[2] = t->flight.at[2];
#define SHOOT(n, up) \
    { \
        Shot *p = (Shot *)add_task(t, step_0601B890); \
 \
        p->kind = (long *)0x234008; \
        PUT(p->at) \
        p->speed[0] = fixed_mul(n, SINE(t->angle[1])); \
        p->speed[1] = up; \
        p->speed[2] = fixed_mul(n, COSINE(t->angle[1])); \
    }
#define FOLLOW \
    { \
        Ball *p = (Ball *)add_task(t, step_0601C184); \
 \
        PUT(p->at) \
        p->size = 0x380; \
    }

/* two shots one after the other, again and again, until the dragon is past */
void act_060A0470(Foe *t)
{
    if (ram_0607FB70[2] - t->flight.at[2] < -0x3200) return;
    switch (t->act) {
    case 0:
        t->time = 146;
        t->act++;
    case 1:
        WAIT_TO_ACT(t->act++)
        break;
    case 2:
        PLAY(16, 127)
        t->time = 14;
        SHOOT(0x380, 0x100)
        t->act++;
    case 3:
        WAIT_TO_ACT(t->act++)
        break;
    case 4:
        PLAY(16, 127)
        t->time = 24;
        FOLLOW
        t->act++;
    case 5:
        WAIT_TO_ACT(t->act = 2)
    }
}

#define ACT(more) \
    if (ram_0607FB70[2] - t->flight.at[2] < -0x3200) return; \
    switch (t->act) { \
    case 0: \
        t->time = 109; \
        t->act++; \
    case 1: \
        WAIT_TO_ACT(t->act++) \
        break; \
    case 2: \
        PLAY(16, 127) \
        t->time = 10; \
        SHOOT(0x480, 0x180) \
        t->act++; \
    case 3: \
        WAIT_TO_ACT(t->act++) \
        break; \
    case 4: \
        PLAY(16, 127) \
        t->time = 20; \
        if (ram_0607FB70[2] - t->flight.at[2] < 0) { \
            Shot *p = (Shot *)add_task(t, step_0601B890); \
 \
            p->kind = (long *)0x234008; \
            PUT(p->at) \
            p->speed[0] = ((ram_0607FB70[0] - t->flight.at[0]) >> 6)more; \
            p->speed[1] = (ram_0607FB70[1] - t->flight.at[1]) >> 6; \
            p->speed[2] = (ram_0607FB70[2] - t->flight.at[2]) >> 6; \
        } else { \
            FOLLOW \
        } \
        t->act++; \
    case 5: \
        WAIT_TO_ACT(t->act = 2) \
    }

void act_060A0602(Foe *t)
{
    ACT()
}

void act_060A0808(Foe *t)
{
    ACT( - 38)
}

int is_struck_060A0A10(Foe *t)
{
    STRUCK
}

/* the second one waits until the dragon is near. It takes more, and it loses a part */
typedef struct Large {
    TASK
    Task *parent;
    Start *from;                        /* 14 */
    long leg, left;                     /* 18 */
    long act, time;                     /* 20 */
    long at[3];                         /* 28 */
    Flight flight;                      /* 34 */
    long unknown_68;
    short angle[3], unknown_72;         /* 6C */
    Body body;                          /* 74 */
    short flags, unknown_f6;            /* F4 */
    long is_near;                       /* F8 */
    short life[1], unknown_fe;          /* FC */
    long is_counted, has_lost;          /* 100 */
} Large;
extern short ram_0607CF56[1];
int is_struck_060A14B0(Large *t);
void draw_060A0C6C(Large *t);

void step_060A0AA4(Large *t)
{
    Start *from = t->from;

    switch (t->step) {
    case 0:
        ram_06082940[0].shown++;
        t->at[0] = from->at[0];
        t->at[1] = from->at[1];
        t->at[2] = from->at[2];
        t->angle[0] = from->angle[0];
        t->angle[1] = from->angle[1] - ram_0607CF56[0];
        t->angle[2] = from->angle[2];
        t->life[0] = 40;
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->step++;
    case 1:
        if (ram_0607CF48.number == from->until) t->step = 4;
        if (is_struck_060A14B0(t) == 1) t->step = 2;
        if (!t->is_near) {
            if (ram_0607FB70[2] - t->at[2] < 0x2d00) t->is_near = 1;
        }
        if (t->is_near) {
            from->go((Foe *)t);
            from->act((Foe *)t);
        }
        push_matrix();
        translate_top(t->at);
        rotate_top_zxy(t->angle);
        draw_060A0C6C(t);
        pop_matrix();
        show_on_radar(t->at, 0x176);
        break;
    case 2:
        BURST(t->at)
        t->step = 4;
        break;
    case 3:
        break;
    case 4:
        if (t->is_counted == 1) ram_0604AF24[0]--;
        t->routine = 0;
        break;
    }
}

void draw_060A0C6C(Large *t)
{
    long at[3];

    WHERE(at)
    add_to_layer(&t->body, at);
    HARMS(&t->body, 4, 30, (long *)0)
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_sphere(&t->body, at, 0x780);
    add_target(t, t->at, &t->flags, 0, at);
    if (is_in_view(*(long *)0x2a1888, *(long *)0x2a1884)) {
        if (at[2] < 0x6400) {
            share_06023208((void *)0x2a184c);
            push_matrix();
            translate_top((long *)0x2a189c);
            if (t->has_lost != 1) share_06023208((void *)0x2a185c);
            pop_matrix();
        } else {
            share_06023208((void *)0x2a1b70);
        }
    }
}

/* a part that comes off, and turns as it flies away */
typedef struct {
    TASK
    Task *parent;
    long unknown_14, age;               /* 18 */
    Flight flight;                      /* 1C */
    long unknown_50;
    short angle[3], turn[3];            /* 54 */
} Part;
typedef struct { TASK Task *parent; long where[3]; } Smoke;
typedef struct Dropped {
    TASK
    Task *parent;
    long unknown_14, leg, left;         /* 18 */
    Flight flight;                      /* 20 */
    long unknown_54;
    short angle[3], unknown_5e;         /* 58 */
    Body body;                          /* 60 */
    short flags, unknown_e2;            /* E0 */
} Dropped;
void step_0609D49C(Task *t);
void step_060A19A0(Part *t);
void step_060A153C(Dropped *t);
extern long ram_0607FC80[], ram_0607FBC0[];
#define SMOKE(every, at) \
    if (!(every)) { \
        Smoke *p = (Smoke *)add_task(t, step_0609D49C); \
 \
        p->where[0] = at[0]; \
        p->where[1] = at[1]; \
        p->where[2] = at[2]; \
    }

/* in from the side, turned as the dragon is; it loses a part, tips over and goes off upwards */
#define PAST(side, turn_by) \
    Flight *f = &t->flight; \
 \
    switch (t->leg) { \
    case 0: \
        transform_0601F224(t->at, f->at, ram_0607FC80); \
        t->left = 50; \
        f->speed[0] = side (409); \
        f->speed[1] = 0; \
        f->speed[2] = -38; \
        t->angle[1] = side (1137); \
        ram_0604AF24[0]++; \
        t->is_counted = 1; \
        t->leg++; \
    case 1: \
        WAIT \
        SMOKE(t->left & 3, t->at) \
        GO \
        break; \
    case 2: \
        { \
            Part *p = (Part *)add_task(t, step_060A19A0); \
 \
            p->flight.at[0] = t->at[0]; \
            p->flight.at[1] = t->at[1]; \
            p->flight.at[2] = t->at[2]; \
            p->flight.speed[0] = side (64); \
            p->flight.speed[2] = 192; \
            p->turn[0] = turn_by; \
        } \
        t->has_lost = 1; \
        t->left = 14; \
        f->pull[0] = side (-20); \
        f->pull[1] = 0; \
        f->pull[2] = 2; \
        t->leg++; \
    case 3: \
        WAIT \
        SMOKE(t->left & 3, t->at) \
        SPEED_UP \
        GO \
        t->angle[1] += side (64); \
        t->angle[2] += side (14); \
        break; \
    case 4: \
        t->left = 60; \
        f->speed[0] = side (-307); \
        f->speed[1] = 281; \
        f->speed[2] = -256; \
        f->pull[0] = 0; \
        f->pull[1] = -2; \
        f->pull[2] = 0; \
        ram_0604AF24[0]--; \
        t->is_counted = 0; \
        t->leg++; \
    case 5: \
        WAIT \
        SPEED_UP \
        GO \
        break; \
    case 6: \
        t->left = 60; \
        t->leg++; \
    case 7: \
        GO \
        break; \
    } \
    transform_0601F224(f->at, t->at, ram_0607FBC0);

void go_060A0D84(Large *t)
{
    PAST(+, 227)
}

void go_060A0FCE(Large *t)
{
    PAST(-, 256)
}

/* what it lets fall on its way: three, or six */
#define LAST_DROP(x, z) \
    if (--t->time <= 0) { \
        Dropped *p = (Dropped *)add_task(t, step_060A153C); \
 \
        p->flight.at[0] = t->at[0]; \
        p->flight.at[1] = t->at[1]; \
        p->flight.at[2] = t->at[2]; \
        p->flight.speed[0] = x; \
        p->flight.speed[2] = z; \
        t->act++; \
    }
#define DROP(x, z) LAST_DROP(x, z) break;
#define NEXT(n) t->time = n; t->act++;

void act_060A121E(Large *t)
{
    switch (t->act) {
    case 0: NEXT(90)
    case 1: DROP(0, 0)
    case 2: NEXT(16)
    case 3: DROP(0, 0)
    case 4: NEXT(16)
    case 5: LAST_DROP(0, 0)
    }
}

void act_060A1300(Large *t)
{
    switch (t->act) {
    case 0: NEXT(84)
    case 1: DROP(0, 0)
    case 2: NEXT(8)
    case 3: DROP(0, 0)
    case 4: NEXT(8)
    case 5: DROP(-64, 128)
    case 6: NEXT(6)
    case 7: DROP(-64, 128)
    case 8: NEXT(6)
    case 9: DROP(-64, 192)
    case 10: NEXT(6)
    case 11: DROP(-64, 192)
    }
}

int is_struck_060A14B0(Large *t)
{
    STRUCK
}

void fly_060A1656(Dropped *t);
void draw_060A18E8(Dropped *t);
typedef struct { TASK Task *parent; long unknown_14, at[3], unknown_24[43], kind; } Burst;
void step_0609D530(Task *t);
void step_0609D580(Task *t);
void rotate_top_zyx(short *angles);

#define PUT_F(to) \
    to[0] = f->at[0]; \
    to[1] = f->at[1]; \
    to[2] = f->at[2];

/* what was let fall: it jumps twice, and bursts when it lies still or is hit */
void step_060A153C(Dropped *t)
{
    Flight *f = &t->flight;

    switch (t->step) {
    case 0:
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->step++;
    case 1:
        if (ram_0607CF48.number >= 109) {
            t->routine = 0;
            return;
        }
        if (t->body.is_hit) t->step = 2;
        fly_060A1656(t);
        push_matrix();
        translate_top(t->flight.at);
        rotate_top_zyx(t->angle);
        draw_060A18E8(t);
        pop_matrix();
        break;
    case 2:
        PLAY(21, 127)
        {
            Burst *p = (Burst *)add_task(t, step_0609D580);

            PUT_F(p->at)
            p->kind = (ram_0607FB70[0] & 0x300) >> 8;
        }
        t->routine = 0;
        break;
    }
}

#define TUMBLE \
    { \
        Burst *p = (Burst *)add_task(t, step_0609D530); \
 \
        PUT_F(p->at) \
    } \
    t->angle[0] += -136; \
    t->angle[1] += 68; \
    SPEED_UP \
    GO
#define BOUNCE f->speed[1] = -((f->speed[1] >> 2) * 3); t->leg++;

void fly_060A1656(Dropped *t)
{
    Flight *f = &t->flight;

    switch (t->leg) {
    case 0:
        t->angle[0] = -273;
        t->angle[1] = 477;
        f->speed[1] = -192;
        f->pull[1] = -12;
        t->leg++;
    case 1:
        TUMBLE
        if (f->at[1] <= 0) t->leg++;
        break;
    case 2:
        BOUNCE
    case 3:
        TUMBLE
        if (f->at[1] <= 0) t->leg++;
        break;
    case 4:
        BOUNCE
    case 5:
        TUMBLE
        if (f->speed[1] <= 0) {
            t->leg++;
            t->step++;
        }
        break;
    case 6:
        t->left = 5;
        t->leg++;
    case 7:
        WAIT
        PLAY(21, 127)
        {
            Burst *p = (Burst *)add_task(t, step_0609D580);

            PUT_F(p->at)
        }
        break;
    }
    if (ram_0607FB70[0] > f->at[0]) f->speed[0] += 6;
    else if (ram_0607FB70[0] < f->at[0]) f->speed[0] -= 6;
}

void draw_060A18E8(Dropped *t)
{
    long at[3];

    WHERE(at)
    add_to_layer(&t->body, at);
    HARMS(&t->body, 4, 20, (long *)0)
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_sphere(&t->body, at, 0xa00);
    add_target(t, t->flight.at, &t->flags, 0, at);
    if (is_in_view(*(long *)0x2a1ce0, *(long *)0x2a1cdc)) share_06023208((void *)0x2a1cb4);
}

void step_060A19A0(Part *t)
{
    Flight *f = &t->flight;

    SMOKE(t->age & 1, f->at)
    GO
    t->angle[0] += t->turn[0];
    t->angle[1] += t->turn[1];
    t->angle[2] += t->turn[2];
    push_matrix();
    translate_top(f->at);
    rotate_top_zxy(t->angle);
    share_06023208((void *)0x2a185c);
    pop_matrix();
    if (++t->age >= 256) t->routine = 0;
}

/* the third, as the first but for how it goes */
typedef struct {
    TASK
    Task *parent;
    Start *from;                        /* 14 */
    long leg, left;                     /* 18 */
    Flight flight;                      /* 20 */
    long unknown_54;
    short angle[3], unknown_5e;         /* 58 */
    Body body;                          /* 60 */
    short flags, life[1];               /* E0 */
    long is_counted;                    /* E4 */
} Small;
int is_struck_060A1BDE(Small *t);
void draw_060A1C88(Small *t);

void step_060A1A6C(Small *t)
{
    Flight *f = &t->flight;
    Start *from = t->from;

    switch (t->step) {
    case 0:
        ram_06082940[0].shown++;
        BEGIN_AT(f->at)
        t->life[0] = 6;
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->step++;
    case 1:
        if (ram_0607CF48.number == from->until) t->step = 4;
        if (is_struck_060A1BDE(t) == 1) t->step = 2;
        from->go((Foe *)t);
        push_matrix();
        translate_top(f->at);
        rotate_top_y(t->angle[1]);
        draw_060A1C88(t);
        pop_matrix();
        show_on_radar(f->at, 0x176);
        break;
    case 2:
        BURST(f->at)
        t->step = 4;
        break;
    case 3:
        break;
    case 4:
        if (t->is_counted == 1) ram_0604AF24[0]--;
        t->routine = 0;
        break;
    }
}

int is_struck_060A1BDE(Small *t)
{
    STRUCK
}

void draw_060A1C88(Small *t)
{
    DRAW_FAR(0x2a20b0, 0x2a20ac, 0x2a2084, 0x2a218c)
}

/* its ways: in with a straight flight or two, beside the dragon for a while, then a shot each time the count is out until it is passed */
#define FIRE(n) \
    PLAY(16, 127) \
    { \
        Ball *p = (Ball *)add_task(t, step_0601C184); \
 \
        p->at[0] = f->at[0]; \
        p->at[1] = f->at[1]; \
        p->at[2] = f->at[2]; \
        p->size = n; \
    }
#define COME ram_0604AF24[0]++; t->is_counted = 1;
#define GONE ram_0604AF24[0]--; t->is_counted = 0;
#define SPEED(x, z) f->speed[0] = x; f->speed[1] = 0; f->speed[2] = z;
#define TURN(x, z) f->speed[0] = x; f->speed[2] = z;
#define STRAIGHT \
    WAIT \
    SMOKE(t->left & 3, f->at) \
    GO \
    break;
#define BESIDE(n) \
    SMOKE(t->left & 3, f->at) \
    f->at[2] += ram_0607FB7C[2] - (n); \
    break;
#define AGAIN(n, leg_) \
    if (--t->left <= 0) { \
        FIRE(n) \
        if (f->at[2] - ram_0607FB70[2] > 0) t->leg++; \
        else t->leg = leg_; \
        break; \
    }

void go_060A1D68(Small *t)
{
    Flight *f = &t->flight;

    switch (t->leg) {
    case 0:
        FIRE(0x340)
        t->left = 60;
        SPEED(768, 153)
        COME
        t->leg++;
    case 1:
        STRAIGHT
    case 2:
        t->left = 40;
        SPEED(-256, 153)
        t->leg++;
    case 3:
        STRAIGHT
    case 4:
        t->left = 80;
        t->leg++;
    case 5:
        if (--t->left <= 0) {
            t->leg++;
            GONE
        }
        SMOKE(t->left & 3, f->at)
        f->at[0] -= 6;
        f->at[2] += ram_0607FB7C[2] - 38;
        break;
    case 6:
        t->left = 14;
        t->leg++;
    case 7:
        AGAIN(0x340, 6)
    }
}

void go_060A1FDA(Small *t)
{
    Flight *f = &t->flight;

    switch (t->leg) {
    case 0:
        t->left = 38;
        SPEED(640, 332)
        COME
        t->leg++;
    case 1:
        STRAIGHT
    case 2:
        t->left = 60;
        SPEED(384, 332)
        t->leg++;
    case 3:
        STRAIGHT
    case 4:
        t->left = 90;
        t->leg++;
    case 5:
        if (--t->left <= 0) {
            t->leg++;
            GONE
        }
        BESIDE(29)
    case 6:
        t->left = 12;
        t->leg++;
    case 7:
        AGAIN(0x300, 6)
    }
}

void go_060A21FC(Small *t)
{
    Flight *f = &t->flight;

    switch (t->leg) {
    case 0:
        FIRE(0x340)
        t->left = 102;
        SPEED(345, 358)
        COME
        t->leg++;
    case 1:
        STRAIGHT
    case 2:
        t->left = 88;
        t->leg++;
    case 3:
        if (--t->left <= 0) {
            t->leg++;
            GONE
        }
        BESIDE(20)
    case 4:
        t->left = 16;
        t->leg++;
    case 5:
        AGAIN(0x340, 4)
    }
}

void go_060A23D8(Small *t)
{
    Flight *f = &t->flight;

    switch (t->leg) {
    case 0:
        FIRE(0x340)
        t->left = 50;
        SPEED(384, 345)
        COME
        t->leg++;
    case 1:
        STRAIGHT
    case 2:
        t->left = 50;
        SPEED(-12, 345)
        t->leg++;
    case 3:
        STRAIGHT
    case 4:
        t->left = 94;
        t->leg++;
    case 5:
        if (--t->left <= 0) {
            GONE
            t->leg++;
        }
        BESIDE(19)
    case 6:
        t->left = 14;
        t->leg++;
    case 7:
        AGAIN(0x340, 6)
    }
}

void go_060A2646(Small *t)
{
    Flight *f = &t->flight;

    switch (t->leg) {
    case 0:
        t->left = 100;
        SPEED(-320, 307)
        COME
        t->leg++;
    case 1:
        STRAIGHT
    case 2:
        t->left = 80;
        t->leg++;
    case 3:
        if (--t->left <= 0) {
            GONE
            t->leg++;
        }
        BESIDE(43)
    case 4:
        t->left = 20;
        t->leg++;
    case 5:
        AGAIN(0x340, 4)
    }
}

void go_060A27E8(Small *t)
{
    Flight *f = &t->flight;

    switch (t->leg) {
    case 0:
        t->left = 96;
        SPEED(-448, 51)
        COME
        t->leg++;
    case 1:
        STRAIGHT
    case 2:
        t->left = 92;
        t->leg++;
    case 3:
        if (--t->left <= 0) {
            GONE
            t->leg++;
        }
        SMOKE(t->left & 3, f->at)
        f->at[0] += 32;
        f->at[2] += ram_0607FB7C[2] - 33;
        break;
    case 4:
        t->left = 12;
        t->leg++;
    case 5:
        AGAIN(0x300, 4)
    }
}

void go_060A2994(Small *t)
{
    Flight *f = &t->flight;

    switch (t->leg) {
    case 0:
        FIRE(0x340)
        t->left = 98;
        SPEED(-345, -38)
        COME
        t->leg++;
    case 1:
        STRAIGHT
    case 2:
        t->left = 100;
        t->leg++;
    case 3:
        if (--t->left <= 0) {
            GONE
            t->leg++;
        }
        BESIDE(33)
    case 4:
        t->left = 10;
        t->leg++;
    case 5:
        AGAIN(0x340, 4)
    }
}

/* two that only fly past */
void go_060A2B6C(Small *t)
{
    Flight *f = &t->flight;

    switch (t->leg) {
    case 0:
        t->left = 36;
        SPEED(104, -1049)
        COME
        t->leg++;
    case 1:
        STRAIGHT
    case 2:
        FIRE(0x340)
        t->left = 73;
        TURN(-70, -525)
        t->leg++;
    case 3:
        STRAIGHT
    case 4:
        t->left = 73;
        TURN(-349, -699)
        t->leg++;
    case 5:
        STRAIGHT
    case 6:
        t->left = 219;
        TURN(163, -233)
        t->leg++;
    case 7:
        if (--t->left <= 0) {
            GONE
            t->leg++;
        }
        SMOKE(t->left & 3, f->at)
        GO
        break;
    }
}

void go_060A2DD0(Small *t)
{
    Flight *f = &t->flight;

    switch (t->leg) {
    case 0:
        t->left = 36;
        SPEED(69, -839)
        COME
        t->leg++;
    case 1:
        STRAIGHT
    case 2:
        t->left = 36;
        TURN(-909, -699)
        t->leg++;
    case 3:
        STRAIGHT
    case 4:
        t->left = 73;
        TURN(0, -700)
        t->leg++;
    case 5:
        if (--t->left <= 0) {
            GONE
            t->leg++;
        }
        SMOKE(t->left & 3, f->at)
        GO
        break;
    }
}

void nothing_060A2F50(Small *t)
{
}

/* six that come in from one side, turn hard and go past in three long bends */
#define LEG(n, time, x, z) \
    case n: \
        t->left = time; \
        SPEED(x, z) \
        t->leg++;
#define BENDS(t0, x0, z0, t1, x1, z1, x2, z2, x3, z3, x4, z4) \
    Flight *f = &t->flight; \
 \
    switch (t->leg) { \
    case 0: \
        t->left = t0; \
        SPEED(x0, z0) \
        COME \
        t->leg++; \
    case 1: \
        STRAIGHT \
    LEG(2, t1, x1, z1) \
    case 3: \
        STRAIGHT \
    LEG(4, 109, x2, z2) \
    case 5: \
        STRAIGHT \
    LEG(6, 109, x3, z3) \
    case 7: \
        STRAIGHT \
    LEG(8, 109, x4, z4) \
    case 9: \
        if (--t->left <= 0) { \
            GONE \
            t->leg++; \
        } \
        SMOKE(t->left & 3, f->at) \
        GO \
        break; \
    }

void go_060A2F5C(Small *t)
{
    BENDS(22, 174, -349, 14, -263, -965, -139, -536, 128, -454, 209, -478)
}

void go_060A31B2(Small *t)
{
    BENDS(18, 213, -284, 18, -68, -895, -326, -478, 303, -466, 163, -536)
}

void go_060A3402(Small *t)
{
    BENDS(14, 274, -182, 22, 0, -850, -186, -618, 221, -373, 186, -536)
}

void go_060A3652(Small *t)
{
    BENDS(14, -274, -182, 22, 0, -906, -279, -559, 198, -466, 233, -466)
}

void go_060A389E(Small *t)
{
    BENDS(18, -213, -284, 18, 137, -964, -174, -489, 46, -443, 326, -536)
}

void go_060A3AEE(Small *t)
{
    BENDS(22, -174, -349, 14, 351, -1053, -314, -489, 139, -513, 338, -419)
}

/* two places in one: it goes along its way and turns around that, by one of five tables */
typedef struct {
    TASK
    Task *parent;
    long unknown_14, which, unknown_1c;
    long n;                             /* 20 */
    long leg, left, unknown_2c;
    long shown;                         /* 30 */
    long stage, pause, unknown_3c;
    long turns[3], unknown_4c[11];      /* 40 */
    Flight flight;                      /* 78 */
    long unknown_ac;
    short turned[3], unknown_b6;        /* B0 */
    long seen[3];                       /* B8 */
    Body body;                          /* C4 */
    short flags, angle;                 /* 144 */
} Circling;
typedef struct { TASK char unknown_10[280]; long f128; } Leader;
extern void (*ram_060BC590[5])(Circling *t);
void begin_060A3F2C(Circling *t);
int was_hit_060A3F4E(Circling *t);
void go_060A3F70(Circling *t);
void draw_060A42F0(Circling *t);
void shoot_060A438C(Circling *t);

void step_060A3D44(Circling *t)
{
    long v[3];
    Puff *p;

    switch (t->step) {
    case 0:
        ram_06082940[0].shown++;
        begin_060A3F2C(t);
        t->flight.at[0] = 0xc800;
        t->flight.at[1] = 0x2800;
        t->flight.at[2] = -0x6400;
        t->step++;
    case 1:
        if (ram_0607CF48.number == 18) t->step = 4;
        if (was_hit_060A3F4E(t)) t->step = 2;
        go_060A3F70(t);
        ram_060BC590[t->which](t);
        push_matrix();
        t->seen[0] = t->flight.at[0] + t->turns[0];
        t->seen[1] = t->flight.at[1] + t->turns[1];
        t->seen[2] = t->flight.at[2] + t->turns[2];
        translate_top(t->seen);
        draw_060A42F0(t);
        pop_matrix();
        show_on_radar(t->seen, 0x176);
        if (t->parent->routine) {
            if (((Leader *)t->parent)->f128) t->shown = 1;
        }
        if (t->shown) shoot_060A438C(t);
        if (++t->angle >= 15) t->angle = 0;
        if (++t->n >= 100) t->n = 0;
        break;
    case 2:
        BURST(t->seen)
        t->step = 4;
        break;
    case 3:
        t->step = 4;
        break;
    case 4:
        t->routine = 0;
        break;
    }
}

void begin_060A3F2C(Circling *t)
{
    int n;

    t->body.place.group = 2;
    n = add_child(0, &t->body);
}

int was_hit_060A3F4E(Circling *t)
{
    if (t->body.is_hit) {
        if (t->body.hit.group == 1) ram_06082940[0].gone++;
        return 1;
    }
    return 0;
}

#define ON WAIT GO
void go_060A3F70(Circling *t)
{
    Flight *f = &t->flight;

    switch (t->leg) {
    case 0:
        t->left = 36;
        t->leg++;
    case 1:
        WAIT
        break;
    case 2:
        t->left = 109;
        SPEED(233, ram_0607FB7C[2])
        t->leg++;
    case 3:
        ON
        break;
    case 4:
        t->left = 182;
        SPEED(-70, ram_0607FB7C[2])
        t->leg++;
    case 5:
        ON
        break;
    case 6:
        t->left = 182;
        SPEED(-27, ram_0607FB7C[2] - 56)
        t->leg++;
    case 7:
        ON
        break;
    case 8:
        t->left = 36;
        SPEED(-209, -839)
        t->leg++;
    case 9:
        ON
        t->turned[1] += 13;
        break;
    case 10:
        t->left = 36;
        TURN(-699, -699)
        t->leg++;
    case 11:
        ON
        t->turned[1] += 2;
        break;
    case 12:
        t->left = 36;
        TURN(-925, -604)
        t->leg++;
    case 13:
        ON
        t->turned[1] -= 9;
        break;
    case 14:
        t->left = 36;
        TURN(-506, -998)
        t->leg++;
    case 15:
        GO
        t->turned[1] -= 7;
        break;
    }
}

#define AROUND_BY(a, b, c) \
    t->turns[0] = ((long *)a)[t->n]; \
    t->turns[1] = ((long *)b)[t->n]; \
    t->turns[2] = ((long *)c)[t->n];

void turn_060A41B8(Circling *t)
{
    AROUND_BY(0x2a2d3c, 0x2a2ecc, 0x2a305c)
}

void turn_060A41EA(Circling *t)
{
    AROUND_BY(0x2a23dc, 0x2a256c, 0x2a26fc)
}

void turn_060A4234(Circling *t)
{
    AROUND_BY(0x2a288c, 0x2a2a1c, 0x2a2bac)
}

void turn_060A4266(Circling *t)
{
    AROUND_BY(0x2a31ec, 0x2a337c, 0x2a350c)
}

void turn_060A42B0(Circling *t)
{
    AROUND_BY(0x2a369c, 0x2a382c, 0x2a39bc)
}

typedef struct { char unknown_00[10]; } Look;
extern Look ram_060BC5A4[15];
void draw_0601D34A(long *place, Look *s, int control, int mode, int colour, void *shades);

void draw_060A42F0(Circling *t)
{
    long at[3];

    WHERE(at)
    add_to_layer(&t->body, at);
    HARMS(&t->body, 4, 0, (long *)0)
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_sphere(&t->body, at, 0x500);
    add_target(t, t->seen, &t->flags, 0, at);
    draw_0601D34A(at, &ram_060BC5A4[t->angle], 0x1000, 136, 0xf210, 0);
}

void step_0601C352(Task *t);

void shoot_060A438C(Circling *t)
{
    switch (t->stage) {
    case 0:
        {
            Ball *p = (Ball *)add_task(t, step_0601C352);

            p->size = 512;
            p->at[0] = t->seen[0];
            p->at[1] = t->seen[1];
            p->at[2] = t->seen[2];
        }
        t->pause = 20;
        t->stage++;
        break;
    case 1:
        if (--t->pause <= 0) t->stage = 0;
    }
}
