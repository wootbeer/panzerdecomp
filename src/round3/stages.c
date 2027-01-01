/* 06092134: what the boss of the third episode does, stage by stage: how it comes, jumps from one side of the way to the other, walks and falls */
#include "body.h"
typedef void (*BossRoutine)(Boss *);
typedef struct { long unknown_00, unknown_04, now, whole; } Gauge;
extern Gauge ram_06082930;
extern short first_sound;
extern long ram_0607FB74;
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

void step_06092134(Boss *t)
{
    long *list = t->list;

    switch (t->step) {
    case 0:
        ram_06082940[0].shown++;
        t->one = (Boss *)add_task(t, step_06095430);
        t->one->list = (long *)list[0];
        t->other = (Boss *)add_task(t, step_06096EA8);
        t->other->list = (long *)list[1];
        t->wait = 329;
        t->step++;
    case 1:
        if (--t->wait <= 0) {
            t->one->ready = 1;
            t->other->ready = 1;
            go_on(t, step_060921C2);
            t->list = (long *)list[2];
        }
        break;
    }
}

void step_060924C6(Boss *t)
{
    switch (t->step) {
    case 0:
        t->count = 0;
        t->step++;
    case 1:
        t->at[0] += t->by[0];
        t->at[1] += t->by[1];
        t->at[2] += t->by[2];
        break;
    }
    hit_06091056(t, t->place);
    push_matrix();
    translate_top(t->at);
    draw_06098864(t, 99, t->count);
    pop_matrix();
    show_on_radar(t->at, 375);
    if (++t->count >= 10) go_on(t, step_0609258C);
}

void step_0609258C(Boss *t)
{
    switch (t->step) {
    case 0:
        t->wait = 36;
        t->step++;
        t->can_be_shot |= 4;
        t->unknown_1ea |= 4;
        t->unknown_175 = 1;
    case 1:
        if (--t->wait <= 0) {
            go_on(t, step_0609266E);
            break;
        }
    }
    t->at[0] += t->by[0];
    t->at[1] += t->by[1];
    t->at[2] += t->by[2];
    hit_06091056(t, t->place);
    push_matrix();
    translate_top(t->at);
    draw_06098864(t, 99, 9);
    pop_matrix();
    show_on_radar(t->at, 375);
}

void sway_06092980(Boss *t)
{
    Motion *m = (Motion *)t->at;

    if (t->rising) m->speed[1] = 85;
    else m->speed[1] = -85;
    if (m->at[1] < 0x500) t->rising = 1;
    else if (m->at[1] > 0x2700) t->rising = 0;
}

void follow_060929BA(Boss *t)
{
    Motion *m = (Motion *)t->at;
    long off = m->at[1] - ram_0607FB74 + 0x500;

    if (off > 85) m->speed[1] = -85;
    else if (off < -85) m->speed[1] = 85;
    else m->speed[1] = 0;
    if (m->at[1] > 0x2700) m->at[1] = 0x2700;
    if (m->at[1] < 0x500) m->at[1] = 0x500;
}

void step_06093122(Boss *t)
{
    Motion *m = (Motion *)t->at;

    switch (t->step) {
    case 0:
        PLAY(19, 127);
        m->speed[0] = (0x2800 - m->at[0]) / 140;
        m->speed[1] = (0x2800 - m->at[1]) / 140;
        m->speed[2] = (ram_0607FB78[0] - m->at[2] + 0x7800) / 140 + ram_0607FB84[0];
        close_06091768(t);
        t->unknown_1ea &= 251;
        t->unknown_175 = 0;
        t->step++;
        break;
    case 1:
        break;
    }
    t->at[0] += t->by[0];
    t->at[1] += t->by[1];
    t->at[2] += t->by[2];
    hit_06091056(t, t->place);
    push_matrix();
    translate_top(t->at);
    rotate_top_y(t->aims);
    draw_06098E60(t, t->count);
    pop_matrix();
    show_on_radar(t->at, 375);
    if (++t->count >= 140) {
        go_on(t, step_0609448C);
        t->unknown_1e1 = 6;
    }
    show_on_radar(t->at, 375);
}

void step_060932C0(Boss *t)
{
    Motion *m = (Motion *)t->at;

    switch (t->step) {
    case 0:
        t->wait = 40;
        m->speed[0] = (0x1e00 - m->at[0]) / t->wait;
        m->speed[1] = (0x1e00 - m->at[1]) / t->wait;
        m->speed[2] = (ram_0607FB78[0] - m->at[2] - 0xa000) / t->wait + ram_0607FB84[0];
        t->step++;
    case 1:
        if (--t->wait <= 0) {
            go_on(t, step_060933C8);
            break;
        }
    }
    t->at[0] += t->by[0];
    t->at[1] += t->by[1];
    t->at[2] += t->by[2];
    hit_06091056(t, t->place);
    push_matrix();
    translate_top(t->at);
    draw_06098864(t, 99, 9);
    pop_matrix();
    show_on_radar(t->at, 375);
}

void step_060933C8(Boss *t)
{
    Motion *m = (Motion *)t->at;
    Boss *p;

    switch (t->step) {
    case 0:
        m->speed[0] = (-m->at[0]) / 140;
        m->speed[1] = (0x2800 - m->at[1]) / 140;
        m->speed[2] = (ram_0607FB78[0] - m->at[2] - 0xa000) / 140 + ram_0607FB84[0];
        t->count = 0;
        t->step++;
        close_06091730(t);
        p = (Boss *)add_task(t, step_060964F2);
        p->begun = 1;
        p->at[0] = m->at[0];
        p->at[1] = m->at[1];
        p->at[2] = m->at[2];
        break;
    case 1:
        break;
    }
    t->at[0] += t->by[0];
    t->at[1] += t->by[1];
    t->at[2] += t->by[2];
    hit_06091056(t, t->place);
    push_matrix();
    translate_top(t->at);
    draw_06098DF6(t, t->count);
    pop_matrix();
    if (++t->count >= 140) go_on(t, step_06097E62);
    show_on_radar(t->at, 375);
}

void step_06093508(Boss *t)
{
    Motion *m = (Motion *)t->at;

    switch (t->step) {
    case 0:
        t->wait = 40;
        m->speed[0] = (0x1e00 - m->at[0]) / t->wait;
        m->speed[1] = (0x1e00 - m->at[1]) / t->wait;
        m->speed[2] = (ram_0607FB78[0] - m->at[2] - 26368) / t->wait + ram_0607FB84[0];
        t->step++;
    case 1:
        if (--t->wait <= 0) {
            go_on(t, step_0609360C);
            break;
        }
    }
    t->at[0] += t->by[0];
    t->at[1] += t->by[1];
    t->at[2] += t->by[2];
    hit_06091056(t, t->place);
    push_matrix();
    translate_top(t->at);
    draw_06098864(t, 99, 9);
    pop_matrix();
    show_on_radar(t->at, 375);
}

void step_0609360C(Boss *t)
{
    Motion *m = (Motion *)t->at;
    Boss *p;

    switch (t->step) {
    case 0:
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = ram_0607FB84[0];
        t->count = 0;
        t->step++;
        close_0609174C(t);
        p = (Boss *)add_task(t, step_06097B9C);
        p->begun = 1;
        p->at[0] = m->at[0];
        p->at[1] = m->at[1];
        p->at[2] = m->at[2];
        break;
    case 1:
        break;
    case 2:
        go_on(t, step_06096840);
        break;
    }
    t->at[0] += t->by[0];
    t->at[1] += t->by[1];
    t->at[2] += t->by[2];
    hit_06091056(t, t->place);
    push_matrix();
    translate_top(t->at);
    draw_06098DB0(t, t->count);
    pop_matrix();
    if (++t->count >= 140) {
        t->count--;
        t->step++;
    }
    show_on_radar(t->at, 375);
}

void step_06093724(Boss *t)
{
    Motion *m = (Motion *)t->at;

    switch (t->step) {
    case 0:
        t->wait = 40;
        m->speed[0] = (0x1e00 - m->at[0]) / t->wait;
        m->speed[1] = (0x1e00 - m->at[1]) / t->wait;
        m->speed[2] = (ram_0607FB78[0] - m->at[2] + 0x7800) / t->wait + ram_0607FB84[0];
        t->step++;
    case 1:
        if (--t->wait <= 0) {
            go_on(t, step_06093838);
            break;
        }
    }
    t->at[0] += t->by[0];
    t->at[1] += t->by[1];
    t->at[2] += t->by[2];
    hit_06091056(t, t->place);
    push_matrix();
    translate_top(t->at);
    rotate_top_y(t->aims);
    draw_06098864(t, 99, 9);
    pop_matrix();
    show_on_radar(t->at, 375);
}

void step_06093838(Boss *t)
{
    Motion *m = (Motion *)t->at;
    Boss *p;

    switch (t->step) {
    case 0:
        m->speed[0] = (0x1e00 - m->at[0]) / 140;
        m->speed[1] = (0x2800 - m->at[1]) / 140;
        m->speed[2] = (ram_0607FB78[0] - m->at[2] + 0x7800) / 140 + ram_0607FB84[0];
        t->count = 0;
        t->step++;
        close_06091730(t);
        p = (Boss *)add_task(t, step_060964F2);
        p->begun = 1;
        p->at[0] = m->at[0];
        p->at[1] = m->at[1];
        p->at[2] = m->at[2];
        p->aims = t->aims;
        break;
    case 1:
        break;
    }
    t->at[0] += t->by[0];
    t->at[1] += t->by[1];
    t->at[2] += t->by[2];
    hit_06091056(t, t->place);
    push_matrix();
    translate_top(t->at);
    rotate_top_y(t->aims);
    draw_06098DF6(t, t->count);
    pop_matrix();
    if (++t->count >= 140) go_on(t, step_060980FC);
    show_on_radar(t->at, 375);
}

void step_0609396A(Boss *t)
{
    Motion *m = (Motion *)t->at;

    switch (t->step) {
    case 0:
        t->wait = 40;
        m->speed[0] = (0x1e00 - m->at[0]) / t->wait;
        m->speed[1] = (0x1e00 - m->at[1]) / t->wait;
        m->speed[2] = (ram_0607FB78[0] - m->at[2] + 0x7800) / t->wait + ram_0607FB84[0];
        t->step++;
    case 1:
        if (--t->wait <= 0) {
            go_on(t, step_06093A6E);
            break;
        }
    }
    t->at[0] += t->by[0];
    t->at[1] += t->by[1];
    t->at[2] += t->by[2];
    hit_06091056(t, t->place);
    push_matrix();
    translate_top(t->at);
    rotate_top_y(t->aims);
    draw_06098864(t, 99, 9);
    pop_matrix();
    show_on_radar(t->at, 375);
}

void step_06093A6E(Boss *t)
{
    Motion *m = (Motion *)t->at;
    Boss *p;

    switch (t->step) {
    case 0:
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = ram_0607FB84[0];
        t->count = 0;
        t->step++;
        close_0609174C(t);
        p = (Boss *)add_task(t, step_06097B9C);
        p->begun = 1;
        p->at[0] = m->at[0];
        p->at[1] = m->at[1];
        p->at[2] = m->at[2];
        p->aims = t->aims;
        break;
    case 1:
        if (++t->count >= 140) {
            t->count--;
            t->step++;
        }
        break;
    case 2:
        go_on(t, step_060969E8);
        break;
    }
    t->at[0] += t->by[0];
    t->at[1] += t->by[1];
    t->at[2] += t->by[2];
    hit_06091056(t, t->place);
    push_matrix();
    translate_top(t->at);
    rotate_top_y(t->aims);
    draw_06098DB0(t, t->count);
    pop_matrix();
    show_on_radar(t->at, 375);
}

void move_06094ED0(Boss *t, long goal, long ahead, char then)
{
    t->part = 0;
    t->goal = goal;
    t->goal_ahead = ahead;
    t->then = then;
}

void move_06094EE4(Boss *t, long goal, long ahead, short to_turn, short then)
{
    t->part = 0;
    t->goal = goal;
    t->goal_ahead = ahead;
    t->to_turn = to_turn;
    t->then = then;
}

void fly_06094F00(Boss *t)
{
    switch (t->part) {
    case 0:
        if (t->half == 0 && t->count == 15) t->part++;
        break;
    case 1:
        PLAY(17, 127)
        t->by[0] = t->goal / t->wait;
        t->by[1] = (t->wait - 1) * 78 / 2;
        t->by[2] = (ram_0607FB78[0] + t->goal_ahead - t->at[2]) / t->wait + ram_0607FB84[0];
        t->part++;
        break;
    case 2:
        break;
    }
    if (--t->wait <= 0) t->step = t->then;
}

void turn_06094FCA(Boss *t)
{
    switch (t->part) {
    case 0:
        if (t->half == 1 && t->count >= 16) {
            int left;

            PLAY(25, 127)
            left = (t->to_turn - t->aims + t->turning) & 0xfff;
            if ((left >= 0x800 ? left - 0x1000 : left) >= 0) t->aims = t->to_turn;
            else t->aims -= t->turning;
        }
        if (t->way == 0) t->part++;
        break;
    case 1:
        set_way_06095144(t, 1);
        t->part++;
    case 2:
        if (t->half == 0 && t->count == 15) t->part++;
        break;
    case 3:
        t->by[0] = t->goal / t->wait;
        t->by[1] = t->wait * 78 / 2;
        t->by[2] = (ram_0607FB78[0] + t->goal_ahead - t->at[2]) / t->wait + ram_0607FB84[0];
        t->part++;
        break;
    case 4:
        break;
    }
    if (--t->wait <= 0) t->step = t->then;
}

int set_way_06095144(Boss *t, int way)
{
    if (t->way == 0) {
    t->way = (char)way;
    switch (t->way) {
    case 1:
        t->half = 0;
        break;
    case 2:
    case 3:
        t->half = 1;
        break;
    }
    return 1;
    }
    return 0;
}

int set_way_06095192(Boss *t, int way)
{
    if (t->other_way == 0) {
    t->other_way = (char)way;
    switch (t->other_way) {
    case 1:
        t->other_half = 0;
        break;
    case 2:
        t->other_half = 1;
        break;
    }
    return 1;
    }
    return 0;
}

char step_060951C6(Boss *t)
{
    switch (t->way) {
    case 1:
        if (++t->count >= ram_060B886C[0]) {
            t->half = 1;
            t->count = 0;
            t->way = 0;
        }
        break;
    case 2:
        if (++t->count >= ram_060B886C[1]) {
            t->half = 0;
            t->count = 0;
            t->way = 0;
        }
        break;
    case 3:
        if (++t->count >= 1) {
            t->way = 1;
            t->half = 0;
            t->count = 0;
        }
        break;
    case 4:
        if (++t->count >= 17) {
            t->count = 16;
            t->pause = 42;
            t->way++;
        }
        break;
    case 5:
        if (--t->pause <= 0) {
            t->way = 1;
            t->half = 0;
            t->count = 0;
        }
        break;
    }
    if (t->half == 0 && t->count == 0) {
        t->still = 1;
        t->stays = 1;
    } else {
        t->still = 0;
        t->stays = 0;
    }
    return t->way;
}

char step_060952D4(Boss *t)
{
    switch (t->other_way) {
    case 1:
        if (++t->other_count >= ram_060B8870[t->other_half]) {
            t->other_half = 1;
            t->other_count = 0;
            t->other_way = 0;
        }
        break;
    case 2:
        if (++t->other_count >= ram_060B8870[t->other_half]) {
            t->other_half = 0;
            t->other_count = 0;
            t->other_way = 0;
        }
        break;
    }
    return t->other_way;
}

void go_06095352(Boss *t, BossRoutine routine)
{
    t->routine = (TaskRoutine)routine;
    t->unknown_1e6 = 0;
    t->step = 0;
}

/* how much life it has left, for the gauge */
void step_06095360(Boss *t)
{
    Boss *from = (Boss *)t->parent;

    if (!from->routine) {
        t->routine = 0;
        return;
    }
    switch (t->step) {
    case 0:
        ram_06082930.whole = ram_06082930.now = from->life;
        t->step++;
        break;
    case 1:
        ram_06082930.now = from->life;
        if (from->life <= 0) t->step++;
        break;
    case 2:
        t->age = 140;
        t->step++;
    case 3:
        ram_06082930.now = from->life;
        if (--t->age <= 0) t->step++;
        break;
    case 4:
        ram_06082930.whole = 3400;
        ram_06082930.now = from->left + from->right;
        t->step++;
        break;
    case 5:
        ram_06082930.now = from->left + from->right;
        break;
    }
}

/* it loses a leg */
