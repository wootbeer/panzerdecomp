/* 06092134: what the boss of the third episode does, stage by stage: how it comes, jumps from one side of the way to the other, walks and falls */
#include "body.h"
#include "collide.h"
typedef void (*BossRoutine)(Boss *);
typedef struct { long unknown_00, unknown_04, now, whole; } Gauge;
extern Gauge ram_06082930;
extern short first_sound;
extern long difficulty, ram_0607FB74;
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
void step_06092A06(Boss *t);
void step_06092DF2(Boss *t);
void step_06092F82(Boss *t);
void step_06093122(Boss *t);
void step_060932C0(Boss *t);
void step_06093508(Boss *t);
void step_06093724(Boss *t);
void step_0609396A(Boss *t);
struct Lean;
void step_06093BD4(struct Lean *t);
void step_06091D52();
void step_06091F82();
void step_06095360(Boss *t);
void step_060924C6(Boss *t);
void init_060904F0(Boss *t);
void step_0609410E(Boss *t);
void step_060946D4(Boss *t);
void step_06094B52(Boss *t);
void step_06094CEC(Boss *t);
int set_way_06095192(Boss *t, int way);
void turn_06094FCA(Boss *t);
void move_06094EE4(Boss *t, long goal, long ahead, short to_turn, short then);
char step_060952D4(Boss *t);
extern void (*ram_060B885C[2])(Boss *t, short n, short other, short m);
typedef struct { TASK Task *parent; long at[3], speed[3]; } Puff;
void sway_06092980(Boss *t);
void follow_060929BA(Boss *t);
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
            break;
        }
    }
}

/* its bodies: the first of each part carries the rest of it */
#define HAS_BODIES \
        new_bodies(27, t->place); \
        for (; i >= 0; i--) { \
            t->place[i]->place.group = 2; \
            add_child(0, t->place[i]); \
        } \
        add_child(t->place[0], t->place[1]); \
        add_child(t->place[0], t->place[2]); \
        add_child(t->place[11], t->place[12]); \
        add_child(t->place[11], t->place[13]); \
        add_child(t->place[15], t->place[16]); \
        add_child(t->place[15], t->place[17]); \
        add_child(t->place[15], t->place[18]); \
        add_child(t->place[19], t->place[20]); \
        add_child(t->place[19], t->place[21]); \
        add_child(t->place[19], t->place[22]); \
        add_child(t->place[23], t->place[24]); \
        add_child(t->place[23], t->place[25]); \
        add_child(t->place[23], t->place[26]);

/* it is there: its bodies, and what goes on beside it from now on */
void step_060921C2(Boss *t)
{
    long *list = t->list;
    int i = 26;

    switch (t->step) {
    case 0:
        HAS_BODIES
        close_06091730(t);
        close_0609174C(t);
        close_06091768(t);
        t->unknown_1ea &= 254;
        t->unknown_1ea &= 253;
        t->unknown_1ea &= 251;
        t->unknown_175 = 0;
        init_060904F0(t);
        add_task(t, step_06095360);
        add_task(t, step_06091F82);
        t->count = 0;
        t->at[0] = list[0];
        t->at[1] = list[1];
        t->at[2] = list[2];
        t->by[2] = ram_0607FB84[0];
        t->step++;
        break;
    case 1:
        t->at[0] += t->by[0];
        t->at[1] += t->by[1];
        t->at[2] += t->by[2];
        break;
    }
    hit_06091056(t, t->place);
    push_matrix();
    translate_top(t->at);
    draw_06098D14(t, t->count, 0);
    pop_matrix();
    show_on_radar(t->at, 375);
    if (t->count == 80) PLAY(15, 127)
    if (++t->count >= 100) go_on(t, step_060924C6);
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

void step_0609266E(Boss *t)
{
    Motion *m = (Motion *)t->at;

    switch (t->step) {
    case 0:
        t->wait = 36;
        m->speed[0] = 0;
        m->speed[2] = ram_0607FB7C[2] + 234;
        t->aims = 0;
        t->times = 12;
        t->step++;
    case 1:
        if (--t->wait <= 0) {
            add_task(t, step_06093BD4);
            t->step++;
        }
        break;
    case 2:
        t->wait = 36;
        m->speed[0] = 14;
        m->speed[1] = 21;
        m->speed[2] = (ram_0607FB78[0] - m->at[2] - 0x3200) / 36 + ram_0607FB7C[2];
        t->step++;
    case 3:
        if (--t->wait <= 0) t->step++;
        break;
    case 4:
        t->wait = 36;
        m->speed[0] = -35;
        m->speed[1] = -28;
        m->speed[2] = ram_0607FB7C[2] - 7;
        t->step++;
    case 5:
        if (--t->wait <= 0) t->step++;
        break;
    case 6:
        t->wait = 36;
        m->speed[0] = 21;
        m->speed[1] = 7;
        m->speed[2] = ram_0607FB7C[2] - 28;
        t->step++;
    case 7:
        if (--t->wait <= 0) {
            if (t->unknown_1e6 || --t->times <= 0) {
                t->unknown_1e6 = 0;
                t->step++;
            } else t->step = 2;
        }
        break;
    case 8:
        t->wait = 36;
        m->speed[0] = 0;
        m->speed[1] = 71;
        m->speed[2] = ram_0607FB7C[2] - 234;
        t->step++;
    case 9:
        if (--t->wait <= 0) {
 go_on(t, step_06092A06);
 break;
 }
    }
    switch (difficulty) {
    case 0:
        sway_06092980(t);
        break;
    case 1:
    case 2:
        follow_060929BA(t);
        break;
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
    if (t->left <= 0) t->left = 10;
    if (t->right <= 0) t->right = 10;
    if (t->left <= 0) {
        go_on(t, step_060932C0);
        t->unknown_194 = 1;
    }
    if (t->right <= 0) {
        go_on(t, step_06093508);
        t->unknown_194 = 1;
    }
    if (t->life <= 0) {
        go_on(t, step_06092DF2);
        t->unknown_194 = 1;
    }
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

void step_06092A06(Boss *t)
{
    Motion *m = (Motion *)t->at;

    switch (t->step) {
    case 0:
        ram_0607CF48.flags |= 8;
        ram_0607CF48.place[0] = 0;
        ram_0607CF48.place[1] = 0;
        ram_0607CF48.place[2] = 0;
        t->wait = 108;
        m->speed[0] = 0;
        m->speed[1] = (0x1e00 - m->at[1]) / t->wait;
        m->speed[2] = (ram_0607FB78[0] - m->at[2] + 0x7800) / t->wait + ram_0607FB7C[2];
        t->turning = 0;
        t->aims = 0;
        t->age = 0;
        t->still = t->stays = t->unknown_1ad = 0;
        t->step++;
    case 1:
        if (t->age < 36) ram_0607CF48.place[0] = -(t->age * 0x3c00 / 36);
        else if (t->age < 72) ram_0607CF48.place[0] = -0x3c00;
        else ram_0607CF48.place[0] = (t->age - 72) * 0x3c00 / 36 - 0x3c00;
        if (--t->wait <= 0) t->step++;
        break;
    case 2:
        ram_0607CF48.place[0] = 0;
        ram_0607CF48.flags &= ~8;
        t->times = 12;
        t->wait = 72;
        t->turning = 0x800 / (t->wait - 3);
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = ram_0607FB7C[2];
        t->step++;
    case 3:
        {
            int left;

            if (((left = (-t->aims - t->turning + 0x800) & 0xfff) >= 0x800 ? left - 0x1000 : left) <= 0) t->aims = 0x800;
            else t->aims += t->turning;
        }
        if (--t->wait <= 0) t->step++;
        break;
    case 4:
        t->wait = 144;
        lose_0609BE08(t, 5);
        t->age = 0;
        m->speed[1] = -42;
        t->still = t->stays = t->unknown_1ad = 1;
        t->step++;
    case 5:
        if (t->age == 36) m->speed[1] = 42;
        else if (t->age == 72) {
            m->speed[1] = -42;
            t->age = 0;
        }
        if (--t->wait <= 0) {
            if (t->unknown_1e6 || --t->times <= 0) {
                t->left = 2000;
                t->right = 1400;
                t->life = 0;
            } else t->step = 4;
        }
        break;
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
    t->age++;
    if (t->left <= 0) t->left = 10;
    if (t->right <= 0) t->right = 10;
    if (t->left <= 0 && t->still) {
        go_on(t, step_06093724);
        t->unknown_194 = 1;
    }
    if (t->right <= 0 && t->stays) {
        go_on(t, step_0609396A);
        t->unknown_194 = 1;
    }
    if (t->life <= 0 && t->unknown_1ad) {
        if (t->times > 0) {
            go_on(t, step_06092F82);
        } else {
            go_on(t, step_06093122);
        }
        t->unknown_194 = 1;
    }
}

void step_06092DF2(Boss *t)
{
    Motion *m = (Motion *)t->at;
    Puff *p;

    switch (t->step) {
    case 0:
        PLAY(20, 127);
        m->speed[0] = (-m->at[0]) / 160;
        m->speed[1] = (0x2800 - m->at[1]) / 160;
        m->speed[2] = (ram_0607FB78[0] - m->at[2] - 0x6700) / 160 + ram_0607FB84[0];
        t->count = 0;
        t->unknown_194 = 1;
        close_06091768(t);
        t->unknown_1ea &= 251;
        t->unknown_175 = 0;
        p = (Puff *)add_task(t, step_06091D52);
        p->at[0] = t->seen_4[0];
        p->at[1] = t->seen_4[1];
        p->at[2] = t->seen_4[2];
        p->speed[0] = 0;
        p->speed[1] = 0;
        p->speed[2] = ram_0607FB84[0];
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
    draw_06098F00(t, t->count);
    pop_matrix();
    if (++t->count >= 160) {
        go_on(t, step_0609410E);
        t->unknown_1e1 = 4;
    }
    show_on_radar(t->at, 375);
}

void step_06092F82(Boss *t)
{
    Motion *m = (Motion *)t->at;
    Puff *p;

    switch (t->step) {
    case 0:
        PLAY(20, 127);
        m->speed[0] = (0x2800 -m->at[0]) / 160;
        m->speed[1] = (0x2800 - m->at[1]) / 160;
        m->speed[2] = (ram_0607FB78[0] - m->at[2] + 0x7800) / 160 + ram_0607FB84[0];
        close_06091768(t);
        t->unknown_1ea &= 251;
        t->unknown_175 = 0;
        p = (Puff *)add_task(t, step_06091D52);
        p->at[0] = t->seen_4[0];
        p->at[1] = t->seen_4[1];
        p->at[2] = t->seen_4[2];
        p->speed[0] = 0;
        p->speed[1] = 0;
        p->speed[2] = ram_0607FB84[0];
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
    draw_06098F00(t, t->count);
    pop_matrix();
    if (++t->count >= 160) {
        go_on(t, step_0609448C);
        t->unknown_1e1 = 6;
    }
    show_on_radar(t->at, 375);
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

/* it leans to one side and the other, and turns when it is shot loose */
typedef struct Lean {
    TASK
    struct Lean *parent;
    char unknown_14[2];
    short by, number, wait;             /* 16 */
    short *turn, *turns_by, *unknown_24, *bend, *lean;  /* 1C: those of the boss */
    char unknown_30[8];
    char *loose;                        /* 38 */
} Lean;
typedef struct { TASK Lean *parent; char unknown_14[6]; short wait; char unknown_1c[16]; short *lean; char unknown_30[2]; short to, by; char unknown_36[2]; char *loose; } Leaning;
typedef struct { short turn; } Bent;        /* copied as a structure: through its address */
extern Bent ram_060B884C[8];
void lean_06093EE2(Lean *t, short to);
void step_06093F0C(Leaning *t);

void step_06093BD4(Lean *t)
{
    Boss *b = (Boss *)t->parent;

    if (b->routine == 0) {
        t->routine = 0;
        return;
    }
    switch (t->step) {
    case 0:
        t->turn = &b->turn;
        t->turns_by = &b->turns_by;
        t->unknown_24 = &b->unknown_17a;
        t->bend = b->bend;
        t->lean = b->lean;
        t->loose = &b->unknown_194;
        *t->loose = 0;
        t->step++;
    case 1:
        *(Bent *)&t->by = ram_060B884C[t->number & 7];
        if (++t->number >= 8) t->number--;
        t->wait = 30;
        *t->unknown_24 = -t->by;
        lean_06093EE2(t, 227);
        t->step++;
    case 2:
        if (--t->wait <= 0) t->step++;
        break;
    case 3:
        t->wait = 264;
        *t->unknown_24 = 0;
        t->step++;
    case 4:
        if (--t->wait <= 0) t->step++;
        break;
    case 5:
        t->wait = 30;
        *t->unknown_24 = t->by;
        lean_06093EE2(t, 0);
        t->step++;
    case 6:
        if (--t->wait <= 0) t->step++;
        break;
    case 7:
        t->wait = 30;
        *t->unknown_24 = t->by;
        lean_06093EE2(t, -227);
        t->step++;
    case 8:
        if (--t->wait <= 0) t->step++;
        break;
    case 9:
        t->wait = 264;
        *t->unknown_24 = 0;
        t->step++;
    case 10:
        if (--t->wait <= 0) t->step++;
        break;
    case 11:
        t->wait = 30;
        *t->unknown_24 = -t->by;
        lean_06093EE2(t, 0);
        t->step++;
    case 12:
        if (--t->wait <= 0) t->step = 1;
        break;
    case 13:
        lean_06093EE2(t, 0);
        *t->turn &= 0xfff;
        t->step++;
    case 14:
        if ((*t->turns_by += *t->unknown_24) < 0) {
            if (*t->turn < -(*t->turns_by >> 4)) *t->turn = 0;
            else *t->turn += *t->turns_by >> 4;
        } else {
            if (0x1000 - *t->turn < *t->turns_by >> 4) *t->turn = 0x1000;
            else *t->turn += *t->turns_by >> 4;
        }
        if ((*t->turn & 0xfff) == 0) {
            *t->turn = 0;
            t->routine = 0;
        }
        return;
    }
    *t->turns_by += *t->unknown_24;
    *t->turn += *t->turns_by >> 4;
    if (*t->loose) t->step = 13;
}

void lean_06093EE2(Lean *t, short to)
{
    Leaning *p = (Leaning *)add_task(t, step_06093F0C);

    p->lean = t->lean;
    p->loose = t->loose;
    p->to = to;
}

void step_06093F0C(Leaning *t)
{
    if (t->parent->parent->routine == 0) t->routine = 0;
    if (t->parent->routine == 0) t->step = 2;
    switch (t->step) {
    case 0:
        t->wait = 20;
        if ((t->by = (t->to - *t->lean) / (t->wait - 3)) < 0) t->by = -t->by;
        t->step++;
    case 1:
        {
            int left;

            if (((left = (t->to -*t->lean) & 0xfff) >= 0x800 ? left - 0x1000 : left) < 0) {
                if (((left = (t->to -*t->lean + t->by) & 0xfff) >= 0x800 ? left - 0x1000 : left) >= 0) *t->lean = t->to;
                else *t->lean -= t->by;
            } else {
                if (((left = (t->to -*t->lean - t->by) & 0xfff) >= 0x800 ? left - 0x1000 : left) <= 0) *t->lean = t->to;
                else *t->lean += t->by;
            }
        }
        if (--t->wait <= 0) t->routine = 0;
        break;
    case 2:
        {
            int left;

            if (((left = (-*t->lean) & 0xfff) >= 0x800 ? left - 0x1000 : left) < 0) {
                if (((left = (-*t->lean + t->by) & 0xfff) >= 0x800 ? left - 0x1000 : left) >= 0) *t->lean = 0;
                else *t->lean -= t->by;
            } else {
                if (((left = (-*t->lean - t->by) & 0xfff) >= 0x800 ? left - 0x1000 : left) <= 0) *t->lean = 0;
                else *t->lean += t->by;
            }
        }
        if (*t->lean == 0) t->routine = 0;
        break;
    }
    ((Bent *)t->lean)[1] = ((Bent *)t->lean)[0];
    ((Bent *)t->lean)[2] = ((Bent *)t->lean)[0];
    ((Bent *)t->lean)[3] = ((Bent *)t->lean)[0];
    ((Bent *)t->lean)[4] = ((Bent *)t->lean)[0];
    ((Bent *)t->lean)[5] = ((Bent *)t->lean)[0];
}

void step_0609410E(Boss *t)
{
    Motion *m = (Motion *)t->at;

    switch (t->step) {
    case 0:
        t->can_be_shot |= 1;
        t->can_be_shot |= 2;
        t->unknown_1ea |= 1;
        t->unknown_1ea |= 2;
        t->unknown_175 = 1;
        m->unknown_28[1] = -78;
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = ram_0607FB84[0];
        t->wait = 15;
        t->half = 1;
        t->count = 16;
        t->other_half = 0;
        t->step++;
    case 1:
        if (t->wait == 2) {
            PLAY(18, 127);
            t->count = 1;
            set_way_06095144(t, 3);
            t->unknown_1e7[1] = 1;
            set_way_06095192(t, 1);
        }
        if (--t->wait <= 0) t->step++;
        break;
    case 2:
        t->wait = 72;
        m->speed[0] = 0;
        m->speed[2] = 0;
        move_06094ED0(t, -0x1400, -0xb400, 4);
        t->step++;
    case 3:
        fly_06094F00(t);
        if (t->wait == 2) {
            PLAY(18, 127);
            set_way_06095144(t, 3);
            t->unknown_1e7[1] = 1;
        }
        if (t->wait == 15) set_way_06095192(t, 2);
        break;
    case 4:
        t->wait = 144;
        m->speed[0] = 0;
        m->speed[2] = 0;
        move_06094ED0(t, 0, 0x3c00, 6);
        lose_0609BD9C(t, 1);
        t->age = 0;
        t->step++;
    case 5:
        fly_06094F00(t);
        if (t->age == 10) set_way_06095192(t, 1);
        if (t->wait == 2) {
            PLAY(18, 127);
            set_way_06095144(t, 2);
            t->unknown_1e7[1] = 2;
        }
        break;
    case 6:
        t->routine = (TaskRoutine)step_060946D4;
        t->unknown_1e6 = 0;
        t->step = t->unknown_1e1;
        t->times = 0;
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
    ram_060B885C[t->half](t, t->count, t->other_half, t->other_count);
    pop_matrix();
    step_060951C6(t);
    step_060952D4(t);
    t->age++;
    show_on_radar(t->at, 375);
    if (t->left <= 0 && t->still) go_on(t, step_06094B52);
    if (t->right <= 0 && t->stays) go_on(t, step_06094CEC);
}

void step_0609448C(Boss *t)
{
    Motion *m = (Motion *)t->at;

    switch (t->step) {
    case 0:
        t->can_be_shot |= 1;
        t->can_be_shot |= 2;
        t->unknown_1ea |= 1;
        t->unknown_1ea |= 2;
        t->unknown_175 = 1;
        m->unknown_28[1] = -78;
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = ram_0607FB84[0];
        t->wait = 15;
        t->half = 1;
        t->count = 16;
        t->other_half = 0;
        t->step++;
    case 1:
        if (t->wait == 2) {
            PLAY(18, 127);
            t->count = 1;
            set_way_06095144(t, 4);
            t->unknown_1e7[1] = 2;
        }
        if (--t->wait <= 0) t->step++;
        break;
    case 2:
        t->routine = (TaskRoutine)step_060946D4;
        t->unknown_1e6 = 0;
        t->step = t->unknown_1e1;
        t->times = 0;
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
    ram_060B885C[t->half](t, t->count, t->other_half, t->other_count);
    pop_matrix();
    step_060951C6(t);
    step_060952D4(t);
    t->age++;
    show_on_radar(t->at, 375);
    if (t->left <= 0 && t->still) go_on(t, step_06094B52);
    if (t->right <= 0 && t->stays) go_on(t, step_06094CEC);
}

/* with both halves: it jumps to and fro across the way, and throws something more every fourth time */
void step_060946D4(Boss *t)
{
    Motion *m = (Motion *)t->at;

    switch (t->step) {
    case 0:
        if (++t->times >= 4) {
            t->times = 0;
            if (t->unknown_1df <= 2) t->unknown_1df++;
        }
        t->wait = 72;
        m->speed[0] = 0;
        m->speed[2] = 0;
        set_way_06095144(t, 3);
        move_06094ED0(t, -0x1400, -0xb400, 2);
        t->step++;
    case 1:
        fly_06094F00(t);
        if (t->wait == 2) {
            PLAY(18, 127);
            set_way_06095144(t, 2);
            t->unknown_1e7[1] = 3;
        }
        break;
    case 2:
        t->wait = 144;
        m->speed[0] = 0;
        m->speed[2] = 0;
        t->turning = 102;
        move_06094EE4(t, 0, 0x3c00, 0, 4);
        t->step++;
    case 3:
        turn_06094FCA(t);
        if (t->wait == 2) {
            PLAY(18, 127);
            set_way_06095144(t, 2);
            t->unknown_1e7[1] = 2;
        }
        break;
    case 4:
        t->wait = 180;
        m->speed[0] = 0;
        m->speed[2] = 0;
        t->turning = 102;
        move_06094EE4(t, 0x3c00, 0x7800, 0x800, 6);
        t->age = 0;
        t->step++;
    case 5:
        turn_06094FCA(t);
        if (t->age == 18) set_way_06095192(t, 2);
        else if (t->age == 31) lose_0609BE08(t, t->unknown_1df);
        else if (t->age == 61) set_way_06095192(t, 1);
        if (t->wait == 2) {
            PLAY(18, 127);
            set_way_06095144(t, 4);
            t->unknown_1e7[1] = 2;
            set_way_06095192(t, 2);
        }
        break;
    case 6:
        t->wait = 144;
        m->speed[0] = 0;
        m->speed[2] = 0;
        move_06094ED0(t, -0x3c00, 0x5000, 8);
        t->age = 0;
        t->step++;
    case 7:
        fly_06094F00(t);
        if (t->age == 13) lose_0609BE74(t, t->unknown_1df);
        else if (t->age == 55) set_way_06095192(t, 1);
        if (t->wait == 2) {
            PLAY(18, 127);
            set_way_06095144(t, 3);
            t->unknown_1e7[1] = 2;
        }
        break;
    case 8:
        t->wait = 108;
        m->speed[0] = 0;
        m->speed[2] = 0;
        move_06094ED0(t, 0x1400, -0x6700, 0);
        t->step++;
    case 9:
        fly_06094F00(t);
        if (t->wait == 2) {
            PLAY(18, 127);
            set_way_06095144(t, 3);
            t->unknown_1e7[1] = 2;
        }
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
    ram_060B885C[t->half](t, t->count, t->other_half, t->other_count);
    pop_matrix();
    step_060951C6(t);
    step_060952D4(t);
    t->age++;
    show_on_radar(t->at, 375);
    if (t->left <= 0 && t->still) go_on(t, step_06094B52);
    if (t->right <= 0 && t->stays) go_on(t, step_06094CEC);
    if (t->left <= 0) close_06091730(t);
    if (t->right <= 0) close_0609174C(t);
}

/* the left half is lost */
void step_06094B52(Boss *t)
{
    Motion *m = (Motion *)t->at;

    switch (t->step) {
    case 0: {
        Boss *half;

        m->speed[2] = ram_0607FB84[0];
        t->step++;
        close_06091730(t);
        half = (Boss *)add_task(t, step_06096660);
        half->begun = 1;
        half->left = t->left;
        half->right = t->right;
        half->at[0] = m->at[0];
        half->at[1] = m->at[1];
        half->at[2] = m->at[2];
        half->aims = t->aims;
        half->other_half = t->other_half;
        half->other_count = t->other_count;
        break;
    }
    case 1:
        break;
    }
    t->by[0] += t->pull[0];
    t->by[1] += t->pull[1];
    t->by[2] += t->pull[2];
    t->at[0] += t->by[0];
    t->at[1] += t->by[1];
    t->at[2] += t->by[2];
    if (m->at[1] < 0x500) m->at[1] = 0x500;
    if (t->unknown_1e7[1] == 1) {
        go_on(t, step_06097E62);
        t->step = 2;
    } else if (t->unknown_1e7[1] == 2) {
        go_on(t, step_060980FC);
        t->step = 4;
    } else if (t->unknown_1e7[1] == 3) {
        go_on(t, step_06097E62);
        t->step = 2;
        set_way_06095144(t, 3);
    }
    hit_06091056(t, t->place);
    push_matrix();
    translate_top(t->at);
    ram_060B8864[t->half](t, t->count);
    pop_matrix();
    step_060951C6(t);
    show_on_radar(t->at, 375);
    if (t->right <= 0) close_0609174C(t);
}

/* the right half is lost */
void step_06094CEC(Boss *t)
{
    Motion *m = (Motion *)t->at;

    switch (t->step) {
    case 0: {
        Boss *half;

        m->unknown_28[1] = 0;
        m->speed[1] = 0;
        m->speed[2] = ram_0607FB84[0];
        t->at[0] += t->by[0];
        t->at[1] += t->by[1];
        t->at[2] += t->by[2];
        t->count = 0;
        t->step++;
        close_0609174C(t);
        half = (Boss *)add_task(t, step_06097D10);
        half->begun = 1;
        half->left = t->left;
        half->right = t->right;
        half->at[0] = m->at[0];
        half->at[1] = m->at[1];
        half->at[2] = m->at[2];
        half->aims = t->aims;
        break;
    }
    case 1:
        if (t->other_half == 1) set_way_06095192(t, 2);
        t->at[0] += t->by[0];
        t->at[1] += t->by[1];
        t->at[2] += t->by[2];
        break;
    }
    hit_06091056(t, t->place);
    push_matrix();
    translate_top(t->at);
    rotate_top_y(t->aims);
    see_06098BAA(t, t->count, t->other_half, t->other_count);
    pop_matrix();
    if (++t->count >= 200) {
        t->count = 199;
        if (t->other_count == 0 && t->other_half == 0) {
            if (m->at[2] < ram_0607FB78[0]) {
                go_on(t, step_06096840)
            } else {
                go_on(t, step_060969E8)
            }
        }
    }
    step_060952D4(t);
    show_on_radar(t->at, 375);
    if (t->left <= 0) close_06091730(t);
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
            if (((left = (t->to_turn - t->aims + t->turning) & 0xfff) >= 0x800 ? left - 0x1000 : left) >= 0) t->aims = t->to_turn;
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
