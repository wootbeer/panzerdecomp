/* 060A1E2C: a large one with ten bodies, how it is drawn and hurt, and the small ones that fly in a row (one file in the game) */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { Body *body[1]; } HungPart;
typedef struct { TASK Task *parent; long unknown_14, at[3], unknown_24[11]; HungPart parts[10]; long unknown_78[3], place_a[3], place_b[3], place_c[3]; short alive_a, alive_b, alive_c, unknown_ae; long gone_for; short unknown_b4, left, left_b8, left_ba; signed char now, which, hit_be, hit_bf; } Many;

void begin_060A1E2C(Many *t)
{
    int n;

    new_bodies(10, t->parts);
    t->parts[0].body[0]->place.group = 2;
    n = add_child(0, t->parts[0].body[0]);
    n = add_child(t->parts[0].body[0], t->parts[2].body[0]);
    n = add_child(t->parts[0].body[0], t->parts[1].body[0]);
    t->parts[0].body[3]->place.group = 2;
    n = add_child(0, t->parts[0].body[3]);
    n = add_child(t->parts[3].body[0], t->parts[9].body[0]);
    n = add_child(t->parts[3].body[0], t->parts[8].body[0]);
    n = add_child(t->parts[3].body[0], t->parts[7].body[0]);
    n = add_child(t->parts[3].body[0], t->parts[6].body[0]);
    n = add_child(t->parts[3].body[0], t->parts[5].body[0]);
    n = add_child(t->parts[3].body[0], t->parts[4].body[0]);
    t->alive_a = 1;
    t->alive_b = 1;
    t->alive_c = 1;
}

typedef struct { long at[3]; short turn[8]; void *shape; long unknown_20[3]; } Part;
#define PART(k) ((Part *)0x29c618 + k)
extern short ram_060C217C[8], ram_060C218C, ram_060C218E, ram_060C2190;
void share_06023526(void *shape, short colour);
void rotate_top_zyx(short *turn);
#define SHARE(k, hit, colour) \
    if (hit) share_06023526(PART(k)->shape, colour); \
    else share_06023388(PART(k)->shape);
#define WING(k, turns, n) \
    push_matrix(); \
    translate_top(PART(k)->at); \
    rotate_top_z(((short *)turns)[t->now]); \
    SHARE(k, t->hit_be, ram_060C217C[n]) \
    pop_matrix();
void draw_060A1B90(Many *t)
{
    push_matrix();
    translate_top(PART(0)->at);
    rotate_top_zyx(PART(0)->turn);
    SHARE(0, t->hit_bf, ram_060C218C)
    if (t->left_ba > 0) {
        push_matrix();
        translate_top(PART(1)->at);
        rotate_top_zyx(PART(1)->turn);
        SHARE(1, t->hit_bf, ram_060C218E)
        pop_matrix();
    }
    if (t->left_b8 > 0) {
        push_matrix();
        translate_top(PART(2)->at);
        rotate_top_zyx(PART(2)->turn);
        SHARE(2, t->hit_bf, ram_060C2190)
        pop_matrix();
    }
    push_matrix();
    translate_top(PART(3)->at);
    rotate_top_zyx(PART(3)->turn);
    SHARE(3, t->hit_be, ram_060C217C[3])
    WING(4, 0x29c774, 4)
    WING(5, 0x29c7b0, 5)
    WING(6, 0x29c7ec, 6)
    WING(7, 0x29c828, 7)
    pop_matrix();
    pop_matrix();
}

void hang_060A1F0C(Many *t)
{
    t->parts[0].body[3]->place.group = 2;
    add_child(0, t->parts[0].body[3]);
    add_child(t->parts[3].body[0], t->parts[9].body[0]);
    add_child(t->parts[3].body[0], t->parts[8].body[0]);
    add_child(t->parts[3].body[0], t->parts[7].body[0]);
    add_child(t->parts[3].body[0], t->parts[5].body[0]);
    if (t->left_b8 > 0) add_child(t->parts[3].body[0], t->parts[6].body[0]);
    if (t->left_ba > 0) add_child(t->parts[3].body[0], t->parts[4].body[0]);
}

typedef struct { long by[3]; short wait, unknown_0e; } Throw;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[8], own[3], wait; Throw *list; short left; } Thrower;
extern Throw ram_060C219C[];
typedef struct { TASK Task *parent; long at[3]; } Wreck;
void step_06092AAC(Thrower *t);
void step_0609C00E(Wreck *t);
int damage_060A2798(Body *b);
#define WAS_HIT(k, hit) { \
        n = k; \
        if (!hit) hit++; \
    }
#define SMOKE(from) \
    p = (Thrower *)add_task(t, step_06092AAC); \
    p->list = ram_060C219C; \
    p->left = 1; \
    p->own[0] = from[0]; \
    p->own[1] = from[1]; \
    p->own[2] = from[2];
#define HURT(left) \
    PLAY(18, 127) \
    d = damage_060A2798(t->parts[n].body[0]); \
    if ((left -= d) <= 0) {
void hurt_060A1FB0(Many *t)
{
    int n = 0;
    short d;
    Thrower *p;
    long unused[6];

    if (t->hit_be) t->hit_be = (t->hit_be + 1) & 1;
    if (t->hit_bf) t->hit_bf = (t->hit_bf + 1) & 1;
    if (t->parts[1].body[0]->is_hit) WAS_HIT(1, t->hit_be)
    else if (t->parts[2].body[0]->is_hit) WAS_HIT(2, t->hit_be)
    if (t->parts[4].body[0]->is_hit) WAS_HIT(4, t->hit_bf)
    else if (t->parts[5].body[0]->is_hit) WAS_HIT(5, t->hit_bf)
    else if (t->parts[6].body[0]->is_hit) WAS_HIT(6, t->hit_bf)
    else if (t->parts[7].body[0]->is_hit) WAS_HIT(7, t->hit_bf)
    else if (t->parts[8].body[0]->is_hit) WAS_HIT(8, t->hit_bf)
    else if (t->parts[9].body[0]->is_hit) WAS_HIT(9, t->hit_bf)
    if (n) {
        if (n == 4) {
            HURT(t->left_ba)
                SMOKE(t->place_c)
                t->left_ba = 0;
                hang_060A1F0C(t);
            }
        } else if (n == 6) {
            HURT(t->left_b8)
                SMOKE(t->place_b)
                t->left_b8 = 0;
                hang_060A1F0C(t);
            }
        } else {
            HURT(t->left)
                if (t->left_b8 > 0) {
                    t->left = t->left_b8;
                    SMOKE(t->place_b)
                    t->left_b8 = 0;
                    hang_060A1F0C(t);
                } else if (t->left_ba > 0) {
                    t->left = t->left_ba;
                    SMOKE(t->place_c)
                    t->left_ba = 0;
                    hang_060A1F0C(t);
                } else {
                    SMOKE(t->place_a)
                    t->left = 0;
                    ram_06082940[0].gone++;
                }
            }
        }
    }
    t->which = n;
    if (t->left == 0) {
        if (++t->gone_for >= 12) {
            Wreck *w = (Wreck *)add_task(t, step_0609C00E);

            w->at[0] = t->at[0];
            w->at[1] = t->at[1];
            w->at[2] = t->at[2];
            t->gone_for = 0;
        }
    }
}

/* 060A2798: the small ones that fly in a row: how they are hit, and how they are drawn */
typedef struct {
    TASK
    Task *parent;
    long unknown_14, which, unknown_1c, n, part, wait, unknown_2c, shown, stage, pause, times;     /* 24 */
    long turns[3];                      /* 40 */
    char unknown_4c[44];
    long at[3];                         /* 78 */
    char unknown_84[44];
    short turned[2];                    /* B0 */
    long unknown_b4;
    long seen[3];                       /* B8 */
    Body body;                          /* C4 */
    short flags, angle;                 /* 144 */
} Small;
/* where its parts are for the shots, and the three that can be aimed at */
typedef struct { long at[3]; } Spot3;
extern Spot3 ram_060C21AC[];
extern long ram_060C2224[10], ram_0607FD10[];
#define BODY(k) t->parts[0].body[k]
#pragma inline(part_can_hit)
static void part_can_hit(Body *b, int kind, int power, long *from)
{
    switch (kind) {
    case 0:
        b->place.c = 4;
        break;
    case 1:
        b->place.c = 6;
        break;
    case 2:
        b->place.c = 8;
        break;
    default:
        b->place.c = 0;
        break;
    }
    b->place.d = power;
    if (from) {
        b->place.at[0] = from[0];
        b->place.at[1] = from[1];
        b->place.at[2] = from[2];
    } else {
        b->place.at[0] = 0;
        b->place.at[1] = 0;
        b->place.at[2] = 0;
    }
}
#define CAN_BE_HIT(k, v) part_can_hit(BODY(k), 3, 30, 0); \
    BODY(k)->is_hit = 0; \
    BODY(k)->tests = 1; \
    if (1) set_sphere(BODY(k), v, ram_060C2224[k]);
void place_060A23CC(Many *t)
{
    Matrix *m;
    long seen[3];
    int i;

    if (t->left > 0) {
        m = top_matrix;
        transform_0601F2BC(ram_060C21AC[0].at, seen, m);
        add_to_layer(BODY(0), seen);
        CAN_BE_HIT(0, seen)
        transform_0601F2BC(ram_060C21AC[1].at, seen, m);
        CAN_BE_HIT(1, seen)
        transform_0601F2BC(ram_060C21AC[2].at, seen, m);
        CAN_BE_HIT(2, seen)
        transform_0601F2BC(ram_060C21AC[3].at, seen, m);
        add_to_layer(BODY(3), seen);
        CAN_BE_HIT(3, seen)
        transform_0601F2BC(ram_060C21AC[4].at, t->place_c, m);
        CAN_BE_HIT(4, t->place_c)
        add_target(t, t->place_c, &t->alive_c, 0, t->place_c);
        transform_0601F2BC(ram_060C21AC[5].at, t->place_a, m);
        CAN_BE_HIT(5, t->place_a)
        add_target(t, t->place_a, &t->alive_a, 0, t->place_a);
        transform_0601F2BC(ram_060C21AC[6].at, t->place_b, m);
        CAN_BE_HIT(6, t->place_b)
        add_target(t, t->place_b, &t->alive_b, 0, t->place_b);
        transform_0601F2BC(ram_060C21AC[7].at, seen, m);
        CAN_BE_HIT(7, seen)
        transform_0601F2BC(ram_060C21AC[8].at, seen, m);
        CAN_BE_HIT(8, seen)
        transform_0601F2BC(ram_060C21AC[9].at, seen, m);
        CAN_BE_HIT(9, seen)
    } else {
        t->alive_a = 2;
        t->alive_b = 2;
        t->alive_c = 2;
        for (i = 0; i < 10; i++) BODY(i)->is_hit = 0;
    }
}

void share_06023408(void *shape, long shade);
int is_in_view(long width, long depth);
long shade_0609C96A(long depth);
void draw_0609CA46(void *a, void *b, short angle, void *c, void *d);
#define DEPTH (*(long *)((char *)top_matrix + 44))

typedef struct { TASK Task *parent; long at[3]; } Puff;
typedef struct { TASK char unknown_10[280]; long f128; } Leader;
extern void (*ram_060C224C[])(Small *t);
void step_0601B678(Task *t);
void break_0601B748(Task *t);
int angles_of(long *v, short *angles);
void begin_060A29D8(Small *t);
int was_hit_060A29FA(Small *t);
void drop_060A2A14(Small *t);
void draw_060A2D10(Small *t);
void shoot_060A2E0C(Small *t);

int damage_060A2798(Body *b)
{
    int n;

    if (b->hit.group == 1) {
        n = b->hit.c;
        if (n <= 5) n = 6;
        else if (n <= 11) n = 30;
    }
    return n;
}

void step_060A27C4(Small *t)
{
    long v[3];
    Puff *p;

    switch (t->step) {
    case 0:
        ram_06082940[0].shown++;
        begin_060A29D8(t);
        t->step++;
    case 1:
        if (ram_0607CF48.number == 83) t->step = 4;
        if (was_hit_060A29FA(t)) t->step = 2;
        drop_060A2A14(t);
        ram_060C224C[t->which](t);
        push_matrix();
        t->seen[0] = t->at[0] + t->turns[0];
        t->seen[1] = t->at[1] + t->turns[1];
        t->seen[2] = t->at[2] + t->turns[2];
        translate_top(t->seen);
        v[0] = ram_0607FB70[0] - t->seen[0];
        v[1] = ram_0607FB70[1] - t->seen[1];
        v[2] = ram_0607FB70[2] - t->seen[2];
        angles_of(v, t->turned);
        rotate_top_y(t->turned[1]);
        draw_060A2D10(t);
        pop_matrix();
        show_on_radar(t->seen, 0x176);
        if (t->parent->routine && *(long *)((char *)t->parent + 0x128)) t->shown = 1;
        if (t->shown) shoot_060A2E0C(t);
        if (++t->angle >= 31) t->angle = 0;
        if (++t->n >= 100) t->n = 0;
        break;
    case 2:
        p = (Puff *)add_task(t, step_0601B678);
        p->at[0] = t->seen[0];
        p->at[1] = t->seen[1];
        p->at[2] = t->seen[2];
        p = (Puff *)add_task(t, break_0601B748);
        p->at[0] = t->seen[0];
        p->at[1] = t->seen[1];
        p->at[2] = t->seen[2];
        PLAY(14, 127);
        t->step = 4;
        break;
    case 3:
        t->step = 4;
        break;
    case 4:
        t->routine = 0;
        break;
    }
}

void begin_060A29D8(Small *t)
{
    int n;

    t->body.place.group = 2;
    n = add_child(0, &t->body);
}

int was_hit_060A29FA(Small *t)
{
    if (t->body.is_hit) {
        ram_06082940[0].gone++;
        return 1;
    }
    return 0;
}

typedef struct { long at[3], speed[3]; } Flight;
#define FLY(f) f->at[0] += f->speed[0]; f->at[1] += f->speed[1]; f->at[2] += f->speed[2];
#define THEN(wait_, x, y, z) \
        if (--t->wait <= 0) { \
            t->part++; \
            t->wait = wait_; \
            f->speed[0] = x; \
            f->speed[1] = y; \
            f->speed[2] = z; \
        } \
        break;
void drop_060A2A14(Small *t)
{
    Flight *f = (Flight *)t->at;

    switch (t->part) {
    case 0:
        t->wait = 109;
        f->at[0] = 0xc800;
        f->at[1] = 0x25800;
        f->at[2] = -0x1ce800;
        f->speed[0] = -373;
        f->speed[1] = -1259;
        f->speed[2] = 186;
        t->part++;
    case 1:
        FLY(f)
        t->turned[1] -= 4;
        THEN(109, 116, 0, -349)
    case 2:
        FLY(f)
        THEN(36, 69, 0, -909)
    case 3:
        FLY(f)
        THEN(36, -69, 0, -909)
    case 4:
        FLY(f)
        THEN(36, -69, 0, -1189)
    case 5:
        FLY(f)
        THEN(182, 0, 0, -1539)
    case 6:
        FLY(f)
        break;
    }
}

#define TURN(a, b, c) \
    t->turns[0] = ((long *)a)[t->n]; \
    t->turns[1] = ((long *)b)[t->n]; \
    t->turns[2] = ((long *)c)[t->n];

void turn_060A2BD6(Small *t)
{
    TURN(0x29dc6c, 0x29ddfc, 0x29df8c)
}

void turn_060A2C18(Small *t)
{
    TURN(0x29d30c, 0x29d49c, 0x29d62c)
}

void turn_060A2C4A(Small *t)
{
    TURN(0x29d7bc, 0x29d94c, 0x29dadc)
}

void turn_060A2C94(Small *t)
{
    TURN(0x29e11c, 0x29e2ac, 0x29e43c)
}

void turn_060A2CC6(Small *t)
{
    TURN(0x29e5cc, 0x29e75c, 0x29e8ec)
}

void draw_060A2D10(Small *t)
{
    long at[3];

    {
        Matrix *m = top_matrix;

        at[0] = (*m)[9];
        at[1] = (*m)[10];
        at[2] = (*m)[11];
    }
    add_to_layer(&t->body, at);
    HARMS(&t->body, 4, 0, (long *)0)
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_sphere(&t->body, at, 0x500);
    add_target(t, t->seen, &t->flags, 0, at);
    if ((*top_matrix)[11] < 0x4600) draw_0609CA46((void *)0x29ced8, (void *)0x29d294, t->angle, 0, 0);
    else if (is_in_view(*(long *)0x29cef4, *(long *)0x29cef0)) share_06023408((void *)0x29d160, shade_0609C96A(DEPTH));
}

typedef struct { TASK Task *parent; long unknown_14[2], at[3], speed[3], unknown_34[12], fast; } Shot;
extern long ram_0607FB84[];
void step_0601BFFC(Shot *t);
void step_0601C352(Shot *t);

void shoot_060A2E0C(Small *t)
{
    Shot *p;

    switch (t->stage) {
    case 0:
        p = (Shot *)add_task(t, step_0601BFFC);
        p->at[0] = t->turns[0];
        p->at[1] = t->turns[1];
        p->at[2] = t->turns[2];
        p->speed[0] = (ram_0607FB70[0] - t->seen[0]) / 40;
        p->speed[1] = (ram_0607FB70[1] - t->seen[1]) / 40;
        p->speed[2] = (ram_0607FB70[2] - t->seen[2] - 0xa00) / 40 + ram_0607FB84[0];
        t->pause = 20;
        t->stage++;
        break;
    case 1:
        if (--t->pause <= 0) {
            t->stage++;
            t->times = 0;
        }
        break;
    case 2:
        p = (Shot *)add_task(t, step_0601C352);
        p->fast = 512;
        p->at[0] = t->seen[0];
        p->at[1] = t->seen[1];
        p->at[2] = t->seen[2];
        t->pause = 20;
        t->stage++;
        t->times++;
        break;
    case 3:
        if (--t->pause <= 0) {
            if (t->times < 3) t->stage = 2;
            else t->stage++;
        }
        break;
    }
}
