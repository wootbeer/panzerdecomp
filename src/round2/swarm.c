/* 0609203A: what is shot at the dragon in the second episode, and the small ones that come by many */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct {
    ENEMY_AT
    short life, can_be_shot;            /* 14E */
    short unknown_152;
    Body body;                          /* 154 */
} Small;
typedef struct {
    TASK
    Task *parent;
    void *look;                         /* 14 */
    long unknown_18;
    long at[3], by[3];                  /* 1C */
    long speed;                         /* 34 */
    short angle[2];                     /* 38 */
} Shot;
typedef struct { long sine[0x400], cosine[0x1000]; } SineTable;     /* a turn is 1000h */
#define SINES ((SineTable *)0x200000)
extern char ram_060AF4B8[], ram_060AF63C[], ram_060AF650[], ram_060AF664[], ram_060AF678[];
extern short ram_060AF4E8[4][2];
extern long ram_060AF68C[4][3], ram_060AF7DC[4][5], ram_060AF82C[4][5], ram_060AF87C[4][5], ram_060AF8CC[2][3], ram_060AF8E4[];
extern void *ram_060AF8F4[];
void step_0601B890(Task *t);
void angles_of(long *v, short *angles);
void transform_0601F2BC(long *v, long *to, long *m);
void set_box(Body *b, long *from, long *to, long size);
void add_06093048(void *t, long *at, long *speed);

/* the same product, called through a pointer: that alone exchanges the registers of its address and the table's */
#define MULTIPLY ((long (*)(long, long))fixed_mul)
#define START_SHOT(multiply, x, y) \
    s = (Shot *)add_task(t, step_0601B890); \
    s->look = ram_060AF4B8; \
    s->at[0] = t->at[0]; \
    s->at[1] = t->at[1]; \
    s->at[2] = t->at[2]; \
    s->speed = 1280; \
    s->angle[0] = x; \
    s->angle[1] = y; \
    s->by[1] = multiply(s->speed, SINES->sine[s->angle[0] & 4095]); \
    n = multiply(s->speed, SINES->cosine[s->angle[0] & 4095]); \
    s->by[0] = multiply(n, SINES->sine[s->angle[1] & 4095]); \
    s->by[2] = multiply(n, SINES->cosine[s->angle[1] & 4095]); \
    s->by[0] += ram_0607CF48.speed[0]; \
    s->by[1] += ram_0607CF48.speed[1]; \
    s->by[2] += ram_0607CF48.speed[2]; \
    PLAY(24, 127)

void shoot_0609203A(Small *t)
{
    Shot *s;
    long n;

    START_SHOT(MULTIPLY, -t->angle[0], t->angle[1])
}

/* at the dragon */
void shoot_0609215C(Small *t)
{
    Shot *s;
    long n;
    long d[3];
    short a[3];

    d[0] = ram_0607FB70[0] - t->at[0];
    d[1] = ram_0607FB70[1] - t->at[1];
    d[2] = ram_0607FB70[2] - t->at[2];
    angles_of(d, a);
    START_SHOT(fixed_mul, a[0], a[1])
}

/* past the dragon, on one of four sides */
void shoot_060922B4(Small *t, long i)
{
    Shot *s;
    long n;
    long d[3];
    short a[3];

    d[0] = ram_0607FB70[0] - t->at[0];
    d[1] = ram_0607FB70[1] - t->at[1];
    d[2] = ram_0607FB70[2] - t->at[2];
    angles_of(d, a);
    a[0] += ram_060AF4E8[i & 3][0];
    a[1] += ram_060AF4E8[i & 3][1];
    START_SHOT(fixed_mul, a[0], a[1])
}

void add_06092446(Task *t, long i)
{
    switch (i & 3) {
    case 0:
        add_06015C7C(t, ram_060AF63C);
        break;
    case 1:
        add_06015C7C(t, ram_060AF650);
        break;
    case 2:
        add_06015C7C(t, ram_060AF664);
        break;
    case 3:
        add_06015C7C(t, ram_060AF678);
        break;
    }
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
#define COME_FROM_PARENT \
    t->old_at[0] = ((Small *)t->parent)->old_at[0]; \
    t->old_at[1] = ((Small *)t->parent)->old_at[1]; \
    t->old_at[2] = ((Small *)t->parent)->old_at[2];

void init_0609249C(Small *t)
{
    t->shape = (void *)0x28c258;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->unknown_146 = 0;
    t->depths = 0;
    t->life = 1;
    t->can_be_shot = 1;
    t->body.place.group = 2;
    add_child(0, &t->body);
    COME_FROM_PARENT
    PLAY(21, 127)
}

void step_0609254C(Small *t)
{
    if (t->body.is_hit == 0) {
        add_to_layer(&t->body, t->drawn_at);
        SMALL_CAN_HIT(4, 10)
        set_sphere(&t->body, t->drawn_at, 1280);
        show_on_radar(t->at, 373);
    }
}

void hit_060925CE(Small *t)
{
    if (t->body.is_hit != 0) {
        switch (t->body.hit.group) {
        case 0:
            GO_ON(t, t->done++)
            break;
        case 1:
            PLAY(22, 127)
            switch (t->body.hit.c) {
            case 0:
                GO_ON(t, t->done++)
                break;
            case 6:
                GO_ON(t, t->done++)
                break;
            }
            break;
        }
    }
}

/* a trail behind it */
void trail_060926B8(Small *t)
{
    long v[3];

    if (t->unknown_1e > 6 && !(t->age & 1)) {
        v[0] = -t->speed[0] >> 9;
        v[1] = -t->speed[1] >> 9;
        v[2] = -t->speed[2] >> 9;
        add_06093048(t, t->at, v);
    }
}

void turn_06092738(Small *t)
{
    angles_of(t->speed, t->angle);
    t->angle[0] = -t->angle[0];
}

void break_06092768(Small *t)
{
    long *v = ram_060AF68C[0];

    add_06093048(t, t->at, v);
    add_06093048(t, t->at, v + 3);
    add_06093048(t, t->at, v + 6);
    add_06093048(t, t->at, v + 9);
    t->routine = 0;
}

void add_060927B0(Small *t, long i)
{
    if (t->age < 3600) add_06015C7C(t, ram_060AF7DC[i]);
    else if (t->age < 12000) add_06015C7C(t, ram_060AF82C[i]);
    else add_06015C7C(t, ram_060AF87C[i]);
}

void draw_06092834(Small *t)
{
    long box[2][3];
    long *move;
    long parts, places, depths;
    short a[3];
    Matrix *m;

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    if (!t->shape) return;
    push_matrix();
    translate_top(t->at);
    rotate_top_y(a[1]);
    rotate_top_x(a[0]);
    rotate_top_z(a[2]);
    m = top_matrix;
    t->drawn_at[0] = (*m)[9];
    t->drawn_at[1] = (*m)[10];
    t->drawn_at[2] = (*m)[11];
    scale_top_x(ram_060AF8E4[t->time]);
    move = 0;
    parts = 0;
    places = 0;
    depths = 0;
    draw_0602374C(((void **)t->shape)[t->age & 3], &move, 0, &parts, &places, &depths);
    transform_0601F2BC(ram_060AF8CC[0], box[0], (long *)top_matrix);
    transform_0601F2BC(ram_060AF8CC[1], box[1], (long *)top_matrix);
    pop_matrix();
    add_to_layer(&t->body, t->drawn_at);
    SMALL_CAN_HIT(1, 10)
    set_box(&t->body, box[0], box[1], 1280);
    show_on_radar(t->at, 373);
}

void init_06092A04(Small *t)
{
    t->shape = ram_060AF8F4;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->unknown_146 = 0;
    t->depths = 0;
    t->life = 1;
    t->body.place.group = 4;
    add_child(0, &t->body);
    COME_FROM_PARENT
}

void hit_06092A6C(Small *t)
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

void nothing_06092AA8(Small *t)
{
}
