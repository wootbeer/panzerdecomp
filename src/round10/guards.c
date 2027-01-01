/* 06099E2C: those around the large one of the last episode, and one that is drawn twice as large */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct {
    ENEMY_AT
    short life;                         /* 14E */
    short unknown_150[2];
    Body body;                          /* 154 */
} Small;
typedef struct {
    ENEMY_AT
    short unknown_14e;
    Moving moving;                      /* 150 */
    long unknown_164[3];
    Body body;                          /* 170 */
    short can_be_shot, life[1];         /* 1F0 */
} Guard;
typedef struct { ENEMY_AT short unknown_14e[21], left; } Leader;        /* 178: how many there are */
extern char ram_060A0120[], ram_060A0134[], ram_060A0148[], ram_060A015C[], ram_060A0170[], ram_060A0184[], ram_060A0198[], ram_060A01AC[];
extern char ram_060A01C0[], ram_060A01D4[], ram_060A01E8[], ram_060A01FC[], ram_060A0210[], ram_060A0224[], ram_060A0238[], ram_060A024C[];
extern Moment ram_060A02E4[];
void add_06099620(void *t, long *at, long *speed);
void draw_shown(void *t);

void add_06099E2C(Task *t, long i)
{
    switch (i & 7) {
    case 0:
        add_06015C7C(t, ram_060A0120);
        break;
    case 1:
        add_06015C7C(t, ram_060A0134);
        break;
    case 2:
        add_06015C7C(t, ram_060A0148);
        break;
    case 3:
        add_06015C7C(t, ram_060A015C);
        break;
    case 4:
        add_06015C7C(t, ram_060A0170);
        break;
    case 5:
        add_06015C7C(t, ram_060A0184);
        break;
    case 6:
        add_06015C7C(t, ram_060A0198);
        break;
    case 7:
        add_06015C7C(t, ram_060A01AC);
        break;
    }
}

void add_06099EB8(Task *t, long i)
{
    switch (i & 7) {
    case 0:
        add_06015C7C(t, ram_060A01C0);
        break;
    case 1:
        add_06015C7C(t, ram_060A01D4);
        break;
    case 2:
        add_06015C7C(t, ram_060A01E8);
        break;
    case 3:
        add_06015C7C(t, ram_060A01FC);
        break;
    case 4:
        add_06015C7C(t, ram_060A0210);
        break;
    case 5:
        add_06015C7C(t, ram_060A0224);
        break;
    case 6:
        add_06015C7C(t, ram_060A0238);
        break;
    case 7:
        add_06015C7C(t, ram_060A024C);
        break;
    }
}

#define COME_FROM_PARENT \
    t->old_at[0] = ((Guard *)t->parent)->at[0]; \
    t->old_at[1] = ((Guard *)t->parent)->at[1]; \
    t->old_at[2] = ((Guard *)t->parent)->at[2];

void init_06099F44(Guard *t)
{
    Moving *m = &t->moving;
    int n;

    COME_FROM_PARENT
    SHOW(ram_060A02E4, 13, 136, 0xf294)
    t->life[0] = 1;
    t->can_be_shot = 1;
    t->body.place.group = 2;
    n = add_child(0, &t->body);
}

void init_06099FCC(Guard *t)
{
    t->shape = (void *)0x2b5338;
    t->move = (long *)0x2b54c0;
    t->unknown_146 = 9;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = 0;
    t->life[0] = 1;
    t->can_be_shot = 1;
    t->body.place.group = 2;
    add_child(0, &t->body);
    COME_FROM_PARENT
}

void draw_0609A03C(Guard *t)
{
    Matrix *m;

    push_matrix();
    translate_top(t->at);
    m = top_matrix;
    t->drawn_at[0] = (*m)[9];
    t->drawn_at[1] = (*m)[10];
    t->drawn_at[2] = (*m)[11];
    draw_moving(&t->moving);
    next_picture(&t->moving);
    pop_matrix();
}

#define SMALL_CAN_HIT(how, power) { \
    Body *b; \
    b = &t->body; \
    b->place.c = how; \
    b->place.d = power; \
    if (t->from) { \
        b->place.at[0] = t->from[0]; \
        b->place.at[1] = t->from[1]; \
        b->place.at[2] = t->from[2]; \
    } else { \
        b->place.at[0] = 0; \
        b->place.at[1] = 0; \
        b->place.at[2] = 0; \
    } \
    t->body.is_hit = 0; \
    t->body.tests = 1; }

void step_0609A0B0(Guard *t)
{
    add_to_layer(&t->body, t->drawn_at);
    SMALL_CAN_HIT(4, 10)
    set_sphere(&t->body, t->drawn_at, 1280);
    add_target(t, t->drawn_at, &t->can_be_shot, 0, t->drawn_at);
    show_on_radar(t->at, 374);
}

void hit_0609A13E(Guard *t)
{
    if (t->body.is_hit != 0) {
        switch (t->body.hit.group) {
        case 0:
            t->life[0] = 0;
            break;
        case 1:
            switch (t->body.hit.c) {
            case 0:
            case 1:
            case 2:
                t->life[0] -= 1;
                break;
            case 6:
            case 7:
            case 8:
                t->life[0] -= 5;
                break;
            }
            break;
        }
    }
    if (t->life[0] <= 0) GO_ON(t, t->done = 3)
    if (((Leader *)t->parent)->left <= 1) GO_ON(t, t->done = 2)
}

void break_0609A216(Guard *t)
{
    Motion *from = (Motion *)t->old_at;

    add_06099620(t, t->drawn_at, from->speed);
    PLAY(30, 127)
    t->routine = 0;
}

void go_0609A266(Guard *t)
{
    GO_ON(t, t->done = 3)
}

void init_0609A29C(Small *t)
{
    int n;

    t->shape = (void *)0x2b8198;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = 0;
    t->life = 1;
    t->body.place.group = 2;
    n = add_child(0, &t->body);
}

/* twice as large */
void draw_0609A2DC(Small *t)
{
    push_matrix();
    scale_top_x(0x20000);
    scale_top_y(0x20000);
    scale_top_z(0x20000);
    draw_shown(t);
    pop_matrix();
}

void step_0609A334(Small *t)
{
    add_to_layer(&t->body, t->drawn_at);
    SMALL_CAN_HIT(4, 32)
    set_sphere(&t->body, t->drawn_at, 1280);
    show_on_radar(t->at, 374);
}

void hit_0609A3A6(Small *t)
{
    if (t->body.is_hit != 0) {
        switch (t->body.hit.group) {
        case 0:
            break;
        case 1:
            switch (t->body.hit.c) {
            case 0:
                break;
            case 6:
                break;
            }
            break;
        }
    }
}

void place_0609A3EC(Small *t)
{
    t->at[0] = 0;
    t->at[1] = 0x9200;
    t->at[2] = ram_0607FB70[2] / 2 + 0x348a4;
    t->angle[1] = 2048;
    push_matrix();
    scale_top_x(0x20000);
    scale_top_y(0x20000);
    scale_top_z(0x20000);
    draw_shown(t);
    pop_matrix();
}
