/* 060964F2: how the boss of the third episode loses its halves, and goes on without them */
#include "body.h"
#include "collide.h"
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
void init_060904F0(Boss *t);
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

typedef struct { long at[3], goal[3]; } Start;
typedef struct { long at[3], speed[3], unknown_18[4], push[3]; } Flight;
void lose_0609BD9C(Boss *t, int n);
#define SIGNED(a) (((a) & 0xfff) >= 0x800 ? ((a) & 0xfff) - 0x1000 : ((a) & 0xfff))
/* an angle goes to another by 11 at a time, the shorter way */
#define TURNS_TO(a, to) \
        if (SIGNED(to - a) < 0) { \
            if (SIGNED(to - a + 11) >= 0) a = to; \
            else a -= 11; \
        } else if (SIGNED(to - a - 11) <= 0) a = to; \
        else a += 11;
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
#define GOES(x, z) \
        f->speed[0] = x; \
        f->speed[1] = 0; \
        f->speed[2] = z;
#define LOOKS \
        angles_of(f->speed, t->way_now); \
        t->wait = 36; \
        t->step++;
#define TURNS_AND_GOES \
        TURNS_TO(t->aims, t->way_now[1]) \
        ADD_UP(f->at, f->speed) \
        if (--t->wait == 0) t->step++; \
        break;
#define ADD_UP(to, v) { (to)[0] += (v)[0]; (to)[1] += (v)[1]; (to)[2] += (v)[2]; }

/* the boss comes, with its 27 bodies: seven stretches ahead and to the sides, then slower and slower up to its place */
void step_06095430(Boss *t)
{
    Start *start = (Start *)t->list;
    Flight *f = (Flight *)t->at;
    int i = 26;

    switch (t->step) {
    case 0:
        PLAY(13, 127)
        HAS_BODIES
        t->can_be_shot |= 1;
        t->unknown_1ea &= 254;
        init_060904F0(t);
        f->at[0] = start->at[0];
        f->at[1] = start->at[1];
        f->at[2] = start->at[2];
        GOES(-497, -711)
        angles_of(f->speed, &t->unknown_c4);
        t->wait = 36;
        t->step++;
    case 1:
        ADD_UP(f->at, f->speed)
        if (--t->wait == 0) t->step++;
        break;
    case 2:
        GOES(0, -711)
        LOOKS
    case 3:
        TURNS_AND_GOES
    case 4:
        GOES(-355, -853)
        LOOKS
    case 5:
        TURNS_AND_GOES
    case 6:
        lose_0609BD9C(t, 0);
        GOES(426, -711)
        LOOKS
    case 7:
        TURNS_AND_GOES
    case 8:
        GOES(142, -711)
        LOOKS
    case 9:
        TURNS_AND_GOES
    case 10:
        GOES(-284, -853)
        LOOKS
    case 11:
        TURNS_AND_GOES
    case 12:
        GOES(-284, -640)
        LOOKS
    case 13:
        TURNS_AND_GOES
    case 14:
        GOES(-142, -711)
        LOOKS
    case 15:
        TURNS_AND_GOES
    case 16:
        GOES(-213, -1315)
        f->push[0] = 0;
        f->push[1] = 0;
        f->push[2] = 28;
        angles_of(f->speed, t->way_now);
        t->step++;
    case 17:
        TURNS_TO(t->aims, t->way_now[1])
        ADD_UP(f->speed, f->push)
        ADD_UP(f->at, f->speed)
        if (f->at[0] < start->goal[0]) f->at[0] = start->goal[0];
        if (f->at[2] < start->goal[2]) f->at[2] = start->goal[2];
        break;
    }
    if (t->ready) {
        t->routine = 0;
        free_bodies_of(27, t->place);
    }
    hit_06091056(t, t->place);
    push_matrix();
    translate_top(f->at);
    draw_06098524(t, 0);
    pop_matrix();
    show_on_radar(f->at, 0x176);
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

/* and again from the other side, once it has lost its halves */
void step_06096EA8(Boss *t)
{
    Start *start = (Start *)t->list;
    Flight *f = (Flight *)t->at;
    int i = 26;

    switch (t->step) {
    case 0:
        PLAY(14, 127)
        HAS_BODIES
        t->can_be_shot |= 2;
        t->unknown_1ea &= 253;
        init_060904F0(t);
        f->at[0] = start->at[0];
        f->at[1] = start->at[1];
        f->at[2] = start->at[2];
        t->wait = 108;
        t->step++;
    case 1:
        if (--t->wait == 0) t->step++;
        break;
    case 2:
        GOES(711, -497)
        LOOKS
    case 3:
        TURNS_AND_GOES
    case 4:
        GOES(213, -853)
        LOOKS
    case 5:
        TURNS_AND_GOES
    case 6:
        GOES(355, -782)
        LOOKS
    case 7:
        TURNS_AND_GOES
    case 8:
        f->speed[0] = 142;
        f->speed[1] = 559;
        f->speed[2] = -1137;
        LOOKS
    case 9:
        TURNS_AND_GOES
    case 10:
        GOES(0, -1280)
        LOOKS
    case 11:
        TURNS_AND_GOES
    case 12:
        GOES(177, -2062)
        f->push[0] = 0;
        f->push[1] = 0;
        f->push[2] = 49;
        angles_of(f->speed, t->way_now);
        t->step++;
    case 13:
        TURNS_TO(t->aims, t->way_now[1])
        ADD_UP(f->speed, f->push)
        ADD_UP(f->at, f->speed)
        if (f->at[0] > start->goal[0]) f->at[0] = start->goal[0];
        if (f->at[2] < start->goal[2]) f->at[2] = start->goal[2];
        break;
    }
    if (t->ready) {
        free_bodies_of(27, t->place);
        t->routine = 0;
    }
    hit_06091056(t, t->place);
    push_matrix();
    translate_top(f->at);
    draw_0609858C(t);
    pop_matrix();
    show_on_radar(f->at, 0x176);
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
