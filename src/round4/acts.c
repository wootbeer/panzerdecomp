/* 06093E44: what the boss of the fourth episode does in turn, the last of them: a hand opens and closes again, and how it gets ready */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "jointed.h"
typedef struct { void (*routine)(Jointed *t); long at[3]; short angle[3], unknown_16; } Act;
typedef struct { TASK Task *parent; long at[3], speed[3]; } Thrown;
typedef struct { TASK Task *parent; char unknown_14[56]; short time, count; } Smoke;
typedef struct { TASK Task *parent; char *list; } Runner;
extern Act ram_060B24A0[1];
extern short ram_060B24B8[];            /* below so many lives a hand falls apart further */
extern char ram_060B24C0[], ram_060B2B90[], ram_060B2BA4[], ram_060B2BB8[], ram_060C0250[];
extern long ram_06084BD8, ram_06082938;
extern short ram_0607FB08;              /* the dragon's life */
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void rotate_top_zyx(short *angles);
void draw_06098E9C(Jointed *t, short frame), break_0609E478(Jointed *t, short frame);
void draw_0609D144(Jointed *t, short frame), draw_0609D78C(Jointed *t, short frame), draw_0609A524(Jointed *t, short frame);

void run_06015C98(Task *t);
void set_06011412(short how, void *a, long b, char *from);
void start_part(Task *t, short n);
void give_back_memory(Task *t, void *m);
void step_06096E80(Smoke *t), step_060974AA(Task *t), step_06096464(Task *t), step_06096622(Task *t);

/* with the dragon down, nothing of it can be shot any more */
#define END_ALL \
    if (ram_0607FB08 < 0) { \
        i = 0; \
        do t->can_be_shot[i] |= 2; \
        while (++i < 7); \
    }

#define DRAW(draw) \
    w->at[1] = t->away[1] + ram_0607FB70[1]; \
    push_matrix(); \
    translate_top(t->at); \
    rotate_top_y(0x400); \
    translate_top(t->from); \
    rotate_top_zyx(t->turned); \
    draw(t, t->frame); \
    pop_matrix();

#define OPEN(draw, part) \
    Flying *w = (Flying *)t->at; \
    int i; \
 \
    switch (t->step) { \
    case 0: \
        t->frame = 0; \
        t->part = 1; \
        t->unknown_6c = 0; \
        t->step++; \
    case 1: \
        DRAW(draw) \
        if (++t->frame >= 10) { \
            t->frame = 9; \
            t->step++; \
        } \
        break; \
    case 2: \
        DRAW(draw) \
        if (++t->unknown_6c >= 20) t->step++; \
        break; \
    case 3: \
        DRAW(draw) \
        if (--t->frame < 0) { \
            t->frame = 0; \
            t->part = 0; \
            t->routine = (TaskRoutine)t->after; \
            t->step = t->step_after; \
            break; \
        } \
        break; \
    } \
    END_ALL

void step_06093E44(Jointed *t)
{
    OPEN(draw_0609D144, is_f)
}

void step_06094014(Jointed *t)
{
    OPEN(draw_0609D78C, is_g)
}

void step_06094200(Jointed *t)
{
    Flying *w = (Flying *)t->at;
    int i;

    switch (t->step) {
    case 0:
        t->time = 0;
        w->at[0] = 0x83400;
        w->at[2] = -0x145000;
        t->away[1] = 0;
        t->step++;
    case 1:
        w->at[1] = t->away[1] + ram_0607FB70[1];
        push_matrix();
        translate_top(t->at);
        rotate_top_y(0x400);
        translate_top_x(ram_060B24A0[t->act].at[0]);
        translate_top_y(ram_060B24A0[t->act].at[1]);
        translate_top_z(ram_060B24A0[t->act].at[2]);
        rotate_top_z(ram_060B24A0[t->act].angle[2]);
        rotate_top_y(ram_060B24A0[t->act].angle[1]);
        rotate_top_x(ram_060B24A0[t->act].angle[0]);
        draw_0609A524(t, t->frame);
        pop_matrix();
        t->routine = ram_060B24A0[t->act].routine;
        t->step = 0;
        break;
    }
    END_ALL
}

#define TO(a, to) \
    if (a > to) { \
        if (a - to < 68) a = to; \
        else a -= 68; \
    } else { \
        if (to - a < 68) a = to; \
        else a += 68; \
    }

#define DRAW_NOW(draw) \
    push_matrix(); \
    translate_top(w->at); \
    rotate_top_y(0x400); \
    translate_top(t->from); \
    rotate_top_zyx(t->turned); \
    draw(t, t->frame); \
    pop_matrix();

/* a hand or the tail is shot off: it turns round, smoking, and comes back to where it stood */
void step_06095B58(Jointed *t)
{
    Flying *w = (Flying *)t->at;
    int i;

    switch (t->step) {
    case 0:
        t->time = 80;
        t->unknown_70 = 0;
        w->speed[0] = -(t->from[0] / 80);
        w->speed[1] = -((t->from[1] + 0xc800) / 80);
        w->speed[2] = -(t->from[2] / 80);
        t->is_gone = 1;
        t->is_closed = 1;
        for (i = 0; i < 7; i++) t->can_be_shot[i] |= 2;
        t->step++;
    case 1:
        w->at[1] = t->away[1] + ram_0607FB70[1];
        t->from[0] += w->speed[0];
        t->from[1] += w->speed[1];
        t->from[2] += w->speed[2];
        t->turned[0] += 227;
        t->turned[1] += 170;
        DRAW_NOW(t->after)
        if (--t->time <= 0) t->step++;
        if (++t->unknown_70 >= 2) {
            Thrown *p = (Thrown *)add_task(t, step_060974AA);

            p->at[0] = t->seen_at[0];
            p->at[1] = t->seen_at[1];
            p->at[2] = t->seen_at[2];
            p->speed[0] = 0;
            p->speed[1] = ram_0607CF48.speed[1] + 0x100;
            p->speed[2] = 0;
            t->unknown_70 = 0;
        }
        break;
    case 2:
        t->time = 20;
        t->step++;
    case 3:
        w->at[1] = t->away[1] + ram_0607FB70[1];
        t->turned[0] += 113;
        t->turned[1] += 85;
        DRAW_NOW(t->after)
        if (--t->frame < 0) {
            if (--t->time <= 0) {
                t->turned[0] &= 0xfff;
                t->turned[1] &= 0xfff;
                t->turned[2] &= 0xfff;
                t->frame = 0;
                t->step++;
            }
        }
        break;
    case 4:
        t->time = 80;
        w->speed[0] = -48;
        w->speed[1] = 799;
        w->speed[2] = 53;
        t->step++;
    case 5:
        w->at[1] = t->away[1] + ram_0607FB70[1];
        t->from[0] += w->speed[0];
        t->from[1] += w->speed[1];
        t->from[2] += w->speed[2];
        TO(t->turned[0], 0xc00)
        TO(t->turned[1], -910)
        TO(t->turned[2], -0x800)
        DRAW_NOW(draw_06098E9C)
        if (--t->time <= 0) {
            t->step++;
        }
        break;
    case 6:
        w->at[1] = t->away[1] + ram_0607FB70[1];
        TO(t->turned[0], 0xc00)
        TO(t->turned[1], -910)
        TO(t->turned[2], -0x800)
        DRAW_NOW(draw_06098E9C)
        {
            short *a = t->turned;

            if (a[0] == 0xc00 && a[1] == -910 && a[2] == -0x800) {
                t->is_gone = 0;
                t->is_closed = 0;
                for (i = 0; i < 7; i++) t->can_be_shot[i] = 1;
                t->routine = (TaskRoutine)step_06094200;
                t->step = 0;
                break;
            }
        }
        break;
    }
}

/* it has lost all three: it straightens out, falls apart, and the way goes on */
void step_06096152(Jointed *t)
{
    Flying *w = (Flying *)t->at;
    int i;

    switch (t->step) {
    case 0:
        t->is_closed = 1;
        t->frame = 0;
        t->unknown_70 = 0;
        t->time = 34;
        w->speed[0] = -t->from[0] / 34;
        w->speed[1] = (0x3200 - t->from[1]) / 34;
        w->speed[2] = -t->from[2] / 34;
        t->turned[0] &= 0xfff;
        t->turned[1] &= 0xfff;
        t->turned[2] &= 0xfff;
        w->turn[0] = (0x400 - t->turned[0]) / 34;
        w->turn[1] = (0x800 - t->turned[1]) / 34;
        w->turn[2] = -t->turned[2] / 34;
        i = 0;
        do t->can_be_shot[i] |= 2;
        while (++i < 7);
        t->step++;
    case 1:
        w->at[1] = t->away[1] + ram_0607FB70[1];
        t->from[0] += w->speed[0];
        t->from[1] += w->speed[1];
        t->from[2] += w->speed[2];
        t->turned[0] += w->turn[0];
        t->turned[1] += w->turn[1];
        t->turned[2] += w->turn[2];
        DRAW_NOW(draw_06098E9C)
        if (--t->time <= 0) {
            t->step++;
        }
        break;
    case 2:
        w->at[1] = t->away[1] + ram_0607FB70[1];
        push_matrix();
        translate_top(w->at);
        rotate_top_y(0x400);
        break_0609E478(t, t->frame);
        pop_matrix();
        if (++t->frame >= 350) {
            t->step++;
        }
        break;
    case 3:
        t->time = 24;
        t->step++;
    case 4:
        if (--t->time <= 0) {
            t->step++;
        }
        break;
    case 5:
        add_task(t, step_06096E80);
        t->way = ram_0607CF48.number;
        t->step++;
    case 6:
        if (ram_0607CF48.number != t->way) {
            free_bodies_of(17, t->bodies);
            {
                Jointed *j = t;

                give_back_memory((Task *)t, j->seen);
                give_back_memory((Task *)t, j->places);
                if (!j->is_i) ram_06082940->gone++;
            }
            start_part(t->parent, 0x339);
            t->routine = 0;
            break;
        }
    }
}

#define LOSE(life, falls, seen) \
        t->life = 0; \
        p = (Thrown *)add_task(t, falls); \
        p->at[0] = t->seen[0]; \
        p->at[1] = t->seen[1]; \
        p->at[2] = t->seen[2];

/* what has no life left falls off; and after minutes it falls off without being shot */
void lose_parts_060969A2(Jointed *t)
{
    Thrown *p;

    if (!t->hit_a && t->life_a[0] <= 0) {
        t->is_a = 0;
        t->hit_a = 1;
        t->lost_tail = 0;
        LOSE(life_a[0], step_06096464, seen_tail)
    }
    if (!t->hit_b) {
        if (t->life_b <= ram_060B24B8[t->side_a]) t->side_a++;
        if (t->life_b <= 0) {
            t->is_b = 0;
            t->hit_b = 1;
            t->lost_side = 0;
            t->lost_other = 0;
            LOSE(life_b, step_06096622, seen_side)
        }
    }
    if (!t->hit_c) {
        if (t->life_c <= ram_060B24B8[t->side_b]) t->side_b++;
        if (t->life_c <= 0) {
            t->is_c = 0;
            t->hit_c = 1;
            t->lost_side = 0;
            t->lost_other = 0;
            LOSE(life_c, step_06096622, seen_other)
        }
    }
    {
        long n = t->life_a[0];

        n += t->life_b;
        n += t->life_c;
        ram_06082938 = n;
    }
    t->unknown_74++;
    if (t->unknown_74 == 7200) {
        t->life_b = 0;
        t->is_i = 1;
    } else if (t->unknown_74 == 10200) {
        t->life_c = 0;
        t->is_i = 1;
    } else if (t->unknown_74 == 10800) {
        t->life_a[0] = 0;
        t->is_i = 1;
    }
}

/* the end of the episode: the picture goes white, and three lists run */
void step_06096E80(Smoke *t)
{
    Runner *p;

    switch (t->step) {
    case 0:
        t->time = 0;
        t->count = 0;
        t->step++;
    case 1:
        set_06011412(5, ram_060B24C0, 8, 0);
        p = (Runner *)add_task(t, run_06015C98);
        p->list = ram_060C0250;
        p = (Runner *)add_task(t, run_06015C98);
        p->list = ram_060B2B90;
        p = (Runner *)add_task(t, run_06015C98);
        p->list = ram_060B2BA4;
        p = (Runner *)add_task(t, run_06015C98);
        p->list = ram_060B2BB8;
        t->step++;
    case 2:
        if (t->time == 570) ram_06084BD8 = 1;
        if (++t->time >= 600) {
            t->step++;
            break;
        }
        break;
    case 3:
        t->routine = 0;
        break;
    }
}
