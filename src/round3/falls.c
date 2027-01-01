/* 060964F2: how the boss of the third episode loses its halves, and goes on without them */
#include "body.h"
typedef void (*BossRoutine)(Boss *);
typedef struct { long unknown_00, unknown_04, now, whole; } Gauge;
extern Gauge ram_06082930;
extern short first_sound;
extern long ram_0607FB78[], ram_0607FB84[];
extern short ram_060B886C[2], ram_060B8870[2];  /* how many pictures a step's halves have */
extern void (*ram_060B8864[2])(Boss *t, short n);
void step_06091808(Boss *t);
void throw_06091B94(Boss *t);
void close_06091730(Boss *t);
void close_0609174C(Boss *t);
void hit_06091056(Boss *t, struct Body **place);
void step_060921C2(Boss *t);
void step_0609258C(Boss *t);
void throw_06091B04(Boss *t);
void throw_06091B42(Boss *t);
void step_06096660(Boss *t);
void step_06096C60(Boss *t);
void lose_06096D96(Boss *t);
void turn_06094FCA(Boss *t);
void move_06094EE4(Boss *t, long goal, long ahead, short to_turn, short then);
void step_0609266E(Boss *t);
void step_0609448C(Boss *t);
void close_06091768(Boss *t);
void step_060933C8(Boss *t);
void step_0609360C(Boss *t);
void step_06093838(Boss *t);
void step_06093A6E(Boss *t);
void step_06095430(Boss *t);
void step_060964F2(Boss *t);
void step_06096840(Boss *t);
void step_060969E8(Boss *t);
void step_06096E40(Boss *t);
void step_06096EA8(Boss *t);
void step_06097B9C(Boss *t);
void step_06097D10(Boss *t);
void step_06097E62(Boss *t);
void step_060980FC(Boss *t);
void step_060982F0(Boss *t);
void move_06094ED0(Boss *t, long goal, long ahead, char then);
void fly_06094F00(Boss *t);
int set_way_06095144(Boss *t, int way);
char step_060951C6(Boss *t);
void go_06095352(Boss *t, BossRoutine routine);
#define go_on(t_, routine_) { \
    TaskRoutine routine = (TaskRoutine)routine_; \
    Boss *b = t_; \
    b->routine = routine; \
    b->unknown_1e6 = 0; \
    b->step = 0; \
}
#define SHOW_IT(shape) { \
    long *move = 0, parts = 0, places = 0, depths = 0; \
    draw_0602374C((void *)shape, &move, 0, &parts, &places, &depths); \
}

void step_060964F2(Boss *t)
{
    switch (t->step) {
    case 0:
        t->count = 0;
        t->by[0] = 0;
        t->by[1] = 0;
        t->by[2] = ram_0607FB84[0] / 2;
        throw_06091B04(t);
        {
            Sound *s = &sounds[first_sound--];
            s->what = 13;
            s->side = 2;
            s->volume = 0;
            sounds[first_sound].what = -1;
        }
        PLAY(22, 127)
        t->step++;
        break;
    case 1:
        if (++t->count >= 99) {
            t->count = 98;
            t->wait = 200;
            t->by[2] = 0;
            t->step++;
        }
        break;
    case 2:
        if (--t->wait <= 0) t->routine = 0;
        break;
    }
    t->at[0] += t->by[0];
    t->at[1] += t->by[1];
    t->at[2] += t->by[2];
    push_matrix();
    translate_top(t->at);
    rotate_top_y(t->aims);
    draw_06098C2C(t, t->count, t->count);
    pop_matrix();
}

void step_06096660(Boss *t)
{
    switch (t->step) {
    case 0:
        close_06091730(t);
        t->count = 0;
        t->by[0] = 0;
        t->by[1] = (-20322 - t->at[1]) / 166;
        t->by[2] = ram_0607FB84[0] / 2;
        throw_06091B04(t);
        {
            Sound *s = &sounds[first_sound--];
            s->what = 13;
            s->side = 2;
            s->volume = 0;
            sounds[first_sound].what = -1;
        }
        PLAY(22, 127)
        t->step++;
        break;
    case 1:
        if (++t->count >= 100) {
            t->count = 99;
            t->wait = 66;
            t->by[2] = 0;
            throw_06091B42(t);
            if (t->left <= 0 && t->begun == 0) add_task(t, step_06091808);
            t->step++;
        }
        break;
    case 2:
        if (--t->wait <= 20) t->step++;
        break;
    case 3:
        if (--t->wait <= 0) t->routine = 0;
        break;
    }
    t->at[0] += t->by[0];
    t->at[1] += t->by[1];
    t->at[2] += t->by[2];
    if (t->step < 3) {
        push_matrix();
        translate_top(t->at);
        rotate_top_y(t->aims);
        draw_060989AC(t, t->count, t->other_half, t->other_count);
        pop_matrix();
    } else {
        push_matrix();
        translate_top(t->at);
        rotate_top_y(t->aims);
        see_06098A40(t, t->count, t->other_half, t->other_count);
        pop_matrix();
    }
}

void step_06096840(Boss *t)
{
    Motion *m = (Motion *)t->at;

    switch (t->step) {
    case 0:
        t->wait = 72;
        m->speed[0] = (0x1e00 - m->at[0]) / t->wait;
        m->speed[1] = (0x1e00 - m->at[1]) / t->wait;
        m->speed[2] = (ram_0607FB78[0] - m->at[2] - 26368) / t->wait + ram_0607FB84[0];
        t->turning = (short)2161 / t->wait;
        t->next_left = t->left * 2 / 3;
        t->next_right = t->left / 3;
        t->step++;
    case 1:
        if (--t->wait <= 0) {
            go_06095352(t, step_06096C60);
            break;
        }
    }
    {
        int left;

        if (((left = (-t->aims + t->turning) & 0xfff) >= 0x800 ? left - 0x1000 : left) >= 0) t->aims = 0;
        else t->aims -= t->turning;
    }
    m->at[0] += m->speed[0];
    m->at[1] += m->speed[1];
    m->at[2] += m->speed[2];
    hit_06091056(t, t->place);
    lose_06096D96(t);
    if (t->left <= 0) go_06095352(t, step_06096660);
    push_matrix();
    translate_top(t->at);
    rotate_top_y(t->aims);
    draw_06098BAA(t, 199, 0, 0);
    pop_matrix();
    show_on_radar(m->at, 374);
}

void step_060969E8(Boss *t)
{
    Motion *m = (Motion *)t->at;

    switch (t->step) {
    case 0:
        t->wait = 72;
        m->speed[0] = (-0x3200 - m->at[0]) / t->wait;
        m->speed[1] = (0x1e00 - m->at[1]) / t->wait;
        m->speed[2] = (ram_0607FB70[2] - m->at[2]) / t->wait + ram_0607FB7C[2];
        t->turning = 0;
        t->next_left = t->left * 2 / 3;
        t->next_right = t->left / 3;
        t->step++;
    case 1:
        if (--t->wait <= 36) t->step++;
        break;
    case 2:
        t->turning = 20;
        t->step++;
    case 3:
        if (--t->wait <= 0) t->step++;
        break;
    case 4:
        t->wait = 72;
        m->speed[0] = (0x1e00 - m->at[0]) / t->wait;
        m->speed[1] = (0x1e00 - m->at[1]) / t->wait;
        m->speed[2] = (ram_0607FB70[2] - m->at[2] - 0x6700) / t->wait + ram_0607FB7C[2];
        t->step++;
    case 5:
        if (--t->wait <= 0) {
            go_06095352(t, step_06096C60);
            break;
        }
    }
    {
        int left;

        if (((left = (-t->aims + t->turning) & 0xfff) >= 0x800 ? left - 0x1000 : left) >= 0) t->aims = 0;
        else t->aims -= t->turning;
    }
    m->at[0] += m->speed[0];
    m->at[1] += m->speed[1];
    m->at[2] += m->speed[2];
    hit_06091056(t, t->place);
    lose_06096D96(t);
    if (t->left <= 0) go_06095352(t, step_06096660);
    push_matrix();
    translate_top(t->at);
    rotate_top_y(t->aims);
    draw_06098BAA(t, 199, 0, 0);
    pop_matrix();
    show_on_radar(m->at, 374);
}

void step_06096C60(Boss *t)
{
    Motion *m = (Motion *)t->at;

    switch (t->step) {
    case 0:
        m->speed[0] = 0;
        m->speed[1] = -42;
        m->speed[2] = ram_0607FB84[0];
        t->turns_by = 25;
        t->age = 0;
        t->wait = 0;
        t->step++;
    case 1:
        if ((t->age += 1) >= 60) {
            t->age = 0;
            m->speed[1] = 42;
            t->step++;
        }
        break;
    case 2:
        if ((t->age += 1) >= 60) {
            t->age = 0;
            m->speed[1] = -42;
            t->step++;
        }
        break;
    case 3:
        lose_0609BD9C(t, t->wait);
        t->wait = (t->wait + 1) & 3;
        t->step = 1;
        break;
    }
    t->turn += t->turns_by;
    m->at[0] += m->speed[0];
    m->at[1] += m->speed[1];
    m->at[2] += m->speed[2];
    hit_06091056(t, t->place);
    lose_06096D96(t);
    if (t->left <= 0) go_06095352(t, step_06096660);
    push_matrix();
    translate_top(t->at);
    rotate_top_y(t->aims);
    draw_06098BAA(t, 199, 0, 0);
    pop_matrix();
    show_on_radar(m->at, 374);
}

void lose_06096D96(Boss *t)
{
    if (t->left < t->next_left) {
        Boss *p;

        if (!t->left_gone) t->left_gone = 1;
        else if (!t->right_gone) t->right_gone = 1;
        else {
            t->left = t->next_left = 0;
            return;
        }
        t->left = t->next_left;
        t->next_left = t->next_right;
        p = (Boss *)add_task(t, step_06096E40);
        p->at[0] = t->at[0];
        p->at[1] = t->at[1];
        p->at[2] = t->at[2];
        p->aims = t->aims;
    }
}

void step_06096E40(Boss *t)
{
    push_matrix();
    translate_top(t->at);
    rotate_top_y(t->aims);
    draw_06099124(t, t->count);
    pop_matrix();
    if (++t->count >= 60) t->routine = 0;
}

void step_06097B9C(Boss *t)
{
    switch (t->step) {
    case 0:
        close_0609174C(t);
        t->count = 0;
        t->by[0] = 0;
        t->by[1] = 0;
        t->by[2] = ram_0607FB84[0] / 2;
        throw_06091B94(t);
        {
            Sound *s = &sounds[first_sound--];
            s->what = 14;
            s->side = 2;
            s->volume = 0;
            sounds[first_sound].what = -1;
        }
        PLAY(22, 127)
        t->step++;
        break;
    case 1:
        if (++t->count >= 100) {
            t->wait = 200;
            t->count = 99;
            t->by[0] = -716;
            t->step++;
        }
        break;
    case 2:
        if (--t->wait <= 0) t->routine = 0;
        break;
    }
    t->at[0] += t->by[0];
    t->at[1] += t->by[1];
    t->at[2] += t->by[2];
    push_matrix();
    translate_top(t->at);
    rotate_top_y(t->aims);
    draw_06098CA8(t, t->count);
    pop_matrix();
}

void step_06097D10(Boss *t)
{
    switch (t->step) {
    case 0:
        t->count = 0;
        t->by[0] = 0;
        t->by[1] = 0;
        t->by[2] = ram_0607FB84[0] / 2;
        throw_06091B94(t);
        {
            Sound *s = &sounds[first_sound--];
            s->what = 14;
            s->side = 2;
            s->volume = 0;
            sounds[first_sound].what = -1;
        }
        PLAY(22, 127)
        t->step++;
        break;
    case 1:
        if (++t->count >= 200) {
            t->wait = 200;
            t->count = 199;
            t->by[2] = 0;
            if (t->right <= 0 && t->begun == 0) add_task(t, step_06091808);
            t->step++;
        }
        break;
    case 2:
        if (--t->wait <= 0) t->routine = 0;
        break;
    }
    t->at[0] += t->by[0];
    t->at[1] += t->by[1];
    t->at[2] += t->by[2];
    push_matrix();
    translate_top(t->at);
    rotate_top_y(t->aims);
    draw_06098B60(t, t->count);
    pop_matrix();
}

void step_06097E62(Boss *t)
{
    Motion *m = (Motion *)t->at;

    switch (t->step) {
    case 0:
        t->wait = 15;
        m->unknown_28[1] = -78;
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = (ram_0607FB78[0] - m->at[2] - 0xa000) / t->wait + ram_0607FB84[0];
        t->half = 1;
        t->count = 16;
        t->step++;
    case 1:
        if (t->wait == 2) {
            t->count = 1;
            set_way_06095144(t, 3);
        }
        if (--t->wait <= 0) t->step++;
        break;
    case 2:
        t->wait = 108;
        m->speed[0] = 0;
        m->speed[2] = 0;
        move_06094ED0(t, 0, 0x7800, 4);
        t->step++;
    case 3:
        if (t->wait == 2) set_way_06095144(t, 2);
        fly_06094F00(t);
        break;
    case 4:
        t->wait = 108;
        m->speed[0] = 0;
        m->speed[2] = 0;
        t->turning = 102;
        set_way_06095144(t, 3);
        move_06094EE4(t, 0, 0x7800, 0x800, 6);
        t->step++;
    case 5:
        turn_06094FCA(t);
        if (t->wait == 2) set_way_06095144(t, 3);
        break;
    case 6:
        go_06095352(t, step_060982F0);
        break;
    }
    t->by[0] += t->pull[0];
    t->by[1] += t->pull[1];
    t->by[2] += t->pull[2];
    t->at[0] += t->by[0];
    t->at[1] += t->by[1];
    t->at[2] += t->by[2];
    if (m->at[1] < 0x500) m->at[1] = 0x500;
    hit_06091056(t, t->place);
    push_matrix();
    translate_top(t->at);
    rotate_top_y(t->aims);
    ram_060B8864[t->half](t, t->count);
    pop_matrix();
    step_060951C6(t);
    t->age++;
    show_on_radar(t->at, 374);
    if (t->right <= 0 && t->stays) go_06095352(t, step_06097D10);
    if (t->right <= 0) close_0609174C(t);
}
