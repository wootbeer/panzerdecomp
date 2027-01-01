/* 060A1504: four kinds more, from one that only flies to one that loses its sides */
#include "foe.h"
extern void *ram_060C5ED0[4];
void step_060A2328(Flyer *t);
int touch_0609F760(long *at);
void look_060A2006(Flyer *t), lose_060A21A0(Flyer *t), lose_060A2228(Flyer *t), lose_060A22B0(Flyer *t);
void break_060A1DF0(Flyer *t);
void rotate_top_xyz(Turn *angle);
void share_06023388(void *shape);

void init_060A1504(Flyer *t)
{
    int n;

    START_FLYER(0x2d23ac, 0, 1, 2)
    ram_06082940->shown++;
}

void step_060A155E(Flyer *t)
{
    CAN_BE_HIT(30, 1024)
    show_on_radar(t->at, 374);
}

void hit_060A1604(Flyer *t)
{
    GONE_IF_HIT
}

void break_060A1654(Flyer *t)
{
    Burst *p;
    Motion *m = (Motion *)t->old_at;

    PUFF(Burst, p, step_0601B678, m->at)
    PUFF(Burst, p, break_0601B748, m->at)
    PLAY(22, 127)
    t->routine = 0;
    ram_06082940->gone++;
}

void init_060A16E0(Flyer *t)
{
    int n;

    t->shape = (void *)0x2d28c0;
    t->depths = 0;
    t->life = 3;
    t->can_be_shot = 1;
    t->body.place.group = 2;
    n = add_child(0, &t->body);
    ram_06082940->shown++;
}

void step_060A171C(Flyer *t)
{
    long at[3];

    CAN_BE_HIT(32, 0x500)
    transform_0601F224(t->drawn_at, at, ram_0607FD10);
    show_on_radar(at, 374);
}

void hit_060A17D4(Flyer *t)
{
    if (t->body.is_hit != 0) {
        switch (t->body.hit.group) {
        case 0:
            t->life = 0;
            break;
        case 1:
            switch (t->body.hit.c) {
            case 0:
            case 6:
                t->life = 0;
                break;
            }
            break;
        }
    }
    if (t->life <= 0) GO_ON(t, t->done = 0)
}

/* a piece of it falls for forty turns, and goes off again where it touches something */
void step_060A1D20(Flyer *t)
{
    t->age++;
    if (t->age > 40) {
        t->routine = 0;
        return;
    }
    if (touch_0609F760(t->old_at)) {
        break_060A1DF0(t);
        t->routine = 0;
    }
    ADD(t->speed, ((Falls *)t)->pull)
    ADD(t->old_at, t->speed)
    push_matrix();
    translate_top(t->old_at);
    rotate_top_xyz(t->angle);
    share_06023208(t->shape);
    pop_matrix();
}

void break_060A1DF0(Flyer *t)
{
    Burst *p;
    Motion *m = (Motion *)t->old_at;

    PUFF(Burst, p, step_0601B678, m->at)
    PLAY(23, 127)
}

void init_060A1E4C(Flyer *t)
{
    int n;

    t->angle[0] = 0;
    t->angle[1] = 0;
    t->angle[2] = 0;
    t->shape = (void *)0x2d55fc;
    t->move = (long *)0x2d5938;
    t->unknown_144 = 0;
    t->now = 0;
    t->unknown_146 = 10;
    t->depths = 0;
    t->life = 3;
    t->own = 3;
    t->can_be_shot = 1;
    t->body.place.group = 2;
    n = add_child(0, &t->body);
    ram_06082940->shown++;
}

void step_060A1EB6(Flyer *t)
{
    CAN_BE_HIT(32, 2560)
    show_on_radar(t->at, 374);
}

void hit_060A1F60(Flyer *t)
{
    if (t->body.is_hit != 0) {
        switch (t->body.hit.group) {
        case 0:
            t->life = 0;
            break;
        case 1:
            switch (t->body.hit.c) {
            case 0:
                t->life -= 1;
                break;
            case 6:
                t->life -= 3;
                break;
            }
            break;
        }
        look_060A2006(t);
    }
    if (t->life <= 0) GO_ON(t, t->done = 0)
}

void look_060A2006(Flyer *t)
{
    switch (t->life) {
    case 3:
        t->own = 3;
        break;
    case 2:
        if (t->age & 1) {
            t->own = 2;
            lose_060A2228(t);
        } else {
            t->own = 1;
            lose_060A21A0(t);
        }
        break;
    case 1:
        if (t->own == 2) lose_060A21A0(t);
        else lose_060A2228(t);
    case 0:
        t->own = 0;
        break;
    }
    t->shape = ram_060C5ED0[t->own];
}

/* what it loses flies off to that side, and goes off after twenty turns or where it touches something */
void lose_060A21A0(Flyer *t)
{
    Flyer *p = (Flyer *)add_task(t, step_060A2328);

    p->old_at[0] = t->at[0];
    p->old_at[1] = t->at[1];
    p->old_at[2] = t->at[2];
    p->speed[0] = ram_0607CF48.speed[0] - 640;
    p->speed[1] = ram_0607CF48.speed[1];
    p->speed[2] = ram_0607CF48.speed[2] - 640;
    p->angle[0] = t->angle[0];
    p->angle[1] = t->angle[1];
    p->angle[2] = t->angle[2];
    ((Falls *)p)->turn[1] = -204;
    ((Falls *)p)->turn[2] = -51;
    p->shape = (void *)0x2d55dc;
}

/* what it loses flies off to that side, and goes off after twenty turns or where it touches something */
void lose_060A2228(Flyer *t)
{
    Flyer *p = (Flyer *)add_task(t, step_060A2328);

    p->old_at[0] = t->at[0];
    p->old_at[1] = t->at[1];
    p->old_at[2] = t->at[2];
    p->speed[0] = ram_0607CF48.speed[0] + 640;
    p->speed[1] = ram_0607CF48.speed[1];
    p->speed[2] = ram_0607CF48.speed[2] + 640;
    p->angle[0] = t->angle[0];
    p->angle[1] = t->angle[1];
    p->angle[2] = t->angle[2];
    ((Falls *)p)->turn[1] = 204;
    ((Falls *)p)->turn[2] = 51;
    p->shape = (void *)0x2d55ec;
}

/* what it loses flies off to that side, and goes off after twenty turns or where it touches something */
void lose_060A22B0(Flyer *t)
{
    Flyer *p = (Flyer *)add_task(t, step_060A2328);

    p->old_at[0] = t->at[0];
    p->old_at[1] = t->at[1];
    p->old_at[2] = t->at[2];
    p->speed[0] = ram_0607CF48.speed[0];
    p->speed[1] = ram_0607CF48.speed[1];
    p->speed[2] = ram_0607CF48.speed[2];
    p->angle[0] = t->angle[0];
    p->angle[1] = t->angle[1];
    p->angle[2] = t->angle[2];
    ((Falls *)p)->turn[0] = -102;
    p->shape = (void *)0x2d55cc;
}

void step_060A2328(Flyer *t)
{
    Burst *p;

    t->age++;
    if (t->age > 20 || touch_0609F760(t->old_at)) {
        PUFF(Burst, p, step_0601B678, t->old_at)
        PLAY(21, 127)
        t->routine = 0;
        return;
    }
    ADD(t->speed, ((Falls *)t)->pull)
    ADD(t->old_at, t->speed)
    ADD(((Falls *)t)->turn, ((Falls *)t)->spin)
    ADD(t->angle, ((Falls *)t)->turn)
    push_matrix();
    translate_top(t->old_at);
    rotate_top_xyz(t->angle);
    share_06023388(t->shape);
    pop_matrix();
}
