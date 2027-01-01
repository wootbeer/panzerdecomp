/* 06098788-060990A0: the fifth episode's large ones: two pairs of bodies, five places to aim at; when beaten they fall */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { Body *body[2]; } HungPair;
typedef struct { long at[3], speed[3], more[4], push[3]; } Flight;
typedef struct { long at[3], size; } Round;
typedef struct Paired Paired;
typedef struct { long at[3]; short angle[3], until; void (*come)(Paired *t), (*go)(Paired *t), (*hurt)(Paired *t); } Plan;
struct Paired {
    TASK
    Task *parent;
    Plan *plan;                         /* 14: where it starts and what it does, until which part of the way */
    long unknown_18[5];
    Flight flight;                      /* 2C */
    long unknown_60;
    short angle[3], unknown_6a;         /* 64 */
    HungPair second, first;             /* 6C */
    long place_a[3], place_b[3];        /* 7C */
    long aim_a[3], aim_b[3], wait;      /* 94 */
    short turn, life[1];                /* B0 */
    char is_beaten;                     /* B4 */
    short flags_a[2], flags_b[3];       /* B6 */
};
typedef struct { TASK Task *parent; long at[3], speed[3]; } Smoke;
typedef struct { char unknown_00[104]; long to[3]; } Flash;
extern Round ram_060BCC9C[4];
extern long ram_060BCC84[], ram_060BCC90[], ram_060BCCDC[], ram_060BCCE8[], ram_0607FD10[];
void share_06023408(void *shape, long shade);
int is_in_view(long width, long depth);
long shade_0609C96A(long depth);
void step_0601D070(Flash *t);
void step_0609BE30(Smoke *t), step_0609C00E(Smoke *t), step_0609C3D6(Smoke *t);
void show_06098B10(Paired *t), begin_06098E6C(Paired *t), free_06098EDE(Paired *t);
int hurt_06098F08(Paired *t);
void draw_0609CA46(void *a, void *b, short angle, long c, long d);
#define DEPTH (*(long *)((char *)top_matrix + 44))
typedef struct { long at[3]; } Three;
#define TOUCHES(part) { \
    Body *b = part; \
    b->place.c = 6; \
    b->place.d = 30; \
    if (from) { \
long *v = from->at; b->place.at[0] = v[0]; b->place.at[1] = v[1]; b->place.at[2] = v[2]; \
    } else { \
        b->place.at[0] = 0; \
        b->place.at[1] = 0; \
        b->place.at[2] = 0; \
    } } \
    part->is_hit = 0; \
    part->tests = 1;

/* it stops the sound that plays first */
#define STOP_PLAYING(n) { \
    Sound *s = &sounds[first_sound--]; \
    s->what = n; \
    s->side = 2; \
    s->volume = 0; \
    sounds[first_sound].what = -1; \
}

void step_06098788(Paired *t)
{
    Flight *f = &t->flight;
    Plan *plan = t->plan;

    switch (t->step) {
    case 0:
        ram_06082940->shown++;
        PLAY(16, 127)
        COPY(f->at, plan->at)
        t->angle[0] = plan->angle[0];
        t->angle[1] = plan->angle[1];
        t->angle[2] = plan->angle[2];
        begin_06098E6C(t);
        t->life[0] = 120;
        t->step++;
    case 1:
        if (ram_0607CF48.number == plan->until) t->step = 4;
        plan->come(t);
        show_on_radar(f->at, 0x176);
        if (hurt_06098F08(t)) t->step = 2;
        push_matrix();
        translate_top(f->at);
        rotate_top_y(t->angle[1]);
        show_06098B10(t);
        pop_matrix();
        if (t->is_beaten) {
            plan->hurt(t);
            t->turn++;
        } else plan->go(t);
        if (++t->turn >= 36) t->turn = 0;
        break;
    case 2:
        t->flags_b[0] |= 2;
        t->flags_b[1] |= 2;
        t->flags_b[2] |= 2;
        t->flags_a[0] |= 2;
        t->flags_a[1] |= 2;
        {
            Smoke *p = (Smoke *)add_task(t, step_0609BE30);

            COPY(p->at, f->at)
            COPY(p->speed, f->speed)
        }
        PLAY(19, 127)
        t->wait = 0;
        f->push[0] = 0;
        f->push[1] = -6;
        f->push[2] = 0;
        t->turn = 0;
        t->wait = 0;
        ram_06082940->gone++;
        t->step++;
    case 3:
        if (f->at[1] < 0) {
            Smoke *p = (Smoke *)add_task(t, step_0609C3D6);

            p->at[0] = f->at[0];
            p->at[1] = 0;
            p->at[2] = f->at[2];
            PLAY(20, 127)
            t->step = 4;
        }
        ADD(f->speed, f->push)
        ADD(f->at, f->speed)
        if (++t->wait >= 6) {
            Smoke *p = (Smoke *)add_task(t, step_0609C00E);

            COPY(p->at, f->at)
            t->wait = 0;
        }
        if (t->turn < 99) t->turn++;
        push_matrix();
        translate_top(f->at);
        rotate_top_y(t->angle[1]);
        draw_0609CA46((void *)0x2924a0, (void *)0x296730, t->turn, 0, 0);
        pop_matrix();
        break;
    case 4:
        STOP_PLAYING(16)
        free_06098EDE(t);
        t->routine = 0;
        break;
    }
}

void show_06098B10(Paired *t)
{
    long at[3];
    Three by;
    Three *from = &by;
    Flight *f = &t->flight;
    long *m;

    from->at[0] = f->speed[0] - ram_0607FB7C[0];
    from->at[1] = f->speed[1] - ram_0607FB7C[1];
    from->at[2] = f->speed[2] - ram_0607FB7C[2];
    m = *top_matrix;
    transform_0601F2BC(ram_060BCC9C[0].at, at, m);
    add_to_layer(t->second.body[0], at);
    TOUCHES(t->second.body[0])
    set_sphere(t->second.body[0], at, ram_060BCC9C[0].size);
    transform_0601F2BC(ram_060BCCDC, at, m);
    transform_0601F224(at, t->aim_a, ram_0607FD10);
    add_target(t, t->aim_a, &t->flags_a[0], 0, at);
    add_target(t, t->aim_a, &t->flags_a[1], 0, at);
    transform_0601F224(ram_060BCC9C[1].at, at, m);
    TOUCHES(t->second.body[1])
    set_sphere(t->second.body[1], at, ram_060BCC9C[1].size);
    transform_0601F2BC(ram_060BCC9C[2].at, at, m);
    add_to_layer(t->first.body[0], at);
    TOUCHES(t->first.body[0])
    set_sphere(t->first.body[0], at, ram_060BCC9C[2].size);
    transform_0601F2BC(ram_060BCCE8, at, m);
    transform_0601F224(at, t->aim_b, ram_0607FD10);
    add_target(t, t->aim_b, &t->flags_b[0], 0, at);
    add_target(t, t->aim_b, &t->flags_b[1], 0, at);
    add_target(t, t->aim_b, &t->flags_b[2], 0, at);
    transform_0601F2BC(ram_060BCC9C[3].at, at, m);
    TOUCHES(t->first.body[1])
    set_sphere(t->first.body[1], at, ram_060BCC9C[3].size);
    transform_0601F2BC(ram_060BCC84, at, m);
    transform_0601F224(at, t->place_a, ram_0607FD10);
    transform_0601F2BC(ram_060BCC90, at, m);
    transform_0601F224(at, t->place_b, ram_0607FD10);
    if ((*top_matrix)[11] < 0xfa00) draw_0609CA46((void *)0x2924a0, (void *)0x292bc0, t->turn, 0, 0);
    else if (is_in_view(*(long *)0x2924bc, *(long *)0x2924b8)) share_06023408((void *)0x29298c, shade_0609C96A(DEPTH));
}

typedef struct { Body *body[1]; } HungPart;
typedef struct { char unknown_00[108]; HungPart second[2], first[2]; } Hung;

void begin_06098E6C(Paired *p)
{
    Hung *t = (Hung *)p;

    new_bodies(2, t->first);
    new_bodies(2, t->second);
    t->first[0].body[0]->place.group = 2;
    add_child(0, t->first[0].body[0]);
    t->second[0].body[0]->place.group = 2;
    add_child(0, t->second[0].body[0]);
    add_child(t->first[0].body[0], t->first[1].body[0]);
    add_child(t->second[0].body[0], t->second[1].body[0]);
}

void free_06098EDE(Paired *t)
{
    free_bodies_of(2, t->first.body);
    free_bodies_of(2, t->second.body);
}

#define HURTS(pair) \
    if (pair.body[0]->is_hit && pair.body[1]->is_hit) { \
        long *to; \
        Flash *f; \
 \
        switch (pair.body[1]->hit.c) { \
        case 0: \
            t->life[0] -= 6; \
            break; \
        case 6: \
            t->life[0] -= 12; \
            break; \
        } \
        if (t->life[0] > 0) { \
            to = pair.body[1]->touched; \
            f = (Flash *)add_task(t, step_0601D070); \
            f->to[0] = to[0]; \
            f->to[1] = to[1]; \
            f->to[2] = to[2]; \
            PLAY(18, 127) \
            if (t->life[0] - 60 < 0) t->is_beaten = 1; \
        } else return 1; \
    }

int hurt_06098F08(Paired *t)
{
    HURTS(t->first)
    HURTS(t->second)
    return 0;
}
