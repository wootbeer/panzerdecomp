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
    short open, open_next;              /* 58 */
    char unknown_5c[2];
    short form;                         /* 5E */
    char unknown_60[2];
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
    short seen[PARTS];                  /* F2 */
} Snake;
#define ABOVE 1         /* in seen: above the water, has just come out, has just gone in, is drawn */
#define OUT 2
#define IN 4
#define DRAWN 8
extern long ram_060B0DB0[], ram_060B0E34[], ram_060B0EB8[], ram_060B0F3C[], ram_060B0FC0[], ram_060B1044[], ram_060B10C8[];
extern short ram_060B1244[8], ram_060B1254[8], ram_060B1224[16];
extern void *ram_060B1174[5], *ram_060B114C[PARTS];
extern long *ram_060B1188[3], *ram_060B1194[4], ram_060B11A4[32], ram_06046154[12];
void copy_later(void *from, void *to, int n);
void place_06098F7C(Path *p, long *at);
void bend_060991A2(Path *p, short (*angle)[3], long *length);
void copy_matrix(long *from, long *to);
void translate(long *by, long *m);
void translate_x(long x, long *m);
void translate_y(long y, long *m);
void translate_z(long z, long *m);
void rotate_x(short a, long *m);
void rotate_y(short a, long *m);
void mul_top(long *m);
long fixed_mul(long a, long b);
int is_in_view(long width, long depth);
void scale_top_x(long by);
void scale_top_y(long by);
void scale_top_z(long by);
int share_06023408(void *shape, unsigned short colour);
void add_06092B1C(void *t, long *at, long which);
void add_06092D94(void *t, long *at);
void add_06092E04(void *t, long *at, long which);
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

/* one step back to 16 */
#define FADE_BACK(x) \
    if ((x) > 16) { \
        if ((x) - 16 < 1) (x) = 16; \
        else (x)--; \
    } else { \
        if (16 - (x) < 1) (x) = 16; \
        else (x)++; \
    }
#define COLOUR(n) (t->blue[n] << 10 | t->green[n] << 5 | t->red[n] | 0x8000)
#define SINE(a) (((long *)0x200000)[(a) & 4095])
#define NOT_BELOW(n, x) ((x) < (n) ? (n) : (x))
#define IS(x, bit) ((x) & (bit) && (bit))
#define IS_ABOVE(i) ((*(Matrix *)m)[10] >= fixed_mul(5120, SINE(NOT_BELOW(0, -angle[i][0]))))
#define SPLASH(which) \
    v[0] = (*(Matrix *)m)[9]; \
    v[1] = (*(Matrix *)m)[10]; \
    v[2] = (*(Matrix *)m)[11]; \
    v[1] = 0; \
    add_06092B1C(t, v, which); \
    add_06092E04(t, v, t->count);
#define COME_OUT(i, which) \
    if (!IS(t->seen[i], ABOVE)) { \
        t->seen[i] |= ABOVE; \
        t->seen[i] |= OUT; \
        SPLASH(which) \
    } else t->seen[i] &= ~OUT; \
    t->seen[i] |= DRAWN; \
    t->seen[i] &= ~IN;
#define GO_IN(i, which) \
    if (IS(t->seen[i], ABOVE)) { \
        t->seen[i] &= ~ABOVE; \
        t->seen[i] |= IN; \
        SPLASH(which) \
    } else t->seen[i] &= ~IN; \
    t->seen[i] &= ~DRAWN; \
    t->seen[i] &= ~OUT;
#define PUT(i) \
    push_matrix(); \
    mul_top(m); \
    { \
        Matrix *top = top_matrix; \
 \
        t->drawn[i][0] = (*top)[9]; \
        t->drawn[i][1] = (*top)[10]; \
        t->drawn[i][2] = (*top)[11]; \
    }
#define DRAW_MOVING(shape, list, now, colours) { \
    long *move = list; \
    long parts = 0, places = 0, shades = (long)(colours); \
 \
    draw_0602374C(shape, &move, now, &parts, &places, &shades); \
}
void draw_06094504(Snake *t)
{
    long m[12];
    short angle[PARTS][3];
    long length[PARTS], v[3];
    unsigned short colour[7], ends[4];
    Going *g = &t->motion;
    Path *p = &t->path;
    unsigned short *c;
    int i, last = PARTS - 1;

    if (IS_OPEN(t, HEAD)) {
        copy_later(&ram_060B1244[t->count & 7], (void *)0x25c78c9e, 1);
        copy_later(&ram_060B1244[t->count & 7], (void *)0x25c78d32, 1);
    } else {
        copy_later(&ram_060B1254[t->count & 7], (void *)0x25c78c9e, 1);
        copy_later(&ram_060B1254[t->count & 7], (void *)0x25c78d32, 1);
    }
    i = PARTS - 1;
    do {
        FADE_BACK(t->red[i])
        FADE_BACK(t->green[i])
        FADE_BACK(t->blue[i])
    } while (--i >= 0);
    for (c = colour; c < colour + 7 && 1; c++) *c = COLOUR(0);
    ends[0] = COLOUR(PARTS - 1);
    ends[1] = COLOUR(PARTS - 1);
    ends[2] = ram_060B1224[t->count & 15];
    ends[3] = ram_060B1224[t->count & 15];
    if (t->open != t->open_next) {
        if ((t->open & HEAD) != (t->open_next & HEAD)) {
            if (t->open_next & HEAD && HEAD) {
                t->head_step = 1;
                t->head_time = 0;
            } else {
                t->head_step = 0;
                t->head_time = 0;
            }
        }
        if ((t->open & TAIL) != (t->open_next & TAIL)) {
            if (t->open_next & TAIL && TAIL) {
                t->tail_step = 1;
                t->tail_time = 0;
            } else {
                t->tail_step = 0;
                t->tail_time = 0;
            }
        }
        t->open = t->open_next;
    }
    t->head_time++;
    switch (t->head_step) {
    case 0:
        if (t->head_time >= 10) t->head_time = 0;
        break;
    case 1:
        if (t->head_time >= 10) {
            t->head_time = 0;
            t->head_step = 2;
        }
        break;
    case 2:
        if (t->head_time >= 10) {
            t->head_time = 0;
            t->head_step = 0;
        }
        break;
    }
    t->tail_time++;
    switch (t->tail_step) {
    case 0:
        if (t->tail_time >= 10) {
            t->tail_time = 0;
            t->tail_step = 2;
        }
        break;
    case 1:
        if (t->tail_time >= 20) {
            t->tail_time = 0;
            t->tail_step = 3;
        }
        break;
    case 2:
        t->tail_time = 0;
        break;
    case 3:
        if (t->tail_time >= 41) t->tail_time = 0;
        break;
    }
    place_06098F7C(&t->path, g->at);
    bend_060991A2(&t->path, angle, length);
    copy_matrix(ram_06046154, m);
    translate(p->at[0], m);
    rotate_y(angle[0][1], m);
    rotate_x(-angle[0][0], m);
    if (IS_ABOVE(0)) {
        t->head_can_be_shot &= ~2;
        COME_OUT(0, 0)
        PUT(0)
        if (is_in_view(15892, 11238)) {
            scale_top_z(length[0]);
            DRAW_MOVING(ram_060B1174[t->form], ram_060B1188[t->head_step], t->head_time, colour)
        }
        pop_matrix();
    } else {
        t->head_can_be_shot |= 2;
        GO_IN(0, 0)
        if (!(t->count & 3)) {
            v[0] = (*(Matrix *)m)[9];
            v[1] = (*(Matrix *)m)[10];
            v[2] = (*(Matrix *)m)[11];
            add_06092D94(t, v);
        }
        if (t->seen[0] & OUT ? 1 : 0) {
            PLAY(21, 127)
            PLAY(28, 127)
        }
        if (t->seen[0] & IN ? 1 : 0) {
            PLAY(22, 127)
        }
    }
    for (i = 1; i < last; i++) {
        copy_matrix(ram_06046154, m);
        translate_x(p->at[i][0], m);
        translate_y(p->at[i][1], m);
        translate_z(p->at[i][2], m);
        rotate_y(angle[(char)i][1], m);
        rotate_x(-angle[(char)i][0], m);
        if (IS_ABOVE((char)i)) {
            COME_OUT(i, 0)
            PUT(i)
            if (is_in_view(15892, 11238)) {
                scale_top_z(length[i]);
                scale_top_x(ram_060B11A4[(t->count + i) & 31]);
                scale_top_y(ram_060B11A4[(t->count + i) & 31]);
                share_06023408(ram_060B114C[i], COLOUR(i));
            }
            pop_matrix();
        } else {
            GO_IN(i, 0)
        }
    }
    copy_matrix(ram_06046154, m);
    translate_x(p->at[PARTS - 1][0], m);
    translate_y(p->at[PARTS - 1][1], m);
    translate_z(p->at[PARTS - 1][2], m);
    rotate_y(angle[PARTS - 1][1], m);
    rotate_x(-angle[PARTS - 1][0], m);
    if (IS_ABOVE(PARTS - 1)) {
        t->tail_can_be_shot &= ~2;
        COME_OUT(PARTS - 1, 1)
        PUT(PARTS - 1)
        if (is_in_view(15892, 11238)) {
            scale_top_x(ram_060B11A4[(t->count + PARTS - 1) & 31]);
            scale_top_y(ram_060B11A4[(t->count + PARTS - 1) & 31]);
            DRAW_MOVING((void *)0x2a0c14, ram_060B1194[t->tail_step], t->tail_time, ends)
        }
        pop_matrix();
    } else {
        t->tail_can_be_shot |= 2;
        GO_IN(PARTS - 1, 1)
    }
}
