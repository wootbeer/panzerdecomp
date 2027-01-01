/* What the small enemies of the eighth program share: each kind has its own beginning, steps, look and end, called by the lists that main/puff.c
   goes through. Some keep their body in themselves (Flyer), some have one of the 128 (Walker). */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct {
    ENEMY_AT
    short life, can_be_shot;            /* 14E */
    short unknown_152;
    Body body;                          /* 154 */
    short own[2];                       /* 1D4: what a kind keeps for itself: how it swings, how long it has been there */
} Flyer;
typedef struct {
    ENEMY_AT
    short unknown_14e;
    Body *body;                         /* 150 */
    short life, can_be_shot;            /* 154 */
    short own[2];                       /* 158 */
} Walker;
typedef struct {
    TASK
    Task *parent;
    long at[3], speed[3];               /* 14 */
    char unknown_2c[10];
    short spin[3];                      /* 36 */
    long pull[3];                       /* 3C */
    char unknown_48[12];
    void *shape;                        /* 54 */
} Piece;
typedef struct { TASK Task *parent; long at[3], unknown_20[19], size, unknown_70[33], sinks, lasts; } Cloud;
typedef struct { TASK Task *parent; long at[3]; } Puff;
typedef struct { TASK Task *parent; void *kind, *unknown_18; struct { long at[3], step[3]; } flight; long unknown_34[12], speed; } Shot;
typedef struct { long sine[0x400], cosine[0x1000]; } SineTable;     /* a turn is 1000h */
#define SINES ((SineTable *)0x200000)->sine

#define START_FLYER(how_deep, lives) \
    t->move = 0; \
    t->unknown_144 = 0; \
    t->now = 0; \
    t->depths = (long)how_deep; \
    t->life = lives; \
    t->can_be_shot = 1; \
    t->own[0] = 0; \
    t->own[1] = 0;
#define WAIT if (++t->own[1] >= t->time) GO_ON(t, t->done++)
#define FLYER_CAN_BE_HIT(size, from) \
    add_to_layer(&t->body, t->drawn_at); \
    HARMS(&t->body, 4, 30, from) \
    t->body.is_hit = 0; \
    t->body.tests = 1; \
    set_sphere(&t->body, t->drawn_at, size); \
    add_target(t, t->drawn_at, &t->can_be_shot, 0, t->drawn_at); \
    show_on_radar(t->at, 374);
/* hit by a shot: it has less life, and is shown in other colours for a moment */
#define LESS_LIFE(body, usual, lit) \
    if (body.is_hit != 0 && body.hit.group == 1) { \
        if (body.hit.c == 0) { \
            t->life--; \
            if (t->life <= 0) { \
                GO_ON(t, t->done = 4) \
            } else t->depths = (long)lit; \
        } else if (body.hit.c == 6) { \
            t->life -= 5; \
            if (t->life <= 0) { \
                GO_ON(t, t->done = 4) \
            } else t->depths = (long)lit; \
        } \
    } else t->depths = (long)usual;
#define TURNED(a) \
    a[0] = t->angle[0] + t->swing[0]; \
    a[1] = t->angle[1] + t->swing[1]; \
    a[2] = t->angle[2] + t->swing[2]; \
    push_matrix(); \
    translate_top(t->at); \
    rotate_top_y(a[1]); \
    rotate_top_x(a[0]); \
    rotate_top_z(a[2]); \
    m = top_matrix; \
    t->drawn_at[0] = (*m)[9]; \
    t->drawn_at[1] = (*m)[10]; \
    t->drawn_at[2] = (*m)[11];
#define DRAW(shape, move_, now_) { \
    long *move; \
    long parts, places, depths; \
    move = move_; \
    parts = 0; \
    places = 0; \
    depths = t->depths; \
    draw_0602374C((void *)shape, &move, now_, &parts, &places, &depths); }
#define PUFF(type, p, step_) \
    p = (type *)add_task(t, step_); \
    p->at[0] = t->at[0]; \
    p->at[1] = t->at[1]; \
    p->at[2] = t->at[2];
/* what it breaks into: seven pieces that fly on with it */
#define PIECES(places, shapes, hit, up) { \
    long *blow = hit; \
    long (*place)[3]; \
    void **shape; \
    for (place = places, shape = shapes; place < places + 7; place++, shape++) { \
        Piece *p = (Piece *)add_task(t, step_060922AC); \
        long *v = *place; \
        p->at[0] = t->at[0]; \
        p->at[1] = t->at[1]; \
        p->at[2] = t->at[2]; \
        p->speed[0] = (blow[0] >> 3) + v[0] + ram_0607CF48.speed[0]; \
        p->speed[1] = up; \
        p->speed[2] = (blow[2] >> 3) + v[2] + ram_0607CF48.speed[2]; \
        p->pull[1] = -48; \
        p->spin[0] = 56; \
        p->spin[1] = 113; \
        p->spin[2] = 28; \
        p->shape = *shape; \
    } }
#define TURN_TO_DRAGON(to) { \
    long d[3]; \
    struct { short x, y, z; } a; \
    d[0] = ram_0607FB70[0] - t->at[0]; \
    d[1] = ram_0607FB70[1] - t->at[1]; \
    d[2] = ram_0607FB70[2] - t->at[2]; \
    angles_of(d, (short *)&a); \
    to = a.y; }
void angles_of(long *v, short *angles);
void step_0601B678(Task *t), break_0601B748(Task *t);
void step_0601B890(Task *t);
void step_060907EC(Task *t), step_0609143C(Task *t), step_060914BA(Task *t), step_0609157A(Task *t), step_060922AC(Task *t);
