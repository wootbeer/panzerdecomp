/* 06090558: the small ones that fly by themselves */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct {
    ENEMY_AT
    short life;                         /* 14E */
    short can_be_shot, unknown_152;     /* 150 */
    Body *body;                         /* 154 */
    short unknown_158, wait;
    long how;                           /* 15C: 1: shot down; 2: it left */
    long matrix[12];                    /* 160 */
} Bee;
typedef struct {
    TASK
    Task *parent;
    long at[3], speed[3];               /* 14 */
    long unknown_2c[4];
    long pull[3];                       /* 3C */
    long unknown_48;
    short angle[3];                     /* 4C */
    void *shape;                        /* 54 */
} Piece;
typedef struct { TASK Task *parent; long unknown_14; long at[3]; } Puff;
extern char ram_060BAFC4[];
void step_06090F48(Puff *t);
void step_06091184(Piece *t);
long dot2(long *a, long *b);
void angles_of(long *v, short *angles);

void init_06090558(Bee *t)
{
    int n;

    t->shape = (void *)0x280f94;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = 0;
    t->life = 1;
    t->can_be_shot = 1;
    t->body = new_body();
    t->unknown_158 = 0;
    t->wait = 0;
    t->how = 0;
    t->body->place.group = 2;
    n = add_child(0, t->body);
    ram_06082940[0].shown++;
}

void wait_060905BE(Bee *t)
{
    if (++t->wait >= t->time) {
        GO_ON(t, t->done++)
    }
}

void wait_06090610(Bee *t)
{
    if (++t->wait >= t->time) {
        add_06015C7C(t, ram_060BAFC4);
        GO_ON(t, t->done++)
    }
}

void step_0609065A(Bee *t)
{
    add_to_layer(t->body, t->drawn_at);
    CAN_HIT(t, 4, 30)
    set_sphere(t->body, t->drawn_at, 1024);
    add_target(t, t->drawn_at, &t->can_be_shot, 0, t->drawn_at);
    show_on_radar(t->at, 374);
}

void hit_06090704(Bee *t)
{
    if (t->body->is_hit != 0) {
        if (t->body->hit.group == 1) {
            GO_ON(t, t->done = 4)
        }
    }
}

void draw_0609075C(Bee *t)
{
    long *move;
    long parts, places, depths;
    short a[3];
    Matrix *m;

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    if (t->shape) {
        push_matrix();
        translate_top(t->at);
        rotate_top_y(a[1]);
        rotate_top_x(a[0]);
        rotate_top_z(a[2]);
        {
            long *from = *top_matrix;

            copy_matrix(from, t->matrix);
        }
        m = top_matrix;
        t->drawn_at[0] = (*m)[9];
        t->drawn_at[1] = (*m)[10];
        t->drawn_at[2] = (*m)[11];
        move = t->move;
        parts = 0;
        places = 0;
        depths = t->depths;
        draw_0602374C(t->shape, &move, t->now, &parts, &places, &depths);
        pop_matrix();
    }
}

#define PIECE(x, y, z, what) \
    p = (Piece *)add_task(t, step_06091184); \
    p->at[0] = t->at[0]; \
    p->at[1] = t->at[1]; \
    p->at[2] = t->at[2]; \
    p->speed[0] = (hit[0] >> 2) + ram_0607CF48.speed[0] + x; \
    p->speed[1] = y; \
    p->speed[2] = (hit[2] >> 2) + ram_0607CF48.speed[2] + z; \
    p->pull[1] = -48; \
    p->shape = (void *)what;

void break_06090860(Bee *t)
{
    Puff *b = (Puff *)add_task(t, step_06090F48);
    long *hit;
    Piece *p;

    PLAY(18, 127)
    b->at[0] = t->at[0];
    b->at[1] = t->at[1];
    b->at[2] = t->at[2];
    hit = t->body->hit.at;
    PIECE(0, 768, 0, 0x280f54)
    PIECE(256, 640, 256, 0x280f64)
    PIECE(-256, 640, -256, 0x280f74)
    PIECE(256, 512, -256, 0x280f84)
    t->how = 1;
    free_body(t->body);
    ram_06082940[0].gone++;
    t->routine = 0;
}

void end_06090A3E(Bee *t)
{
    t->how = 2;
    free_body(t->body);
    t->routine = 0;
}

void nothing_06090A5C(Bee *t)
{
}

/* a place between others: 0-512 */
#define MIX(to, a, b) \
    v[0] = a; \
    v[1] = b; \
    to = dot2(w, v) >> 9;

/* a place on the curve from a to c that b pulls at */
void place_on_curve(long *a, long *b, long *c, int n, long *to)
{
    long w[2], v[2];
    long x;

    w[0] = n << 16;
    w[1] = (512 - n) << 16;
    MIX(x, c[0], b[0])
    MIX(v[1], b[0], a[0])
    v[0] = x;
    to[0] = dot2(w, v) >> 9;
    MIX(x, c[1], b[1])
    MIX(v[1], b[1], a[1])
    v[0] = x;
    to[1] = dot2(w, v) >> 9;
    MIX(x, c[2], b[2])
    MIX(v[1], b[2], a[2])
    v[0] = x;
    to[2] = dot2(w, v) >> 9;
}

/* the same, and which way the curve goes there */
void go_on_curve(long *a, long *b, long *c, int n, long *to, short *angles)
{
    long w[2], v[2], way[3];
    long x;

    w[0] = n << 16;
    w[1] = (512 - n) << 16;
    MIX(x, c[0], b[0])
    MIX(v[1], b[0], a[0])
    v[0] = x;
    to[0] = dot2(w, v) >> 9;
    MIX(x, c[1], b[1])
    MIX(v[1], b[1], a[1])
    v[0] = x;
    to[1] = dot2(w, v) >> 9;
    MIX(x, c[2], b[2])
    MIX(v[1], b[2], a[2])
    v[0] = x;
    to[2] = dot2(w, v) >> 9;
    way[0] = (((a[0] - b[0] * 2 + c[0]) * n >> 9) + b[0] - a[0]) >> 8;
    way[1] = (((a[1] - b[1] * 2 + c[1]) * n >> 9) + b[1] - a[1]) >> 8;
    way[2] = (((a[2] - b[2] * 2 + c[2]) * n >> 9) + b[2] - a[2]) >> 8;
    if (way[0] || way[1]) angles_of(way, angles);
}
