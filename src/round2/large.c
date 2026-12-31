/* 060916D0: a large one with a gauge of its own: how it turns towards the dragon, what a hit does to it, the way it comes */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct {
    short now, count;                   /* 00 */
    long unknown_04;
    long *y, *z;                        /* 08 */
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
typedef struct { TASK Task *parent; long at[3]; } Burst;
typedef struct { TASK Task *parent; char unknown_14[12]; long left; char unknown_24[68]; long far; } Left;
typedef struct { long sine[0x400], cosine[0x1000]; } SineTable;     /* a turn is 1000h */
#define SINES ((SineTable *)0x200000)->sine
typedef struct { long now, unknown_04, life, shown; } Gauge;
extern Gauge ram_06082930;
extern long ram_0607FB88, ram_06084BD8;
extern char ram_060AE100[], ram_060ADF10[], ram_060AE008[], ram_060ADE18[], ram_060AE17C[], ram_060ADF8C[], ram_060AE084[], ram_060ADE94[];
extern char ram_060AE2F8[], ram_060AE1F8[], ram_060AEAD8[], ram_060AF028[], ram_060AEC74[], ram_060AEDEC[], ram_060AF240[], ram_060AF110[], ram_060AF078[];
extern char ram_060AECC0[], ram_060AF3F0[], ram_060AECFC[], ram_060AF45C[], ram_060AF474[];
extern void *ram_060AEB34[8];
long fixed_mul(long a, long b);
void set_06011412(short how, void *a, long b, char *from);
void step_0601B678(Task *t);
void break_0601B748(Task *t);
void hurt_06092EA4(Large *t, long *at, Place *hit);

#define LIST_A(l) t->list_a = l; t->count_a = 0;
#define LIST_B(l) t->list_b = l; t->count_b = 0;
#define LIST_C(l) t->list_c = l; t->count_c = 0;

/* where it looks: eight ways, by where the dragon looks and on which side it is */
void turn_060916D0(Large *t)
{
    if (++t->step_a[0] < 8) {
        if (ram_0607FBAC[0] < 0) {
            if (ram_0607FBAC[1] < 2048) {
                if (ram_0607FB88 < 0) {
                    LIST_A(ram_060AE100)
                } else {
                    LIST_A(ram_060ADF10)
                }
            } else {
                if (ram_0607FB88 > 0) {
                    LIST_A(ram_060AE008)
                } else {
                    LIST_A(ram_060ADE18)
                }
            }
        } else {
            if (ram_0607FBAC[1] < 2048) {
                if (ram_0607FB88 < 0) {
                    LIST_A(ram_060AE17C)
                } else {
                    LIST_A(ram_060ADF8C)
                }
            } else {
                if (ram_0607FB88 > 0) {
                    LIST_A(ram_060AE084)
                } else {
                    LIST_A(ram_060ADE94)
                }
            }
        }
    } else {
        LIST_A(ram_060AE2F8)
        t->step_a[0] = 0;
        t->step_b[0] = 0;
        t->step_c[0] = 0;
    }
}

void turn_060917B0(Large *t)
{
    if (t->step_b[0] >= 50) {
        LIST_A(ram_060AE1F8)
        t->step_b[0] = 0;
        t->step_c[0] = 0;
        t->step_a[0] = 0;
    } else {
        if (t->step_c[0] >= 10) {
            t->step_a[0] += t->step_c[0] & 3;
            t->list_a = ram_060AEB34[t->step_a[0] & 7];
        } else {
            t->list_a = ram_060AEB34[++t->step_a[0] & 7];
        }
        t->count_a = 0;
        t->step_c[0] = 0;
    }
}

void turn_06091840(Large *t)
{
    if (t->age < 6000) {
        long *at;

        *&at = t->drawn_at;
        if ((*&at)[2] > 0 && abs((*&at)[0]) < t->drawn_at[2]) {
            LIST_A(ram_060AEAD8)
            LIST_C(ram_060AF028)
            LIST_B(ram_060AEC74)
        } else {
            LIST_C(ram_060AEDEC)
        }
    } else {
        LIST_C(ram_060AF240)
        LIST_B(ram_060AEC74)
    }
}

void turn_060918DC(Large *t)
{
    if (t->age < 6000) {
        long *at;

        *&at = t->drawn_at;
        if ((*&at)[2] > 0 && abs((*&at)[0]) < t->drawn_at[2]) {
            LIST_A(ram_060AEAD8)
            LIST_C(ram_060AF110)
            LIST_B(ram_060AEC74)
        } else {
            LIST_A(ram_060AEAD8)
            LIST_C(ram_060AF078)
            LIST_B(ram_060AEC74)
        }
    } else {
        LIST_C(ram_060AF240)
        LIST_B(ram_060AEC74)
    }
}

void init_06091984(Large *t)
{
    int n;

    t->shape = (void *)0x286fa0;
    t->move = (long *)0x289914;
    t->unknown_144 = 0;
    t->now = 0;
    t->unknown_146 = 60;
    t->depths = 0;
    t->life = 256;
    t->step_a[0] = 0;
    t->wait = 0;
    t->dodges = 0;
    t->can_be_shot = 1;
    t->body = new_body();
    t->body->place.group = 2;
    n = add_child(0, t->body);
    ram_06082930.shown = ram_06082930.life = t->life;
}

void step_060919F8(Large *t)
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
    if (t->can_be_shot & 4 ? 1 : 0) {
        t->dodges++;
        t->can_be_shot &= ~4;
    }
    show_on_radar(t->at, 375);
}

#define HURT(n) \
    t->life -= n; \
    t->step_b[0] += n; \
    t->step_c[0] += n; \
    t->hits += n; \
    LIST_B(ram_060AECC0) \
    hurt_06092EA4(t, t->drawn_at, &t->body->hit);
#define LEAVE(from) { \
    GO_ON(t, t->done = 3) \
    t->count_a = 0; \
    t->count_b = 0; \
    t->count_c = 0; \
    t->list_a = ram_060AF3F0; \
    t->list_b = ram_060AECFC; \
    t->list_c = 0; \
    t->can_be_shot = 2; \
    set_06011412(5, from, 4, 0); }

void hit_06091B54(Large *t)
{
    if (--t->wait < 0) {
        t->wait = 0;
        if (t->body->is_hit != 0) {
            switch (t->body->hit.group) {
            case 1:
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
    if (t->hits > 6) {
        PLAY(23, 127)
        t->hits = 0;
    }
    if (t->life <= 0) LEAVE(ram_060AF45C)
    if (t->unknown_1e > 12000) LEAVE(ram_060AF474)
}

void flap_06091D56(Large *t)
{
    if (t->now == 20) PLAY(17, 127)
}

void break_06091D8A(Large *t)
{
    Motion *from = (Motion *)t->old_at;
    Burst *b;

    b = (Burst *)add_task(t, step_0601B678);
    b->at[0] = from->at[0];
    b->at[1] = from->at[1];
    b->at[2] = from->at[2];
    b = (Burst *)add_task(t, break_0601B748);
    b->at[0] = from->at[0];
    b->at[1] = from->at[1];
    b->at[2] = from->at[2];
    t->routine = 0;
}

void play_06091DE4(Large *t, long n)
{
    if (n >= 0) PLAY(n, 127)
}

/* up and down, once in 32 pictures */
void swing_06091E14(Large *t)
{
    short a = ((t->age + t->time * 2) & 31) << 12 >> 5;

    *(long *)&t->unknown_102[22] = fixed_mul(1280, SINES[a & 4095]);
    t->swing[0] = fixed_mul(113, SINES[a & 4095]);
}

void init_06091E94(Large *t)
{
    Path *p = &t->path;

    p->unknown_04 = 0;
    p->y = (long *)0x2905b4;
    p->z = (long *)0x2908d4;
    p->turn[0] = (short *)0x290bf4;
    p->turn[1] = (short *)0x290d84;
    p->turn[2] = (short *)0x290f14;
    p->count = 200;
    p->now = 0;
}

void play_06091EBE(Large *t)
{
    if (t->unknown_1e == 130) PLAY(25, 127)
}

void end_06091F18(Large *t)
{
    ram_06084BD8 = 1;
    free_body(t->body);
    t->routine = 0;
}

void move_06091F44(Large *t)
{
    Path *p = &t->path;

    t->at[0] = ram_0607FB70[0];
    t->at[1] = ram_0607FB70[1] + p->y[p->now];
    t->at[2] = ram_0607FB70[2] + p->z[p->now];
    t->angle[0] = p->angle[0] + p->turn[0][p->now];
    t->angle[1] = p->angle[1] + p->turn[1][p->now];
    t->angle[2] = p->angle[2] + p->turn[2][p->now];
    if (++p->now >= p->count) {
        t->old_at[0] = t->at[0];
        t->old_at[1] = t->at[1];
        t->old_at[2] = t->at[2];
        GO_ON(t, t->done++)
    }
}

void nothing_06092014(Large *t)
{
}

int is_far_06092018(Left *t)
{
    if (t->far > 100) return 1;
    if (t->left < 0) {
        t->left = 0;
        return 1;
    }
    return 0;
}
