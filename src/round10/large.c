/* 0609877E: the large one of the last episode, with a gauge of its own: how it turns towards the dragon, what a hit does to it, the way it comes,
   what it shoots */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct {
    short now, count;                   /* 00 */
    long *at[3];                        /* 04 */
    long unknown_10[3];
    short *turn[3];                     /* 1C */
    short angle[3];                     /* 28 */
} Path;
typedef struct {
    ENEMY_AT
    short life;                         /* 14E */
    short step_a[1], step_b[1], step_c[1], hits;/* 150 */
    short wait, dodges;                 /* 158 */
    Path path;                          /* 15C */
    short can_be_shot, unknown_18e;     /* 18C */
    Body *body;                         /* 190 */
} Large;
typedef struct {
    TASK
    Task *parent;
    void *look;                         /* 14 */
    long unknown_18;
    long at[3], by[3];                  /* 1C */
    long speed;                         /* 34 */
    short angle[2];                     /* 38 */
} Shot;
typedef struct { long sine[0x400], cosine[0x1000]; } SineTable;     /* a turn is 1000h */
#define SINES ((SineTable *)0x200000)
typedef struct { long now, unknown_04, life, shown; } Gauge;
extern Gauge ram_06082930;
extern long difficulty;
extern short ram_0607FB0E;
extern char ram_0609CE70[], ram_0609CE84[], ram_0609CE98[], ram_0609CEAC[], ram_0609CF10[], ram_0609D974[], ram_0609D9E4[], ram_0609DA54[];
extern char ram_0609DAC4[], ram_0609DB34[], ram_0609DBA4[], ram_0609DC14[], ram_0609DC84[], ram_0609DCF4[], ram_0609DDC4[], ram_0609E574[];
extern char ram_0609E6E0[], ram_0609E73C[], ram_0609E83C[], ram_0609E974[], ram_0609E9FC[], ram_0609EAC4[], ram_0609EC2C[], ram_0609ECF0[];
extern char ram_0609ED30[], ram_0609EE38[], ram_0609EE50[], ram_0609EE80[], ram_0609EE98[], ram_060A03C4[];
extern short ram_0609EEC8[4][2];
extern long ram_0609D364[][5];
extern long ram_0607FB88, ram_06084BD8;
extern void *ram_0609E5D0[8];
long fixed_mul(long a, long b);
void step_0601BFFC(Task *t);
void angles_of(long *v, short *angles);
void set_06011412(short how, void *a, long b, char *from);
void hurt_06099620(Large *t, long *at, Place *hit);
void add_060999D8(void *t);

#define LIST_A(l) t->list_a = l; t->count_a = 0;
#define LIST_B(l) t->list_b = l; t->count_b = 0;
#define LIST_C(l) t->list_c = l; t->count_c = 0;

void play_0609877E(Large *t, long n)
{
    if (n >= 0) PLAY(n, 127)
}

/* in front of all that wait to be played */
void play_first_060987AE(Large *t, int n)
{
    Sound *s = &sounds[first_sound--];

    s->what = n;
    s->side = 2;
    s->volume = 0;
    sounds[first_sound].what = -1;
}

void play_060987EC(Large *t)
{
    if (t->unknown_1e == 20) PLAY(19, 127)
    if (t->unknown_1e == 170) PLAY(19, 127)
    if (t->unknown_1e == 190) PLAY(19, 127)
}

/* where it looks: eight ways, by where the dragon looks and on which side it is */
void turn_06098894(Large *t)
{
    if (++t->step_a[0] < 8) {
        if (ram_0607FBAC[0] < 0) {
            if (ram_0607FBAC[1] < 2048) {
                if (ram_0607FB88 < 0) {
                    LIST_A(ram_0609DC14)
                } else {
                    LIST_A(ram_0609DA54)
                }
            } else {
                if (ram_0607FB88 > 0) {
                    LIST_A(ram_0609DB34)
                } else {
                    LIST_A(ram_0609D974)
                }
            }
        } else {
            if (ram_0607FBAC[1] < 2048) {
                if (ram_0607FB88 < 0) {
                    LIST_A(ram_0609DC84)
                } else {
                    LIST_A(ram_0609DAC4)
                }
            } else {
                if (ram_0607FB88 > 0) {
                    LIST_A(ram_0609DBA4)
                } else {
                    LIST_A(ram_0609D9E4)
                }
            }
        }
    } else {
        LIST_A(ram_0609DDC4)
        t->step_a[0] = 0;
        t->step_b[0] = 0;
        t->step_c[0] = 0;
        t->hits = 0;
    }
}

void turn_06098978(Large *t)
{
    if (t->step_b[0] >= 50) {
        LIST_A(ram_0609DCF4)
        t->step_b[0] = 0;
        t->step_c[0] = 0;
        t->step_a[0] = 0;
    } else if (t->step_c[0] >= 10) {
        t->step_c[0] = 0;
        t->step_a[0] += t->step_c[0] & 3;
        LIST_A(ram_0609E5D0[t->step_a[0] & 7])
    } else {
        t->step_c[0] = 0;
        LIST_A(ram_0609E5D0[++t->step_a[0] & 7])
    }
}

void turn_06098A0C(Large *t)
{
    long *at;

    *&at = t->drawn_at;
    if ((*&at)[2] > 0 && abs((*&at)[0]) < t->drawn_at[2]) {
        LIST_A(ram_0609E574)
        LIST_B(ram_0609E6E0)
        LIST_C(ram_0609E974)
    } else {
        LIST_C(ram_0609E83C)
    }
}

void turn_06098A66(Large *t)
{
    long *at;

    *&at = t->drawn_at;
    if ((*&at)[2] > 0 && abs((*&at)[0]) < t->drawn_at[2]) {
        LIST_A(ram_0609E574)
        LIST_C(ram_0609EAC4)
    } else {
        LIST_A(ram_0609E574)
        LIST_C(ram_0609E9FC)
    }
    LIST_B(ram_0609E6E0)
}

void init_06098AE6(Large *t)
{
    int n;

    t->shape = (void *)0x29d500;
    t->move = (long *)0x29fe74;
    t->unknown_144 = 0;
    t->now = 0;
    t->unknown_146 = 60;
    t->depths = 0;
    t->step_a[0] = 0;
    t->wait = 0;
    t->dodges = 0;
    t->can_be_shot = 1;
    t->body = new_body();
    t->body->place.group = 2;
    n = add_child(0, t->body);
    if (difficulty == 0) t->life = 0;
    else if (difficulty == 1) t->life = 0;
    else if (difficulty == 2) t->life = 256;
    ram_06082930.shown = ram_06082930.life = t->life;
    ram_06082940[0].shown++;
}

/* it comes back as the other one */
void leave_06098BB0(Large *t)
{
    LIST_A(ram_0609EC2C)
    LIST_B(ram_0609ECF0)
    ram_0607CF48.flags |= 4;
    ram_0607CF48.unknown_4c = 0;
    ram_0607FB0E &= ~1;
    set_06011412(5, ram_0609EE38, 4, ram_0609EE50);
}

void leave_06098C18(Large *t)
{
    ram_0607FB0E &= ~1;
    set_06011412(5, ram_0609EE80, 4, ram_0609EE98);
    add_06015C7C(t, ram_060A03C4);
    LIST_C(ram_0609ED30)
    PLAY(28, 127)
}

void step_06098C78(Large *t)
{
    add_to_layer(t->body, t->drawn_at);
    if (t->wait == 0) {
        CAN_HIT(t, 7, 32)
        set_sphere(t->body, t->drawn_at, 2560);
        add_target(t, t->drawn_at, &t->can_be_shot, 0, t->drawn_at);
    } else {
        CAN_HIT(t, 8, 32)
        set_sphere(t->body, t->drawn_at, 2560);
    }
    show_on_radar(t->at, 375);
}

#define HURT(n) \
    t->life -= n; \
    t->step_b[0] += n; \
    t->step_c[0] += n; \
    t->hits += n; \
    LIST_B(ram_0609E73C)

void hit_06098DA0(Large *t)
{
    Body *b;

    if (--t->wait < 0) {
        t->wait = 0;
        if (t->body->is_hit != 0) {
            switch (t->body->hit.group) {
            case 1:
                b = t->body;
                hurt_06099620(t, b->touched, &b->hit);
                switch (t->body->hit.c) {
                case 0:
                    HURT(1)
                    break;
                case 6:
                    HURT(3)
                    break;
                }
            case 0:
                break;
            }
        }
    }
    ram_06082930.life = t->life;
    if (t->hits > 5) {
        t->hits = 0;
        PLAY(20, 127)
    }
    if (t->life <= 0) {
        t->can_be_shot = 2;
        GO_ON(t, t->done = 4)
    }
}

void flap_06098F18(Large *t)
{
    if (t->now == 0) PLAY(13, 127)
}

void play_06098F4C(Large *t, long n)
{
    if (n >= 0) PLAY(n, 127)
}

/* up and down, once in 32 pictures */
void swing_06098F88(Large *t)
{
    short a = ((t->age + t->time * 2) & 31) << 12 >> 5;

    *(long *)&t->unknown_102[22] = fixed_mul(1280, SINES->sine[a & 4095]);
    t->swing[0] = fixed_mul(113, SINES->sine[a & 4095]);
}

void end_06098FEE(Large *t)
{
    ram_06084BD8 = 1;
    free_body(t->body);
    t->routine = 0;
}

void move_0609902C(Large *t)
{
    Path *p = &t->path;

    t->at[0] = ram_0607FB70[0] + p->at[0][p->now];
    t->at[1] = ram_0607FB70[1] + p->at[1][p->now];
    t->at[2] = ram_0607FB70[2] + p->at[2][p->now];
    t->angle[0] = p->turn[0][p->now];
    t->angle[1] = p->turn[1][p->now] + 2048;
    t->angle[2] = p->turn[2][p->now];
    if (++p->now >= p->count) {
        t->old_at[0] = t->at[0];
        t->old_at[1] = t->at[1];
        t->old_at[2] = t->at[2];
        GO_ON(t, t->done++)
    }
}

void nothing_060990F8(Large *t)
{
}

/* after eight shots that were aimed at it, it can't be hit for a second */
void dodge_060990FC(Large *t)
{
    if (t->can_be_shot & 64 ? 1 : 0) {
        if (++t->dodges >= 8) {
            add_060999D8(t);
            t->wait = 60;
            t->dodges = 0;
        }
    }
    if (t->can_be_shot & 8 ? 1 : 0) t->dodges = 0;
    t->can_be_shot = 1;
}

#define START_SHOT(x, y) \
    s = (Shot *)add_task(t, step_0601BFFC); \
    s->at[0] = t->at[0]; \
    s->at[1] = t->at[1]; \
    s->at[2] = t->at[2]; \
    s->speed = 1280; \
    s->angle[0] = x; \
    s->angle[1] = y; \
    s->by[1] = fixed_mul(s->speed, SINES->sine[s->angle[0] & 4095]); \
    n = fixed_mul(s->speed, SINES->cosine[s->angle[0] & 4095]); \
    s->by[0] = fixed_mul(n, SINES->sine[s->angle[1] & 4095]); \
    s->by[2] = fixed_mul(n, SINES->cosine[s->angle[1] & 4095]); \
    s->by[0] += ram_0607CF48.speed[0]; \
    s->by[1] += ram_0607CF48.speed[1]; \
    s->by[2] += ram_0607CF48.speed[2];

void shoot_06099158(Large *t)
{
    Shot *s;
    long n;

    START_SHOT(-t->angle[0], t->angle[1])
}

/* at the dragon */
void shoot_06099240(Large *t)
{
    Shot *s;
    long n;
    long d[3];
    short a[3];

    d[0] = ram_0607FB70[0] - t->at[0];
    d[1] = ram_0607FB70[1] - t->at[1];
    d[2] = ram_0607FB70[2] - t->at[2];
    angles_of(d, a);
    START_SHOT(a[0], a[1])
}

/* past the dragon, on one of four sides */
void shoot_06099360(Large *t, long i)
{
    Shot *s;
    long n;
    long d[3];
    short a[3];

    d[0] = ram_0607FB70[0] - t->at[0];
    d[1] = ram_0607FB70[1] - t->at[1];
    d[2] = ram_0607FB70[2] - t->at[2];
    angles_of(d, a);
    a[0] += ram_0609EEC8[i & 3][0];
    a[1] += ram_0609EEC8[i & 3][1];
    START_SHOT(a[0], a[1])
}

void add_060994B0(Large *t, long i)
{
    switch (i) {
    case 0:
        add_06015C7C(t, ram_0609CE70);
        break;
    case 1:
        add_06015C7C(t, ram_0609CE84);
        break;
    case 2:
        add_06015C7C(t, ram_0609CE98);
        break;
    case 3:
        add_06015C7C(t, ram_0609CEAC);
        break;
    case 4:
        add_06015C7C(t, ram_0609CF10);
        break;
    }
}

void add_060994F6(Large *t, long i)
{
    add_06015C7C(t, ram_0609D364[i]);
}

void play_0609952C(Large *t)
{
    if (t->unknown_1e == 70) PLAY(25, 127)
    if (t->unknown_1e == 100) PLAY(25, 127)
}
