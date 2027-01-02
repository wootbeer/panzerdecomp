/* 06093868: they come, a picture at a time along a curve, and leave puffs behind */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { TASK Task *parent; Moving moving; } Moved;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[8]; Moving moving; long unknown_60[3], kind; } Puff;
typedef struct { long by[3]; short wait, unknown_0e; } Throw;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[8], own[3], wait; Throw *list; short left; } Thrower;
typedef struct {
    TASK
    Task *parent;
    long unknown_14, at[3], speed[3], unknown_30[62];   /* 14 */
    short turns[3], unknown_12e[8], picture;            /* 128 */
    char unknown_140[16];
    short can_be_shot;                                  /* 150 */
    char unknown_152[46];
    long place[3];                                      /* 180 */
    char unknown_18c[6];
    short flags;                                        /* 192 */
} Flyer;
extern Moment ram_060B5E8C[], ram_060B61BC[], ram_060B623C[], ram_060B62BC[], ram_060B633C[];
extern Throw ram_060B6940[];
extern long ram_0607FB84[], ram_0607FD10[], ram_060B5C10[], ram_060B6A4C[], ram_06046154[];
extern void (*ram_060B6DD0[4])();
#define BEGIN(p) \
    m->moments = p; \
    m->count = 16; \
    m->left = p->time; \
    m->now = 0;
#define SINES ((struct { long sine[1024], cosine[4096]; } *)0x200000)
int draw_moving_at(Moving *m, long *at);
void translate_top_by(long x, long y, long z);
void transform_0601F2BC(long *v, long *to, Matrix *m);
long *set_matrix(long *m);
void step_06092A24(Thrower *t);
void step_06092B7C(Puff *t);
long size_0609330A(long depth);

#define PLACES(a) ((long *)(a))[t->picture]
#define TURNS(a) ((short *)(a))[t->picture]
#define FLY(at, x, y, z, turn_x, turn_y, turn_z, shape, last) \
        push_matrix(); \
        translate_top_by(at[0] + PLACES(x), at[1] + PLACES(y), at[2] + PLACES(z)); \
        rotate_top_z(TURNS(turn_z)); \
        rotate_top_y(TURNS(turn_y)); \
        rotate_top_x(TURNS(turn_x)); \
        size_0609330A(*(long *)((char *)top_matrix + 44)); \
        share_06023388((void *)(shape)); \
        pop_matrix(); \
        if (++*(short *)((char *)t + 0x13e) == last) t->step++; \
        break; \
    case 2: \
        t->routine = 0; \
        break; \
    }

struct Dropping { char unknown_00[24]; long at[3], unknown_24[65]; short turns[3]; };
typedef struct {
    TASK
    struct Dropping *from;
    long unknown_14, at[3], speed[3], unknown_30[8];    /* 14 */
    Body body;                          /* 50 */
    char unknown_d0[110];
    short picture;                      /* 13E */
    char unknown_140[18];
    short life;                         /* 152 */
    char unknown_154[44];
    long place[3];                      /* 180 */
    char unknown_18c[6];
    short flags;                        /* 192 */
} Dropper;
void add_06098188(void *t, long *at);
void splash_06098258(void *t, long *at);

/* one that can be hit; it comes along with the way, and lets something go at the start */
void step_06093548(Dropper *t)
{
    struct Dropping *c = t->from;
    long seen[3];

    switch (t->step) {
    case 0: {
        Thrower *p;
        long *m;

        PLAY(14, 127)
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->speed[0] = (ram_0607FB70[0] - t->at[0]) / 90;
        push_matrix();
        p = (Thrower *)add_task(t, step_06092A24);
        m = set_matrix(ram_06046154);
        {
            long *at = c->at;

            translate_top_by(at[0], at[1], at[2]);
        }
        rotate_top_z(c->turns[2]);
        rotate_top_y(c->turns[1]);
        rotate_top_x(c->turns[0]);
        transform_0601F224(ram_060B6A4C, p->at, m);
        p->speed[2] = ram_0607FB84[0];
        p->list = ram_060B6940;
        p->left = 16;
        pop_matrix();
        t->step++;
    }
    case 1:
        t->at[0] += t->speed[0];
        if (t->body.is_hit) {
            short n = t->body.hit.c == 0 ? 6 : 30;

            if ((t->life -= n) <= 0) {
                add_06098188(t, t->body.touched);
                PLAY(20, 127)
                t->routine = 0;
                break;
            }
            splash_06098258(t, t->body.touched);
        }
        push_matrix();
        translate_top_by(t->at[0], ram_0607CF48.at[1] + PLACES(0x2815bc), ram_0607CF48.at[2] + PLACES(0x281c00));
        rotate_top_z(TURNS(0x282888));
        rotate_top_y(TURNS(0x282566));
        rotate_top_x(TURNS(0x282244));
        size_0609330A(*(long *)((char *)top_matrix + 44));
        {
            Matrix *m = top_matrix;

            seen[0] = (*m)[9];
            seen[1] = (*m)[10];
            seen[2] = (*m)[11];
        }
        add_to_layer(&t->body, seen);
        HARMS(&t->body, 7, 0, t->speed)
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_sphere(&t->body, seen, 2304);
        transform_0601F224(seen, t->place, ram_0607FD10);
        add_target(t, t->place, &t->flags, 0, seen);
        share_06023388((void *)0x287ea0);
        pop_matrix();
        if (++t->picture == 335) t->step++;
        break;
    case 2:
        t->routine = 0;
        break;
    }
}

void step_06093868(Flyer *t)
{
    Thrower *p;

    switch (t->step) {
    case 0:
        PLAY(14, 127);
        p = (Thrower *)add_task(t, step_06092A24);
        p->list = ram_060B6940;
        p->left = 16;
        p->at[0] = t->at[0];
        p->at[1] = t->at[1];
        p->at[2] = t->at[2];
        p->speed[0] = t->speed[0];
        p->speed[1] = t->speed[1];
        p->speed[2] = t->speed[2];
        p->speed[2] = ram_0607FB84[0];
        t->step++;
    case 1:
        FLY(ram_0607CF48.at, 0x282bc4, 0x283208, 0x28384c, 0x283e90, 0x2841b2, 0x2844d4, 0x288168, 74)
}

void step_06093A26(Flyer *t)
{
    Thrower *p;

    switch (t->step) {
    case 0:
        PLAY(14, 127);
        p = (Thrower *)add_task(t, step_06092A24);
        p->list = ram_060B6940;
        p->left = 16;
        p->at[0] = t->at[0];
        p->at[1] = t->at[1];
        p->at[2] = t->at[2];
        p->speed[0] = t->speed[0];
        p->speed[1] = t->speed[1];
        p->speed[2] = t->speed[2];
        p->speed[2] = ram_0607FB84[0];
        t->step++;
    case 1:
        FLY(ram_0607CF48.at, 0x284810, 0x284e54, 0x285498, 0x285adc, 0x285dfe, 0x286120, 0x288430, 107)
}

#define COME(x, y, z, turn_x, turn_y, turn_z, shape) \
    Thrower *p; \
    long *m; \
 \
    switch (t->step) { \
    case 0: \
        PLAY(14, 127); \
        push_matrix(); \
        p = (Thrower *)add_task(t, step_06092A24); \
        m = set_matrix(ram_06046154); \
        translate_top_by(t->at[0], t->at[1], t->at[2]); \
        rotate_top_z(t->turns[2]); \
        rotate_top_y(t->turns[1]); \
        rotate_top_x(t->turns[0]); \
        transform_0601F224(ram_060B6A4C, p->at, m); \
        p->speed[2] = ram_0607FB84[0]; \
        p->list = ram_060B6940; \
        p->left = 16; \
        pop_matrix(); \
        t->step++; \
    case 1: \
        FLY(t->at, x, y, z, turn_x, turn_y, turn_z, shape, 111)

void step_06093BBA(Flyer *t)
{
    COME(0x28645c, 0x286618, 0x2867d4, 0x286990, 0x286a6e, 0x286b4c, 0x2886f8)
}

void step_06093D96(Flyer *t)
{
    COME(0x286c44, 0x286e00, 0x286fbc, 0x287178, 0x287256, 0x287334, 0x2889c0)
}

void step_06093F7E(Flyer *t)
{
    COME(0x28742c, 0x2875e8, 0x2877a4, 0x287960, 0x287a3e, 0x287b1c, 0x288c88)
}

void step_06094170(Flyer *t)
{
    ram_060B6DD0[t->step](t);
    show_on_radar(t->at, 375);
}

/* 060941A0: the large flyer that comes at the start: how it begins, and the first ways it goes */
#include "carrier.h"
extern void *ram_060B6E20[], *ram_060B6E3C[];
extern long ram_060B5AB8[];
extern short ram_060B6A68[];
void draw_060966E8(Carrier *t);
void draw_06096470(Carrier *t);
void place_060922B8(Carrier *t);
void step_060963A4(Task *t);

void begin_060941A0(Carrier *t)
{
    long *from = t->from;

    ram_06082940[0].shown++;
    t->at[0] = from[0];
    t->at[1] = from[1];
    t->at[2] = from[2];
    t->size = 0x8000;
    t->shapes = ram_060B6E20;
    t->others = ram_060B6E3C;
    t->left_a = 150;
    t->left_b = 150;
    t->left_c = 150;
    t->list = ram_060B6A68;
    t->until = *t->list;
    t->list++;
    t->strength = 150;
    PLAY(21, 127);
    t->shown = ram_060B5AB8[0];
    new_bodies(19, (Body **)t->parts);
    t->parts[0].body->place.group = 2;
    add_child(0, t->parts[0].body);
    add_child(t->parts[0].body, t->parts[12].body);
    add_child(t->parts[0].body, t->parts[10].body);
    add_child(t->parts[0].body, t->parts[9].body);
    add_child(t->parts[0].body, t->parts[8].body);
    add_child(t->parts[0].body, t->parts[7].body);
    add_child(t->parts[0].body, t->parts[5].body);
    add_child(t->parts[0].body, t->parts[4].body);
    add_child(t->parts[0].body, t->parts[3].body);
    add_child(t->parts[0].body, t->parts[2].body);
    add_child(t->parts[0].body, t->parts[1].body);
    add_child(t->parts[12].body, t->parts[17].body);
    add_child(t->parts[12].body, t->parts[15].body);
    add_child(t->parts[12].body, t->parts[13].body);
    add_child(t->parts[17].body, t->parts[18].body);
    add_child(t->parts[15].body, t->parts[16].body);
    add_child(t->parts[13].body, t->parts[14].body);
    add_child(t->parts[10].body, t->parts[11].body);
    add_child(t->parts[5].body, t->parts[6].body);
    push_matrix();
    translate_top_by(t->at[0], t->at[1], t->at[2]);
    rotate_top_y(t->turns[1]);
    draw_060966E8(t);
    pop_matrix();
    t->part = 0;
    t->step++;
    add_task(t, step_060963A4);
}

void step_06094414(Carrier *t)
{
    switch (t->part) {
    case 0:
        t->wait = 109;
        t->speed[2] = 0x28a00 / t->wait + ram_0607FB7C[2];
        t->part++;
    case 1:
        if (--t->wait == 0) t->part++;
        break;
    case 2:
        t->wait = 402;
        t->speed[2] = ram_0607FB7C[2];
        t->part++;
    case 3:
        if (--t->wait == 0) {
            t->part = 0;
            t->step++;
            break;
        }
    }
    t->at[0] += t->speed[0];
    t->at[1] += t->speed[1];
    t->at[2] += t->speed[2];
    push_matrix();
    translate_top_by(t->at[0], t->at[1], t->at[2]);
    draw_060966E8(t);
    pop_matrix();
}

void step_060944FC(Carrier *t)
{
    switch (t->part) {
    case 0:
        t->wait = 109;
        t->speed[2] = 0xdc00 / t->wait + ram_0607FB7C[2];
        t->turning = (0x800 - t->turns[1]) / (t->wait - 5);
        t->part++;
    case 1:
        if (0x800 - t->turns[1] < t->turning) t->turns[1] = 0x800;
        else t->turns[1] += t->turning;
        if (--t->wait == 0) t->part++;
        break;
    case 2:
        t->wait = 36;
        t->speed[2] = ram_0607FB7C[2];
        t->part++;
    case 3:
        if (--t->wait == 0) {
            t->part = 0;
            t->step++;
            break;
        }
    }
    t->at[0] += t->speed[0];
    t->at[1] += t->speed[1];
    t->at[2] += t->speed[2];
    push_matrix();
    translate_top_by(t->at[0], t->at[1], t->at[2]);
    rotate_top_y(t->turns[1]);
    draw_06096470(t);
    place_060922B8(t);
    pop_matrix();
}

struct Turner { TASK Task *parent; short unknown_14[4], x_now, unknown_1e[2], y_now, unknown_24[2], z_now, unknown_2a; char is_still; };
typedef struct { TASK Task *parent; long unknown_14[14]; void *list; } Helper;
typedef struct { long x, y, z; } Three;
typedef struct { Three at, speed; } Flight;
extern long ram_060C1DB0[], ram_060C1DEC[], ram_060C1E28[], ram_060BCF2C[], ram_060BCF50[], ram_060BCF74[], ram_060BCF98[];
void *add_task_before(void *t, void *routine);
void aim_06093278(Flight *f, int a, int b);
void step_06096BE0(struct Turner *t);
void step_0609D870(Helper *t), step_0609AE06(Helper *t), step_0609B410(Helper *t), step_060AC340(Task *t);
void aim_060924D6(Carrier *t);
#pragma inline(translate_by)
static void translate_by(Three *v) { translate_top_by(v->x, v->y, v->z); }
#define STAYS \
        f->speed.x = 0; \
        f->speed.y = 0; \
        f->speed.z = ram_0607FB7C[2];
#define AIM() aim_06093278(f, t->angle, t->angle + t->angle_step);
#define WAITS \
        if (--t->wait == 0) t->part++; \
        break;
#define TO(a, by, end) \
        if (end - a < by) a = end; \
        else a += by;
#define HELPER(routine, of) { \
            Helper *p = (Helper *)add_task(t, routine); \
\
            p->list = of; \
        }
#define BLINKS(shows) if (shows) shows = shows + 1 & 1;
#define GUN(n, left, shows, others) \
    if (t->parts[n].body->is_hit) { \
        if (t->turner->is_still && left) { \
            if (!shows) shows++; \
            add_06098188(t, t->parts[n].body->touched); \
            { \
                short by = t->parts[n].body->hit.c == 0 ? 6 : 30; \
\
                if ((left -= by) <= 0) { \
                    PLAY(14, 127) \
                    left = 0; \
                    t->guns &= others; \
                } \
            } \
        } else splash_06098258(t, t->parts[n].body->touched); \
    }

/* it goes round in four turns, sends its helpers out, and loses its three guns; when all are gone, or after the fifth round, the next step follows */
void step_06094628(Carrier *t)
{
    Flight *f = (Flight *)t->at;

    switch (t->part) {
    case 0:
        t->turner = (struct Turner *)add_task_before(t, step_06096BE0);
        t->kind = 5;
        STAYS
        t->guns = 7;
        t->part++;
        break;
    case 1:
        t->wait = 35;
        STAYS
        if (t->kind == 0 || t->guns == 0) {
            t->left_a = 0;
            t->left_b = 0;
            t->left_c = 0;
            t->step++;
            t->part = 0;
            ram_0607CF48.flags |= 1;
            ram_0607CF48.life = 156;
            t->turner->routine = 0;
            break;
        }
        t->part++;
    case 2:
        WAITS
    case 3:
        t->wait = 146;
        t->angle_step = 0x400 / (t->wait - 1);
        t->part++;
    case 4:
        AIM()
        TO(t->angle, t->angle_step, 0x400)
        TO(t->turns[1], t->angle_step, 0xc00)
        if (--t->wait == 0) {
            t->part++;
            break;
        }
        if (t->wait == 109) {
            int kind = t->kind;

            if (kind == 2 || kind == 4) {
                HELPER(step_0609D870, ram_060C1DB0)
                HELPER(step_0609D870, ram_060C1DEC)
                HELPER(step_0609D870, ram_060C1E28)
            }
        }
        break;
    case 5:
        t->wait = 36;
        STAYS
        if (t->guns == 0 && t->kind != 3 && t->kind != 1 || t->kind == 2) add_task(t, step_060AC340);
        t->part++;
    case 6:
        WAITS
    case 7:
        t->wait = 146;
        t->turning = 0xc00 / (t->wait - 1);
        t->part++;
    case 8:
        AIM()
        TO(t->angle, t->angle_step, 0x800)
        TO(t->turns[1], t->turning, 0x1800)
        if (--t->wait == 0) {
            t->part++;
            break;
        }
        if (t->wait == 36) {
            int kind = t->kind;

            if (kind == 3 || kind == 1 && t->guns == 0) {
                HELPER(step_0609AE06, ram_060BCF2C)
                HELPER(step_0609AE06, ram_060BCF50)
                HELPER(step_0609B410, ram_060BCF74)
                HELPER(step_0609B410, ram_060BCF98)
            }
        }
        break;
    case 9:
        t->wait = 36;
        STAYS
        t->part++;
    case 10:
        WAITS
    case 11:
        t->wait = 146;
        t->part++;
    case 12:
        AIM()
        TO(t->angle, t->angle_step, 0xc00)
        TO(t->turns[1], t->turning, 0x2400)
        if (--t->wait == 0) {
            t->turns[1] = 0x400;
            t->part++;
        }
        break;
    case 13:
        t->wait = 36;
        STAYS
        t->part++;
    case 14:
        WAITS
    case 15:
        t->wait = 146;
        t->part++;
    case 16:
        AIM()
        TO(t->angle, t->angle_step, 0x1000)
        TO(t->turns[1], t->angle_step, 0x800)
        if (--t->wait == 0) {
            t->angle = 0;
            t->part++;
            t->kind--;
        }
        break;
    case 17:
        t->part = 1;
        break;
    }
    BLINKS(t->hit_a)
    BLINKS(t->hit_b)
    BLINKS(t->hit_c)
    GUN(18, t->left_a, t->hit_a, 3)
    GUN(16, t->left_b, t->hit_b, 5)
    GUN(14, t->left_c, t->hit_c, 6)
    t->gun_turns[1] = t->turner->x_now;
    t->gun_turns[0] = t->turner->y_now;
    t->gun_turns[2] = t->turner->z_now;
    f->at.x += f->speed.x;
    f->at.y += f->speed.y;
    f->at.z += f->speed.z;
    push_matrix();
    translate_by(&f->at);
    rotate_top_y(t->turns[1]);
    draw_06096470(t);
    aim_060924D6(t);
    place_060922B8(t);
    pop_matrix();
}
