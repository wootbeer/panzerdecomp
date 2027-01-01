/* 060951EA: two worms, one of ten parts and one of five. A part breaks off with every so much life that is lost, and falls. The small one
   comes along a path, throws things and goes to pieces at once */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#define PARTS 5         /* of the small one */
#define LARGE 10
typedef struct { short n; long (*a)[3], (*at)[3], (*c)[3]; long *d; long length; short pull[6]; } Path;
typedef struct {
    ENEMY_AT
    char unknown_14e[1];                /* 14E */
    char loose[1], burst[1];                /* how much has gone, by the life that is left */
    char life[1];                        /* 151 */
    short can_be_shot[LARGE];           /* 152 */
    short unknown_166;
    short what, what_before, unknown_16c, count;        /* 168 */
    char unknown_170[4];
    Path path;                          /* 174 */
    long (*drawn_to)[3];                   /* 198 */
    Body *bodies[LARGE];                /* 19C */
    char size[LARGE];                   /* 1C4: 16 is as it was made */
    char seen[LARGE];                   /* 1CE: 1: it is in view */
    short started;                      /* 1D8 */
} Worm;
typedef struct { long at[3], speed[3], how_fast; } Thing;
typedef struct {                        /* what it throws */
    TASK
    Task *parent;
    Thing motion;                       /* 14 */
    char unknown_30[32];
    short angle[3], count;              /* 50 */
    long unknown_58;
    Body body;                          /* 5C */
} Thrown;
typedef struct { long at[3], speed[3], unknown_18, from[3], pull[3]; } Fall;
typedef struct {                        /* a part that falls */
    TaskRoutine routine;
    Task *next;
    void *memory;
    char is_over, step, number, unknown_0f;
    Task *parent;
    Fall motion;                        /* 14 */
    long unknown_48;
    void *shape;                        /* 4C */
    short angle[3], count;              /* 50 */
    long unknown_58;
    Body body;                          /* 5C */
} Part;
extern char ram_060B752C[], ram_060B7540[], ram_060B7554[], ram_060B2004[];
extern short ram_060B6D40[16];
extern long ram_060B7B14[PARTS];
extern void *ram_060B7B34[PARTS];
extern short ram_060B1264[32], ram_060B12A4[16], ram_060B67EC[], ram_060B67FE[];
extern long ram_060B12C4[4], ram_060B1DD8[], ram_060B6730[], ram_060B6CF0[4], ram_060B6D10[PARTS][3], ram_0604BF24[];
extern int ram_060B6808[];
extern void *ram_060B6D00[4];
void add_06092AAC(void *t, long *at);
void hurt_06092EA4(void *t, long *at, void *hit);
void shoot_06092FD0(Worm *t, long *at);
void step_060951EA(Part *t);
int see_060969CC(long up, short angle, char *seen);
int see_06097A90(long up, short angle, char *seen);
void place_06098F7C(Path *p, long *at);
void bend_060991A2(Path *p, short (*angle)[3], long *length);
void go_060996CC(Path *p, void *table, short *angle);
void add_06092D94(void *t, long *at);
void add_06092B1C(void *t, long *at, long which);
int is_in_view(long width, long depth);
void scale_top_x(long by);
void scale_top_y(long by);
void scale_top_z(long by);
typedef struct { short count; long *move; } Moves;
extern short ram_060B6934[16];
extern void *ram_060B686C[5], *ram_060B6880[5], *ram_060B681C[LARGE], *ram_060B6844[LARGE];
extern long ram_060B68B4[32];
extern Moves ram_060B6894[4];
extern char ram_060B1FAC[], ram_060B2EEC[], ram_060B32A0[];
void add_06092E04(void *t, long *at, long which);
void copy_matrix(long *from, long *to);
void translate_x(long x, long *m);
void translate_y(long y, long *m);
void translate_z(long z, long *m);
void rotate_x(short a, long *m);
void rotate_y(short a, long *m);
void mul_top(long *m);
long fixed_mul(long a, long b);
extern long ram_06046154[12], ram_060B6954[], ram_060B69D8[], ram_060B6A5C[], ram_060B6B64[], ram_060B6BE8[], ram_060B6C6C[];
extern long ram_060B7778[], ram_060B77FC[], ram_060B7880[], ram_060B7988[], ram_060B7A0C[], ram_060B7A90[], ram_060B7738[16];
extern void *ram_060B7724[PARTS];
void step_060954EC(Part *t);
short damage_06096000(Body *b);
void throw_06096D38(Worm *t, long *at, int n);
void burst_06096E28(Worm *t);
void add_06097322(Worm *t);
int share_06023408(void *shape, unsigned short colour);
int abs(int x);
void aim_06015100(long *from, long *to, long *by);
void angles_of(long *v, short *angles);
void transform_0601F2BC(long *v, long *to, Matrix *m);
int init_path_06098EF4(void *t, Path *p, short n, long length);
void *get_memory(void *t, int n);
void step_060970DE(Thrown *t);
short damage_060976EA(Body *b);
void break_06097DFC(Worm *t);

#define TURN(a, b, c) t->angle[0] += a; t->angle[1] += b; t->angle[2] += c;
void step_060951EA(Part *t)
{
    Fall *f = &t->motion;
    long drawn[3];
    int n;

    t->count++;
    switch (t->step) {
    case 0:
        t->body.place.group = 2;
        n = add_child(0, &t->body);
        t->step++;
    case 1:
        if (t->body.is_hit ? 1 : 0) {
            long *hit = t->body.hit.at;

            f->speed[0] += hit[0] << 1;
            f->speed[2] += hit[2] << 1;
        }
        switch (t->number & 3) {
        case 0:
            TURN(227, 227, 455)
            break;
        case 1:
            TURN(113, 113, 227)
            break;
        case 2:
            t->angle[0] -= 91; t->angle[1] -= 91; t->angle[2] -= 182;
            break;
        case 3:
            t->angle[0] -= 273; t->angle[1] -= 273; t->angle[2] -= 409;
            break;
        }
        ADD(f->speed, f->pull)
        ADD(f->at, f->speed)
        if (f->at[1] <= 0) {
            add_06092AAC(t, f->at);
            t->routine = 0;
            break;
        }
        push_matrix();
        translate_top(f->at);
        rotate_top_x(t->angle[0]);
        rotate_top_y(t->angle[1]);
        rotate_top_z(t->angle[2]);
        {
            Matrix *m = top_matrix;

            drawn[0] = (*m)[9];
            drawn[1] = (*m)[10];
            drawn[2] = (*m)[11];
        }
        share_06023408(t->shape, ram_060B1264[t->count > 31 ? 31 : t->count]);
        add_to_layer(&t->body, drawn);
        HARMS(&t->body, 4, 10, t->motion.from)
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_sphere(&t->body, drawn, 1280);
        if (t->count < 8) {
            long back[3];

            back[0] = -f->speed[0];
            back[1] = -f->speed[1];
            back[2] = -f->speed[2];
            if (!(t->count + t->number & 1)) hurt_06092EA4(t, drawn, back);
        }
        pop_matrix();
        break;
    }
}

void drop_06095494(Task *t, long *at)
{
    Part *p = (Part *)add_task(t, step_060954EC);

    p->motion.at[0] = at[0];
    p->motion.at[1] = at[1];
    p->motion.at[2] = at[2];
    p->motion.speed[0] = ram_0607FB7C[0];
    p->motion.speed[1] = ram_0607FB7C[1] + 2560;
    p->motion.speed[2] = ram_0607FB7C[2];
    p->motion.pull[0] = 0;
    p->motion.pull[1] = -120;
    p->motion.pull[2] = 0;
    p->angle[0] = 0;
    p->angle[1] = 0;
    p->angle[2] = 0;
}

void step_060954EC(Part *t)
{
    Fall *f = &t->motion;
    short colour[2];

    t->count++;
    switch (t->step) {
    case 0:
        colour[0] = colour[1] = ram_060B12A4[t->count & 15];
        TURN(113, 113, 227)
        ADD(f->speed, f->pull)
        ADD(f->at, f->speed)
        if (f->at[1] <= 0) {
            t->routine = 0;
            break;
        }
        if (t->count > 60) {
            t->routine = 0;
            break;
        }
        push_matrix();
        translate_top(f->at);
        rotate_top_x(t->angle[0]);
        rotate_top_y(t->angle[1]);
        rotate_top_z(t->angle[2]);
        {
            long *move;
            long parts, places, depths;

            move = 0;
            parts = 0;
            places = 0;
            depths = (long)colour;
            draw_0602374C((void *)0x2a0c6c, &move, 0, &parts, &places, &depths);
        }
        pop_matrix();
        break;
    }
}

void throw_0609562C(Worm *t, long *at, int n)
{
    int i;

    for (i = n & 3; i > 0; i--) {
        Part *p = (Part *)add_task(t, step_060951EA);

        p->motion.at[0] = at[0];
        p->motion.at[1] = at[1];
        p->motion.at[2] = at[2];
        p->motion.speed[0] = ram_060B12C4[i] + ram_0607FB7C[0];
        p->motion.speed[1] = ram_0607FB7C[1] + 1280;
        p->motion.speed[2] = ram_0607FB7C[2] + 1280;
        p->motion.pull[0] = 0;
        p->motion.pull[1] = -60;
        p->motion.pull[2] = 0;
        p->angle[0] = i * 341;
        p->angle[1] = i * 341;
        p->angle[2] = i * 341;
        p->shape = (void *)0x2a0a40;
    }
}

#define INIT_LARGE \
    int i; \
\
    if (!init_path_06098EF4(t, &t->path, 10, 4608)) t->routine = 0; \
    for (i = 10; i >= 0; i--) { \
        t->path.a[i][0] = 0; \
        t->path.a[i][1] = -12800; \
        t->path.a[i][2] = 0; \
        t->path.c[i][0] = 0; \
        t->path.c[i][1] = 0; \
        t->path.c[i][2] = 0; \
    } \
    t->drawn_to = get_memory(t, LARGE * 12); \
    i = 9; \
    do { \
        t->can_be_shot[i] = 1; \
        t->seen[i] = 0; \
        t->bodies[i] = new_body(); \
        t->drawn_to[i][2] = 0x271000; \
        t->size[i] = 16; \
        t->bodies[i]->place.group = 2; \
        add_child(0, t->bodies[i]); \
    } while (--i >= 0); \
    t->life[0] = 110; \
    t->loose[0] = 4; \
    t->burst[0] = 8; \
    ram_06082940->shown++; \
    ram_0604BF24[0]++;
void init_06095720(Worm *t)
{
    INIT_LARGE
}

void init_060958E8(Worm *t)
{
    INIT_LARGE
}

/* each part goes back to its size */
#define SHRINK(p) \
    i = p->n; \
    while (--i >= 0) { \
        if (t->size[i] > 16) { \
            if (t->size[i] - 16 < 2) t->size[i] = 16; \
            else t->size[i] += -2; \
        } else { \
            if (16 - t->size[i] < 2) t->size[i] = 16; \
            else t->size[i] += 2; \
        } \
    }
/* the parts near the one that was hit swell */
#define SWELL(b, i, how) \
    if (b->is_hit) { \
        b->is_hit = 0; \
        t->life[0] -= damage_06096000(b); \
        hurt_06092EA4(t, b->touched, &b->hit); \
        for (i = p->n - 1; i >= 0; i--) t->size[i] = (how) < 16 ? 16 : (how); \
    }
void step_06095A9C(Worm *t)
{
    Path *p = &t->path;
    int loose = t->loose[0], burst = t->burst[0];
    int i, k;
    Body *b;

    SHRINK(p)
    if (t->seen[0] & 1 ? 1 : 0) {
        b = t->bodies[0];
        SWELL(b, i, 31 - i * 2)
    }
    for (k = 1; k < p->n - 1; k++) {
        if (t->seen[k] & 1 ? 1 : 0) {
            b = t->bodies[k];
            SWELL(b, i, 24 - abs((i - k) * 4))
        }
    }
    if (t->seen[p->n - 1] & 1 ? 1 : 0) {
        b = t->bodies[p->n - 1];
        SWELL(b, i, 31 - (p->n - i - 1) * 4)
    }
    for (t->burst[0] = 0; t->life[0] > ram_060B67EC[t->burst[0]]; t->burst[0]++) ;
    if (burst != t->burst[0]) {
        PLAY(27, 127)
        burst_06096E28(t);
        t->time = 4;
    }
    for (t->loose[0] = 0; t->life[0] > ram_060B67FE[t->loose[0]]; t->loose[0]++) ;
    if (loose != t->loose[0]) {
        PLAY(27, 127)
        throw_06096D38(t, t->path.at[0], ram_060B6808[loose]);
        t->time = 5;
    }
    if (t->life[0] < 0) {
        PLAY(25, 127)
        GO_ON(t, t->done = 3)
        t->list_a = ram_060B6730;
        t->count_a = 0;
        ram_06082940->gone++;
        for (i = 9; i >= 0; i--) t->can_be_shot[i] = 3;
    }
}

void see_06095E9C(Worm *t)
{
    long v[3];
    Body *q;
    int i;

    for (i = 0; i < t->path.n; i++) {
        if (t->seen[i] & 1 ? 1 : 0) {
            t->drawn_to[i][1] -= 2560;
        } else {
            v[0] = t->path.at[i][0];
            v[1] = 0;
            v[2] = t->path.at[i][2];
            transform_0601F2BC(v, t->drawn_to[i], top_matrix);
        }
        add_target(t, t->drawn_to[i], &t->can_be_shot[i], 0, t->drawn_to[i]);
        q = t->bodies[i];
        add_to_layer(q, t->drawn_to[i]);
        HARMS(q, 6, 32, (long *)0)
        q->is_hit = 0;
        q->tests = 1;
        set_sphere(q, t->drawn_to[i], 2560);
    }
    show_on_radar(t->at, 375);
}

short damage_06096000(Body *b)
{
    short n;

    if (b->hit.group == 1) {
        switch (b->hit.c) {
        case 0: case 1: case 2: case 3: case 4: case 5:
            n = 1;
            break;
        case 6: case 7: case 8: case 9: case 10: case 11:
            n = 2;
            break;
        case 12: case 13: case 14: case 15: case 16: case 17:
            n = 0;
            break;
        }
    } else n = 0;
    return n;
}

void end_0609605E(Worm *t)
{
    int i;

    i = 9;
    do free_body(t->bodies[i]); while (--i >= 0);
    if (--ram_0604BF24[0] <= 0 && ram_0607CF48.number <= 103) add_06097322(t);
    t->routine = 0;
}

/* the large one: its head and its last part are models that move, the parts between them swell and shrink */
#define SHADE(n) (t->size[n] | 0xc200)
#define WHERE(i) \
    copy_matrix(ram_06046154, m); \
    translate_x(p->at[i][0], m); \
    translate_y(p->at[i][1], m); \
    translate_z(p->at[i][2], m); \
    v[0] = (*(Matrix *)m)[9]; \
    v[1] = (*(Matrix *)m)[10]; \
    v[2] = (*(Matrix *)m)[11];
#define TURN_TO(i) \
    rotate_y(angle[(char)(i)][1], m); \
    rotate_x(-angle[(char)(i)][0], m); \
    push_matrix(); \
    mul_top(m); \
    { \
        Matrix *top = top_matrix; \
 \
        t->drawn_to[i][0] = (*top)[9]; \
        t->drawn_to[i][1] = (*top)[10]; \
        t->drawn_to[i][2] = (*top)[11]; \
    }
#define DRAW_MOVING(shape, list, now, colours) { \
    long *move = list; \
    long parts = 0, places = 0, shades = (long)(colours); \
 \
    draw_0602374C(shape, &move, now, &parts, &places, &shades); \
}
#define SPLASH(i) \
    v[1] = 0; \
    add_06092B1C(t, v, i); \
    add_06092E04(t, v, t->age);
void draw_060960BA(Worm *t)
{
    long m[12];
    short angle[LARGE][3];
    long length[LARGE], v[3];
    unsigned short colour[7], ends[4];
    Path *p = &t->path;
    unsigned short *c;
    int i;

    {
        unsigned short n = SHADE(0);

        for (c = colour; c < colour + 7 && 1; c++) *c = n;
    }
    ends[0] = ends[1] = SHADE(9);
    ends[2] = ends[3] = ram_060B6934[t->age & 15];
    place_06098F7C(&t->path, t->at);
    bend_060991A2(&t->path, angle, length);
    for (c = colour; c < colour + 7 && 1; c++) *c = SHADE(0);
    WHERE(0)
    if (see_060969CC(v[1], angle[0][0], &t->seen[0])) {
        TURN_TO(0)
        if (is_in_view(7240, 5120)) {
            scale_top_z(length[0]);
            if (!t->unknown_14e[0]) DRAW_MOVING(ram_060B686C[t->loose[0]], t->move, t->now, colour)
            else DRAW_MOVING(ram_060B6880[t->loose[0]], t->move, t->now, colour)
        }
        pop_matrix();
    } else {
        if (!(t->age & 7)) add_06092D94(t, v);
    }
    if (t->seen[0] & 4 ? 1 : 0) {
        PLAY(22, 127)
        SPLASH(0)
    }
    if (t->seen[0] & 2 ? 1 : 0) {
        PLAY(21, 127)
        PLAY(28, 127)
        SPLASH(0)
    }
    for (i = 1; i < p->n - 1; i++) {
        WHERE(i)
        if (see_060969CC(v[1], angle[(char)i][0], &t->seen[i])) {
            TURN_TO(i)
            if (is_in_view(7240, 5120)) {
                scale_top_z(length[i]);
                scale_top_x(ram_060B68B4[(t->age + i) & 31]);
                scale_top_y(ram_060B68B4[(t->age + i) & 31]);
                if (i <= t->burst[0]) {
                    if (!t->unknown_14e[0]) share_06023408(ram_060B681C[i], SHADE(i));
                    else share_06023408(ram_060B6844[i], SHADE(i));
                } else share_06023408(ram_060B32A0, SHADE(i));
            }
            pop_matrix();
        }
        if ((t->seen[i] & 4 ? 1 : 0) || (t->seen[i] & 2 ? 1 : 0)) {
            SPLASH(i)
        }
    }
    ends[0] = SHADE(p->n - 1);
    ends[1] = SHADE(p->n - 1);
    ends[2] = ram_060B6934[t->age & 15];
    ends[3] = ram_060B6934[t->age & 15];
    WHERE(p->n - 1)
    if (see_060969CC(v[1], angle[(char)(p->n - 1)][0], &t->seen[p->n - 1])) {
        TURN_TO(p->n - 1)
        if (is_in_view(7240, 5120)) {
            scale_top_x(ram_060B68B4[(t->age + p->n - 1) & 31]);
            scale_top_y(ram_060B68B4[(t->age + p->n - 1) & 31]);
            if (!t->unknown_14e[0]) DRAW_MOVING(ram_060B1FAC, ram_060B6894[t->what_before].move, t->count, ends)
            else DRAW_MOVING(ram_060B2EEC, ram_060B6894[t->what_before].move, t->count, ends)
        }
        pop_matrix();
    }
    if (++t->count >= ram_060B6894[t->what_before].count) t->count = 0;
    if ((t->seen[p->n - 1] & 4 ? 1 : 0) || (t->seen[p->n - 1] & 2 ? 1 : 0)) {
        SPLASH(p->n - 1)
    }
}

/* is what is so far up above the water? 1: yes, 2: it has just come out, 4: it has just gone in */
#define SINE(a) (((long *)0x200000)[(a) & 4095])
#define COSINE(a) (((long *)0x201000)[(a) & 4095])
#define SIGNED(a) (((a) & 4095) >= 2048 ? ((a) & 4095) - 4096 : (a) & 4095)
#define ABOVE(up, f) \
    if ((up) < 0) { \
        if (*f & 1 ? 1 : 0) *f |= 4; \
        else *f &= ~4; \
        *f &= ~1; \
        *f &= ~2; \
        return 0; \
    } else { \
        if (*f & 1 ? 1 : 0) *f &= ~2; \
        else *f |= 2; \
        *f |= 1; \
        *f &= ~4; \
        return 1; \
    }
#define SEE(a, b) \
    if (SIGNED(angle) > 512) { \
        ABOVE(up, seen) \
    } else if (SIGNED(angle) > 0) { \
        ABOVE(up - fixed_mul(a, COSINE(angle)), seen) \
    } else { \
        ABOVE(up + fixed_mul(b, SINE(angle - 512)), seen) \
    }
int see_060969CC(long up, short angle, char *seen)
{
    long over = 2560, under = 5888;

    SEE(over, under)
}

#define PULL(a, b, c, d, e, f) p->pull[0] -= a; p->pull[1] -= b; p->pull[2] = c; p->pull[3] = d; p->pull[4] = e; p->pull[5] = f;
void move_06096B70(Worm *t)
{
    Path *p = &t->path;

    switch (t->time) {
    case 0:
        PULL(204, 102, 0, 614, 409, 0)
        go_060996CC(p, ram_060B6954, t->angle);
        break;
    case 1:
        PULL(136, 102, 0, 614, 409, 0)
        go_060996CC(p, ram_060B69D8, t->angle);
        break;
    case 2:
        PULL(136, 102, 0, 614, 409, 0)
        go_060996CC(p, ram_060B6A5C, t->angle);
        break;
    case 4:
        PULL(546, 409, 0, 614, 409, 0)
        go_060996CC(p, ram_060B6B64, t->angle);
        break;
    case 5:
        PULL(409, 273, 0, 819, 614, 0)
        go_060996CC(p, ram_060B6BE8, t->angle);
        break;
    case 6:
        PULL(409, 273, 0, 819, 614, 0)
        go_060996CC(p, ram_060B6C6C, t->angle);
        break;
    }
}

void throw_06096D38(Worm *t, long *at, int n)
{
    int i;

    for (i = n & 3; i > 0; i--) {
        Part *p = (Part *)add_task(t, step_060951EA);

        p->number = i;
        p->motion.at[0] = at[0];
        p->motion.at[1] = at[1];
        p->motion.at[2] = at[2];
        p->motion.speed[0] = ram_060B6CF0[i] + ram_0607FB7C[0];
        p->motion.speed[1] = ram_0607FB7C[1] + 1280;
        p->motion.speed[2] = ram_0607FB7C[2] + 128;
        p->motion.pull[0] = 0;
        p->motion.pull[1] = -60;
        p->motion.pull[2] = 0;
        p->angle[0] = i * 341;
        p->angle[1] = i * 341;
        p->angle[2] = i * 341;
        p->shape = ram_060B1DD8;
    }
}

#define NOT_BELOW(n, x) ((x) < (n) ? (n) : (x))
void burst_06096E28(Worm *t)
{
    int i;

    i = 4;
    do {
        Part *p = (Part *)add_task(t, step_060951EA);

        p->number = i;
        p->motion.at[0] = t->path.at[t->burst[0] + 1][0] + ram_060B6D10[(char)i][0];
        p->motion.at[1] = t->path.at[t->burst[0] + 1][1] + ram_060B6D10[(char)i][1];
        p->motion.at[2] = t->path.at[t->burst[0] + 1][2] + ram_060B6D10[(char)i][2];
        p->motion.speed[0] = (ram_0607FB70[0] - p->motion.at[0] + abs((i - 2) * 2560)) / 40 + ram_0607CF48.speed[0];
        p->motion.speed[1] = abs((i - 2) * 128) + ram_0607CF48.speed[1] + 627;
        p->motion.speed[2] = NOT_BELOW(0, (ram_0607FB70[2] - p->motion.at[2] + (i - 2) * 2560) / 40) + ram_0607CF48.speed[2];
        p->motion.pull[0] = 0;
        p->motion.pull[1] = -30;
        p->motion.pull[2] = 0;
        p->shape = ram_060B6D00[i];
    } while (--i >= 0);
}

void gather_06096F8E(Worm *t)
{
    int i;

    for (i = 10; i >= 0; i--) {
        t->path.a[i][0] = t->at[0];
        t->path.a[i][1] = t->at[1];
        t->path.a[i][2] = t->at[2];
        t->path.at[i][0] = t->at[0];
        t->path.at[i][1] = t->at[1];
        t->path.at[i][2] = t->at[2];
    }
}

void set_06096FF8(Worm *t)
{
    t->unknown_14e[0] = 1;
}

void do_06097000(Worm *t, int what)
{
    t->what = what;
    if (t->what_before != t->what) {
        t->what_before = t->what;
        t->count = 0;
    }
}

void shoot_06097024(Worm *t)
{
    long v[3];

    v[0] = t->at[0];
    v[1] = t->at[1] - 2560;
    v[2] = t->at[2];
    shoot_06092FD0(t, t->at);
}

/* from the end of its tail */
void throw_0609706A(Worm *t)
{
    Path *p = &t->path;
    Thrown *n = (Thrown *)add_task(t, step_060970DE);
    int k;

    n->motion.at[0] = p->at[p->n - 1][0];
    n->motion.at[1] = p->at[p->n - 1][1];
    n->motion.at[2] = p->at[p->n - 1][2];
    n->motion.at[1] -= 2560;
    n->body.place.group = 2;
    k = add_child(0, &n->body);
}

void step_060970DE(Thrown *t)
{
    Thing *f = &t->motion;
    long before;
    short colour[2];
    long drawn[3];
    long *to = drawn;

    t->count++;
    before = f->at[1];
    switch (t->step) {
    case 0:
        t->angle[0] = 1024;
        f->speed[0] = 0;
        f->speed[1] = 1280;
        f->speed[2] = 0;
        ADD(f->at, f->speed)
        if (before <= 0 && f->at[1] > 0) add_06092AAC(t, f->at);
        if (t->count > 2) {
            short a[3];
            long by[3];

            COPY(by, ram_0607CF48.speed)
            f->how_fast = 1920;
            aim_06015100(f->at, ram_0607FB70, by);
            angles_of(f->speed, a);
            t->angle[0] = -a[0];
            t->angle[1] = a[1];
            t->step++;
        }
        break;
    case 1:
        ADD(f->at, f->speed)
        if (before <= 0 && f->at[1] > 0) add_06092AAC(t, f->at);
        if (t->count > 100) {
            t->routine = 0;
            return;
        }
        break;
    }
    colour[0] = colour[1] = ram_060B6D40[t->count & 15];
    if (f->at[1] > 1280) {
        Matrix *m;
        Body *b;
        long *move;
        long parts, places, depths;

        push_matrix();
        translate_top(f->at);
        m = top_matrix;
        to[0] = (*m)[9];
        to[1] = (*m)[10];
        to[2] = (*m)[11];
        rotate_top_y(t->angle[1]);
        rotate_top_x(t->angle[0]);
        move = 0;
        parts = 0;
        places = 0;
        depths = (long)colour;
        draw_0602374C(ram_060B2004, &move, 0, &parts, &places, &depths);
        pop_matrix();
        add_to_layer(&t->body, to);
        HARMS(&t->body, 1, 32, (long *)0)
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_sphere(&t->body, to, 512);
    }
}

int is_time_060972FC(Worm *t, long speed, short n)
{
    if (t->at[1] <= 0) {
        if (ram_0607CF48.number >= t->started + n) return 1;
        t->speed[1] = speed;
    }
    return 0;
}

void add_06097322(Worm *t)
{
    add_06015C7C(t, ram_060B752C);
    add_06015C7C(t, ram_060B7540);
    add_06015C7C(t, ram_060B7554);
}

void init_06097360(Worm *t)
{
    int i;

    if (!init_path_06098EF4(t, &t->path, 5, 1748)) t->routine = 0;
    i = 5;
    do {
        t->path.a[i][0] = 0;
        t->path.a[i][1] = 0;
        t->path.a[i][2] = 0;
        t->path.c[i][0] = 0;
        t->path.c[i][1] = 0;
        t->path.c[i][2] = 0;
    } while (--i >= 0);
    t->drawn_to = get_memory(t, PARTS * 12);
    i = 4;
    do {
        t->can_be_shot[i] = 1;
        t->seen[i] = 0;
        t->bodies[i] = new_body();
        t->drawn_to[i][2] = 0x271000;
        t->size[i] = 16;
        t->bodies[i]->place.group = 2;
        add_child(0, t->bodies[i]);
    } while (--i >= 0);
    t->life[0] = 1;
    t->started = ram_0607CF48.number;
    ram_06082940->shown++;
}

void step_060974E2(Worm *t)
{
    Path *p = &t->path;
    Body *b;
    int i;

    i = p->n;
    while (--i >= 0) {
        if (t->size[i] > 16) {
            if (t->size[i] - 16 < 2) t->size[i] = 16;
            else t->size[i] += -2;
        } else {
            if (16 - t->size[i] < 2) t->size[i] = 16;
            else t->size[i] += 2;
        }
    }
    b = t->bodies[0];
    if (b->is_hit) {
        b->is_hit = 0;
        t->life[0] -= damage_060976EA(b);
        hurt_06092EA4(t, b->touched, &b->hit);
        for (i = p->n - 1; i >= 0; i--) t->size[i] = 31 - i * 2 < 16 ? 16 : 31 - i * 2;
    }
    if (t->life[0] < 0) {
        PLAY(25, 127)
        GO_ON(t, t->done = 3)
    }
}

void step_06097648(Worm *t)
{
    Body *q;

    if (!(t->seen[0] & 1 ? 1 : 0)) {
        long v[3];

        v[0] = t->path.at[0][0];
        v[1] = 0;
        v[2] = t->path.at[0][2];
        transform_0601F2BC(v, t->drawn_to[0], top_matrix);
    }
    add_target(t, t->drawn_to[0], t->can_be_shot, 0, t->drawn_to[0]);
    q = t->bodies[0];
    add_to_layer(q, t->drawn_to[0]);
    HARMS(q, 6, 30, (long *)0)
    q->is_hit = 0;
    q->tests = 1;
    set_sphere(q, t->drawn_to[0], 1280);
    show_on_radar(t->at, 374);
}

short damage_060976EA(Body *b)
{
    short n;

    if (b->hit.group == 1) {
        switch (b->hit.c) {
        case 0: case 1: case 2: case 3: case 4: case 5:
            n = 1;
            break;
        case 6: case 7: case 8: case 9: case 10: case 11:
            n = 2;
            break;
        case 12: case 13: case 14: case 15: case 16: case 17:
            n = 0;
            break;
        }
    } else n = 100;
    return n;
}

void die_0609776E(Worm *t)
{
    ram_06082940->gone++;
    break_06097DFC(t);
    GO_ON(t, t->done = 2)
}

void end_060977A8(Worm *t)
{
    int i;

    for (i = 4; i >= 0; i--) FREE_BODY(t->bodies[i]);
    t->routine = 0;
}

void draw_060977E8(Worm *t)
{
    Path *p = &t->path;
    short angle[PARTS][3];
    long length[PARTS], m[12], v[3];
    int i;

    place_06098F7C(p, t->at);
    bend_060991A2(p, angle, length);
    for (i = 0; i < PARTS; i++) {
        copy_matrix(ram_06046154, m);
        translate_x(p->at[i][0], m);
        translate_y(p->at[i][1], m);
        translate_z(p->at[i][2], m);
        rotate_y(angle[(char)i][1], m);
        rotate_x(-angle[(char)i][0], m);
        v[0] = (*(Matrix *)m)[9];
        v[1] = (*(Matrix *)m)[10];
        v[2] = (*(Matrix *)m)[11];
        if (see_06097A90(v[1], angle[(char)i][0], &t->seen[i])) {
            push_matrix();
            mul_top(m);
            {
                Matrix *top = top_matrix;

                t->drawn_to[i][0] = (*top)[9];
                t->drawn_to[i][1] = (*top)[10];
                t->drawn_to[i][2] = (*top)[11];
            }
            scale_top_z(length[i]);
            scale_top_x(ram_060B7738[(t->age + i) & 15]);
            scale_top_y(ram_060B7738[(t->age + i) & 15]);
            do share_06023208(ram_060B7724[i]); while (0);
            pop_matrix();
        } else {
            if (!(t->age & 7)) add_06092D94(t, v);
        }
        if (t->seen[i] & 4 ? 1 : 0) {
            PLAY(22, 127)
            v[1] = 0;
            add_06092AAC(t, v);
        }
        if (t->seen[i] & 2 ? 1 : 0) {
            PLAY(21, 127)
            v[1] = 0;
            add_06092AAC(t, v);
            add_06092E04(t, v, t->age);
        }
    }
}

int see_06097A90(long up, short angle, char *seen)
{
    long over = 1280, under = 1792;

    SEE(over, under)
}

void move_06097C34(Worm *t)
{
    Path *p = &t->path;

    switch (t->time) {
    case 0:
        PULL(204, 102, 0, 614, 409, 0)
        go_060996CC(p, ram_060B7778, t->angle);
        break;
    case 1:
        PULL(136, 102, 0, 614, 409, 0)
        go_060996CC(p, ram_060B77FC, t->angle);
        break;
    case 2:
        PULL(136, 102, 0, 614, 409, 0)
        go_060996CC(p, ram_060B7880, t->angle);
        break;
    case 4:
        PULL(546, 409, 0, 614, 409, 0)
        go_060996CC(p, ram_060B7988, t->angle);
        break;
    case 5:
        PULL(409, 273, 0, 819, 614, 0)
        go_060996CC(p, ram_060B7A0C, t->angle);
        break;
    case 6:
        PULL(409, 273, 0, 819, 614, 0)
        go_060996CC(p, ram_060B7A90, t->angle);
        break;
    }
}

void break_06097DFC(Worm *t)
{
    int i;

    i = 0;
    do {
        Part *p = (Part *)add_task(t, step_060951EA);

        p->number = i;
        p->motion.at[0] = t->path.at[i][0];
        p->motion.at[1] = t->path.at[i][1];
        p->motion.at[2] = t->path.at[i][2];
        p->motion.speed[0] = ram_060B7B14[i];
        p->motion.speed[1] = 640;
        p->motion.speed[2] = ram_0607FB7C[2] - 640;
        p->motion.pull[0] = 0;
        p->motion.pull[1] = -60;
        p->motion.pull[2] = 0;
        p->angle[0] = i * 341;
        p->angle[1] = i * 341;
        p->angle[2] = i * 341;
        p->shape = ram_060B7B34[i];
    } while (++i < PARTS);
}

/* it starts at the end of the one that it came from */
void start_06097EDC(Worm *t)
{
    int i;

    t->old_at[0] = ((Worm *)t->parent)->path.at[t->path.n][0];
    t->old_at[1] = ((Worm *)t->parent)->path.at[t->path.n][1];
    t->old_at[2] = ((Worm *)t->parent)->path.at[t->path.n][2];
    t->old_at[1] = 0;
    i = 5;
    do {
        t->path.a[i][0] = t->old_at[0];
        t->path.a[i][1] = t->old_at[1];
        t->path.a[i][2] = t->old_at[2];
    } while (--i >= 0);
}

void gather_06097FCC(Worm *t)
{
    int i;

    i = 5;
    do {
        t->path.a[i][0] = t->old_at[0];
        t->path.a[i][1] = t->old_at[1];
        t->path.a[i][2] = t->old_at[2];
    } while (--i >= 0);
}
