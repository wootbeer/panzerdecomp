/* 060A1504: four kinds more, from one that only flies to one that loses its sides */
#include "foe.h"
extern void *ram_060C5ED0[4];
void step_060A2328(Flyer *t);
int touch_0609F760(long *at);
extern void *ram_060C4B2C[], *ram_060C4D7C[5];
extern long ram_060C4B34[], ram_060C4B44[], ram_060C4B6C[8][3], ram_060C4D1C[8][3];
extern short ram_060C4BCC[8][3];
/* a beam from one of the seven places of whoever shoots */
typedef struct {
    TASK
    Flyer *parent;
    long count, which;                  /* 14 */
    long at[3];                         /* 1C */
    short angle[3];                     /* 28 */
    Body body;                          /* 30 */
} Beam;
typedef struct { long from[3], to[3]; } Ends;
extern short ram_060C5F00[7][3], ram_060C5F2A[7], ram_060C5F38[8], ram_060C5F88[7][3], ram_060C5FB2[7], ram_060C5FC0[8];
extern long ram_060C5EE0[8], ram_060C5F48[8], ram_060C5F68[8];
void draw_060A26D0(Beam *t), draw_060A27CA(Beam *t);
void draw_060A2B9C(Ends *ends, long a, long b);
void translate_top_short(short *at);
void step_060A1D20(Flyer *t);
void step_060A25A8(Beam *t), break_060A2478(Flyer *t);
void look_060A2006(Flyer *t), lose_060A21A0(Flyer *t), lose_060A2228(Flyer *t), lose_060A22B0(Flyer *t);
void break_060A1DF0(Flyer *t);
typedef struct { char unknown_00[0x114]; long by[3]; } Swaying;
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
    t->life[0] = 3;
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
            t->life[0] = 0;
            break;
        case 1:
            switch (t->body.hit.c) {
            case 0:
            case 6:
                t->life[0] = 0;
                break;
            }
            break;
        }
    }
    if (t->life[0] <= 0) GO_ON(t, t->done = 0)
}

/* the further away, the simpler its shape; where its first part is drawn is where it can be hit */
void draw_060A185A(Flyer *t)
{
    short a[3];
    Vector at[5];
    long *places[5];
    long *move;
    long *parts, **p_places, depths;
    Matrix *m;
    int i;
    void **shape;

    for (i = 0; i < 5; i++) places[i] = &at[i][0];
    shape = ram_060C4B2C;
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
    for (i = 0; t->drawn_at[2] > ram_060C4B34[i]; i++, shape++) ;
    t->shape = *shape;
    move = t->move;
    parts = ram_060C4B44;
    p_places = places;
    depths = t->depths;
    draw_0602374C(t->shape, &move, t->now, (long *)&parts, (long *)&p_places, &depths);
    t->drawn_at[0] = places[0][0];
    t->drawn_at[1] = places[0][1];
    t->drawn_at[2] = places[0][2];
    pop_matrix();
}

/* it sways in eight steps, by its age and its number */
#define STEP (char)(t->age + t->time * 2 & 7)
void sway_060A19BC(Flyer *t)
{
    ((Swaying *)t)->by[0] = ram_060C4B6C[STEP][0];
    ((Swaying *)t)->by[1] = ram_060C4B6C[STEP][1];
    ((Swaying *)t)->by[2] = ram_060C4B6C[STEP][2];
    t->swing[0] = ram_060C4BCC[STEP][0];
    t->swing[1] = ram_060C4BCC[STEP][1];
    t->swing[2] = ram_060C4BCC[STEP][2];
}

/* five pieces fly off it, each its own way */
void break_060A1BA4(Flyer *t)
{
    int i;
    Flyer *p;
    Motion *m = (Motion *)t->old_at;

    transform_0601F224(t->drawn_at, m->at, ram_0607FD10);
    break_060A1DF0(t);
    for (i = 0; i < 5; i++) {
        p = (Flyer *)add_task(t, step_060A1D20);
        p->time = i;
        p->old_at[0] = m->at[0];
        p->old_at[1] = m->at[1];
        p->old_at[2] = m->at[2];
        p->speed[0] = ram_0607FB7C[0] + ram_060C4D1C[(char)(t->age + i & 7)][0];
        p->speed[1] = ram_0607FB7C[1] + ram_060C4D1C[(char)(t->age + i & 7)][1];
        p->speed[2] = ram_0607FB7C[2] + ram_060C4D1C[(char)(t->age + i & 7)][2];
        ((Falls *)p)->pull[0] = 0;
        ((Falls *)p)->pull[1] = -30;
        ((Falls *)p)->pull[2] = 0;
        p->shape = ram_060C4D7C[i];
    }
    PLAY(21, 127)
    t->routine = 0;
    ram_06082940->gone++;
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
    t->life[0] = 3;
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
            t->life[0] = 0;
            break;
        case 1:
            switch (t->body.hit.c) {
            case 0:
                t->life[0] -= 1;
                break;
            case 6:
                t->life[0] -= 3;
                break;
            }
            break;
        }
        look_060A2006(t);
    }
    if (t->life[0] <= 0) GO_ON(t, t->done = 0)
}

void look_060A2006(Flyer *t)
{
    switch (t->life[0]) {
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

/* what it still has flies off */
void break_060A2082(Flyer *t)
{
    Burst *p;

    break_060A2478(t);
    switch (t->own) {
    case 3:
        lose_060A22B0(t);
        lose_060A21A0(t);
        lose_060A2228(t);
        PUFF(Burst, p, step_0601B678, t->at)
        break;
    case 2:
        lose_060A22B0(t);
        lose_060A2228(t);
        PUFF(Burst, p, step_0601B678, t->at)
        break;
    case 1:
        lose_060A22B0(t);
        lose_060A21A0(t);
        PUFF(Burst, p, step_0601B678, t->at)
        break;
    case 0:
        lose_060A22B0(t);
        PUFF(Burst, p, step_0601B678, t->at)
        break;
    }
    PLAY(21, 127)
    t->routine = 0;
    ram_06082940->gone++;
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

/* it shoots from every part it still has */
void break_060A2478(Flyer *t)
{
    Motion *w = (Motion *)t->old_at;
    Burst *p;

    PUFF(Burst, p, step_0601B678, w->at)
}

#define FROM_PART(n) { \
    Beam *p = (Beam *)add_task(t, step_060A25A8); \
    p->which = n; \
}
void shoot_060A24C0(Flyer *t)
{
    int i;

    switch (t->own) {
    case 3:
        for (i = 0; i < 7; i++) FROM_PART(i)
        break;
    case 2:
        FROM_PART(0)
        i = 4;
        FROM_PART(i)
        i++;
        FROM_PART(i)
        i++;
        FROM_PART(i)
        break;
    case 1:
        for (i = 0; i < 4; i++) FROM_PART(i)
        break;
    case 0:
        FROM_PART(0)
        break;
    }
    PLAY(17, 127)
}

/* it grows for eight frames, and then leaves the same way */
#define FOLLOW \
    t->at[0] = t->parent->at[0]; \
    t->at[1] = t->parent->at[1]; \
    t->at[2] = t->parent->at[2]; \
    t->angle[0] = t->parent->angle[0]; \
    t->angle[1] = t->parent->angle[1]; \
    t->angle[2] = t->parent->angle[2];
void step_060A25A8(Beam *t)
{
    switch (t->step) {
    case 0:
        t->count = 0;
        t->body.place.group = 4;
        add_child((Body *)0, &t->body);
        t->step++;
    case 1:
        if (t->parent->routine == 0) {
            t->step = 3;
            return;
        }
        FOLLOW
        draw_060A26D0(t);
        if (++t->count > 8) {
            t->count = 0;
            t->step++;
        }
        break;
    case 2:
        if (t->parent->routine == 0) {
            t->step = 3;
            return;
        }
        FOLLOW
        draw_060A27CA(t);
        if (++t->count > 8) {
            t->count = 0;
            t->step++;
        }
        break;
    case 3:
        t->routine = 0;
        break;
    }
}

#define PLACE(places) \
    n = t->count < 7 ? t->count : 7; \
    push_matrix(); \
    translate_top(t->at); \
    rotate_top_y(t->angle[1]); \
    rotate_top_x(t->angle[0]); \
    rotate_top_z(t->angle[2]); \
    translate_top_short(places[t->which]);
#define GET(to) { \
    Matrix *m = top_matrix; \
    to[0] = (*m)[9]; \
    to[1] = (*m)[10]; \
    to[2] = (*m)[11]; }
#define HITS(kind, power) \
    add_to_layer(&t->body, ends->to); \
    HARMS(&t->body, kind, power, (long *)0) \
    t->body.is_hit = 0; \
    t->body.tests = 1; \
    set_line(&t->body, ends->to, ends->from);
void draw_060A26D0(Beam *t)
{
    Ends box, *ends;
    int n;

    PLACE(ram_060C5F00)
    ends = &box;
    GET(ends->from)
    translate_top_z(ram_060C5EE0[n]);
    GET(ends->to)
    pop_matrix();
    draw_060A2B9C(&box, ram_060C5F2A[t->which], ram_060C5F38[n]);
    HITS(0, 0)
}

void draw_060A27CA(Beam *t)
{
    Ends box, *ends;
    int n;

    PLACE(ram_060C5F88)
    translate_top_z(ram_060C5F68[n]);
    ends = &box;
    GET(ends->to)
    translate_top_z(ram_060C5F48[n]);
    GET(ends->from)
    pop_matrix();
    draw_060A2B9C(&box, ram_060C5FB2[t->which], ram_060C5FC0[n]);
    HITS(3, 10)
}
