/* 06093EC8: a long worm whose two ends open: only an open end can be hurt. Waves run along it; all of its ten parts can be hit */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#define PARTS 10
#define HEAD 1          /* the ends that are open */
#define TAIL 2
#define IS_OPEN(t, end) ((t)->open & (end) && (end))
typedef struct {
    short n;
    long (*a)[3];
    long (*at)[3];                      /* 08 */
    long (*c)[3];                       /* 0C: by how much the waves move the points */
    long *d;
    long length;
    short wave[3], step[3];             /* 18 */
} Path;
typedef struct { long at[3], speed[3], how_fast; short angle[3]; } Going;
typedef struct {
    TASK
    char unknown_10[12];
    long count;                         /* 1C */
    Going motion;                       /* 20 */
    char unknown_44[20];
    short open, open_before;            /* 58 */
    char unknown_5c[6];
    short head_can_be_shot, tail_can_be_shot;       /* 62 */
    char unknown_66[4];
    short head_step, unknown_6c, head_time;         /* 6A */
    char unknown_70[8];
    short tail_step, unknown_7a, tail_time;         /* 78 */
    char unknown_7e[6];
    Path path;                          /* 84 */
    long (*drawn)[3];                   /* A8 */
    Body *bodies[PARTS];                /* AC */
    char red[PARTS], green[PARTS], blue[PARTS];     /* D4: 16 is as it was made */
} Snake;
extern long ram_060B0DB0[], ram_060B0E34[], ram_060B0EB8[], ram_060B0F3C[], ram_060B0FC0[], ram_060B1044[], ram_060B10C8[];
void go_060996CC(Path *p, void *table, short *angle);
void add_06092C68(void *t, long *at);
void hurt_06092EA4(void *t, long *at, void *hit);
void add_06092F3C(void *t, long *at, void *hit);

/* the waves go on, in one of seven ways */
#define WAVES(a, b, x, y, table) \
    p->wave[0] -= a; \
    p->wave[1] -= b; \
    p->wave[2] = 0; \
    p->step[0] = x; \
    p->step[1] = y; \
    p->step[2] = 0; \
    go_060996CC(p, table, g->angle);
void wave_06093EC8(Snake *t, int how)
{
    long unknown[11], was[11];
    Going *g = &t->motion;
    Path *p = &t->path;
    int i;

    switch (how) {
    case 0:
        WAVES(204, 102, 614, 409, ram_060B0DB0)
        break;
    case 1:
        WAVES(136, 102, 614, 409, ram_060B0E34)
        break;
    case 2:
        WAVES(136, 102, 614, 409, ram_060B0EB8)
        break;
    case 3:
        p->wave[0] -= 136;
        p->wave[2] = p->wave[1];
        p->step[0] = 614;
        p->step[1] = 204;
        p->step[2] = 204;
        for (i = 6; i < 11; i++) was[i] = p->c[i][1];
        go_060996CC(p, ram_060B0F3C, g->angle);
        for (i = 6; i < 11; i++) {
            if (p->c[i][1] == 0 && was[i] > 0) add_06092C68(t, p->at[i]);
        }
        break;
    case 4:
        WAVES(546, 409, 614, 409, ram_060B0FC0)
        break;
    case 5:
        WAVES(409, 273, 819, 614, ram_060B1044)
        break;
    case 6:
        WAVES(409, 273, 819, 614, ram_060B10C8)
        break;
    }
}

/* which part has been hit where it hurts, or -1 */
#define FADE(n) (31 - (n) * 2 < 16 ? 16 : 31 - (n) * 2)
int hit_06094124(Snake *t)
{
    Path *p = &t->path;
    Body *b = t->bodies[0];
    int i;

    if (b->is_hit) {
        if (IS_OPEN(t, HEAD) && 1) {
            PLAY(27, 127)
            hurt_06092EA4(t, b->touched, b->hit.at);
            for (i = 0; i < PARTS; i++) t->red[i] = FADE(i);
            return 0;
        }
        PLAY(23, 127)
        add_06092F3C(t, b->touched, b->hit.at);
        return -1;
    }
    for (i = 1; i < PARTS - 1; i++) {
        b = t->bodies[i];
        if (b->is_hit) {
            PLAY(23, 127)
            add_06092F3C(t, b->touched, b->hit.at);
            return i;
        }
    }
    b = t->bodies[PARTS - 1];
    if (b->is_hit) {
        if (IS_OPEN(t, TAIL) && 1) {
            PLAY(18, 127)
            hurt_06092EA4(t, p->at[PARTS], b->hit.at);
            for (i = PARTS - 1; i >= 0; i--) t->red[i] = FADE(PARTS - 1 - i);
            return PARTS - 1;
        }
        PLAY(23, 127)
        add_06092F3C(t, b->touched, b->hit.at);
        return -1;
    }
    return -1;
}

/* its parts can be hit, and its ends be aimed at */
#define PART(i, size) { \
    Body *body = t->bodies[i]; \
    add_to_layer(body, t->drawn[i]); \
    HARMS(body, 0, 16, (long *)0) \
    body->is_hit = 0; \
    body->tests = 1; \
    set_sphere(body, t->drawn[i], size); \
}
void place_0609438E(Snake *t)
{
    int i, last = PARTS - 1;

    t->drawn[0][1] -= 1280;
    add_target(t, t->drawn[0], &t->head_can_be_shot, 0, t->drawn[0]);
    PART(0, 2560)
    for (i = 1; i < last; i++) {
        t->drawn[i][1] -= 1280;
        PART(i, 2560)
    }
    t->drawn[last][1] -= 1280;
    PART(last, 2048)
    add_target(t, t->drawn[last], &t->tail_can_be_shot, 0, t->drawn[last]);
}
