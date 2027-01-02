/* 060AD5C0: rows of things that stand upright on the ground, twice; a large one and its parts: itself and its body, three pairs that move along with it, two arms and two guns, each of three bodies; how the whole goes; what is
   drawn of each from far off; how arms and guns swing, and when the guns shoot (one file in the game) */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "drawing.h"
typedef struct { Body *body[1]; } HungPart;
typedef struct { long at[3], size; } Round;
typedef struct { long at[3], speed[3], pace; short way[3], turn[3]; } Flight;
typedef struct { long at[3]; short until; } Start;
struct Part;
typedef struct {
    TASK
    Task *parent;
    Start *start;
    long at[3], speed[3], pace;         /* 18 */
    short way[3], turn[3], unknown_40[9], flags;        /* 34 */
    long unknown_54, phase, left;       /* 54 */
    Body *body, *parts[20];             /* 60 */
    struct Part *part0, *part1, *part2, *part3, *part4, *part5, *part6, *part7;         /* B4 */
    Matrix matrix;                      /* D4 */
    long life, is_open, wait;           /* 104 */
} Large;
typedef struct Part {
    TASK
    Large *parent;
    long unknown_14, at[3], speed[3], seen[3];  /* 18, 24, 30 */
    short turn[4];                      /* 3C */
    HungPart *parts;                    /* 44 */
    short flags, unknown_4a[3];         /* 48 */
    long phase, left, is_there, is_shooting, wait, shots;       /* 50 */
} Part;
typedef struct { TASK Task *parent; long unknown_14[2], at[3], unknown_28[15], pace; } Shot;
typedef struct { TASK Task *parent; long at[3], speed[3]; } Smoke;
typedef struct { TASK Task *parent; char unknown_14[84]; long to[3]; } Flash;
typedef struct { long sine[1024], cosine[4096]; } Sines;
typedef struct { char unknown_00[24]; long depth, width; void *far; } Shape;
extern long ram_0607FD10[], ram_060C3EC0[], ram_060C3ECC[];
extern long ram_060C3D28[], ram_060C3D54[], ram_060C3D80[], ram_060C3DAC[], ram_060C3DF4[], ram_060C3E3C[], ram_060C3E78[];
extern Round ram_060C3D34[], ram_060C3D60[], ram_060C3D8C[], ram_060C3DC4[], ram_060C3E0C[], ram_060C3E48[], ram_060C3E90[];
void push_this_matrix(long *m);
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void transform_0601F2BC(long *v, long *to, long *m);
long fixed_mul(long a, long b);
void share_06023408(void *shape, long shade);
int is_in_view(long width, long depth);
long shade_0609C96A(long depth);
void step_0601D070(Flash *t);
void step_0601CAFC(Shot *t);
void step_0609BE30(Smoke *t);
void step_0609C00E(Smoke *t);
void step_0609C3D6(Smoke *t);
int transform_near(long *v, long *to, long *m);
void project(long *v, short *to);
void add_to_layer(Body *b, long *at);
void copy_matrix(long *from, long *to);
void go_060B07A4(Large *t);
extern short ram_0607FB5C;
extern long ram_060C3CEC[], ram_060C3CF8[], ram_060C3CFC[];
extern Round ram_060C3D08[];
void draw_060B0A7E(void);
void draw_060B0AAC(void);
void draw_060B0AF4(void);
void draw_060B0B22(void);
void draw_060B0B68(void);
void draw_060B0B96(void);
void draw_060B0BDC(void);
void draw_060B0C0A(void);
void draw_060B0C50(void);
void swing_060B0C7E(Part *t);
void swing_060B0EDA(Part *t);
void swing_060B10DE(Part *t);
void swing_060B1352(Part *t);
void shoot_060B159C(Part *t);
void shoot_060B166C(Part *t);
#pragma inline(part_can_hit)
static void part_can_hit(Body *b, int how, int power, long *from)
{
    b->place.c = how;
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
void step_060AECE0(Part *t);
void step_060AF0B0(Part *t);
void step_060AF2D4(Part *t);
void step_060AF524(Part *t);
void step_060AF79C(Part *t);
void step_060AFB94(Part *t);
void step_060AFF80(Part *t);
void step_060B0394(Part *t);
#define DEPTH (*(long *)((char *)top_matrix + 44))
#define TOUCHES(list) \
        for (n = 0; n < COUNT; n++) { \
            transform_0601F2BC(list[n].at, seen, m); \
            part_can_hit(t->parts[n].body[0], 5, 0, 0); \
            t->parts[n].body[0]->is_hit = 0; \
            t->parts[n].body[0]->tests = 1; \
            if (1) set_sphere(t->parts[n].body[0], seen, list[n].size); \
        } \
        transform_0601F224(seen, t->seen, ram_0607FD10); \
        add_target(t, t->seen, &t->flags, 0, seen);

#define SINE(a) ((Sines *)0x200000)->sine[(a) & 4095]
#define COSINE(a) ((Sines *)0x200000)->cosine[(a) & 4095]
#define IS_OFF(c) ((c)[0] < -512 || (c)[0] > 512 || (c)[1] < -512 || (c)[1] > 512)

int find_corners_060AE5C4(long *m, long *at, short *size, short (*out)[2]);
typedef struct { TASK Task *parent; Start *start; long at[3], until; } Rows;
typedef struct { long by[3]; } Spot;
typedef struct { short unknown_00[2], size[2]; unsigned short picture; } Sign;
extern Spot ram_060C33B8[11], ram_060C343C[27], ram_060C3580[14], ram_060C3628[55];
extern Sign ram_060C38BC[11], ram_060C392A[27], ram_060C3A38[14], ram_060C3AC4[55];
/* a row of them: the further off it is the darker they are */
#define FIRST_ROW(spots, signs, many, further, deep) { \
    short colour; \
    Sign *s; \
\
    seen[2] = ram_0607FB70[2] - t->at[2] + further; \
    if (seen[2] < 0) seen[2] = -seen[2]; \
    if (seen[2] > 0x3e800) colour = 0x300; \
    else if (seen[2] > 0x32000) colour = 0x200; \
    else if (seen[2] > 0x25800) colour = 0x100; \
    else colour = 0; \
    for (i = many - 1, s = &signs[many - 1]; i > -1; s--, i--) { \
        at[0] = t->at[0] + spots[i].by[0]; \
        at[1] = t->at[1] + spots[i].by[1]; \
        at[2] = t->at[2] + spots[i].by[2]; \
        if (find_corners_060AE5C4(m, at, signs[i].size, corner)) { \
            Drawn *d = &drawn; \
            Command *c = d->command++; \
            Picture *p; \
            short *v = corner[0]; \
\
            c->control = 0x1002; \
            c->mode = 0xa0; \
            p = &pictures[s->picture]; \
            c->address = p->address; \
            c->size = p->size; \
            c->colour = colour; \
            c->xa = v[0]; \
            c->ya = -v[1]; \
            c->xb = v[2]; \
            c->yb = -v[3]; \
            c->xc = v[4]; \
            c->yc = -v[5]; \
            c->xd = v[6]; \
            c->yd = -v[7]; \
            d->last = ((long)c - COMMANDS) >> 3; \
            d->commands++; \
            { \
                Entry *e = d->next; \
\
                e->depth = (seen[2] + deep) >> 4; \
                e->first = d->last; \
                e->last = d->last; \
                d->next++; \
                d->count++; \
            } \
        } \
    } \
}

#define ROW(spots, signs, many, further, deep) { \
    short colour; \
\
    seen[2] = ram_0607FB70[2] - t->at[2] + further; \
    if (seen[2] < 0) seen[2] = -seen[2]; \
    if (seen[2] > 0x25800) colour = 0x300; \
    else if (seen[2] > 0x19000) colour = 0x200; \
    else if (seen[2] > 0x12c00) colour = 0x100; \
    else colour = 0; \
    for (i = many - 1; i > -1; i--) { \
        at[0] = t->at[0] + spots[i].by[0]; \
        at[1] = t->at[1] + spots[i].by[1]; \
        at[2] = t->at[2] + spots[i].by[2]; \
        if (find_corners_060AE5C4(m, at, signs[i].size, corner)) { \
            Drawn *d = &drawn; \
            Command *c = d->command++; \
            Picture *p; \
            short *v = corner[0]; \
\
            c->control = 0x1002; \
            c->mode = 0xa0; \
            p = &pictures[signs[i].picture]; \
            c->address = p->address; \
            c->size = p->size; \
            c->colour = colour; \
            c->xa = v[0]; \
            c->ya = -v[1]; \
            c->xb = v[2]; \
            c->yb = -v[3]; \
            c->xc = v[4]; \
            c->yc = -v[5]; \
            c->xd = v[6]; \
            c->yd = -v[7]; \
            d->last = ((long)c - COMMANDS) >> 3; \
            d->commands++; \
            { \
                Entry *e = d->next; \
\
                e->depth = (seen[2] + deep) >> 4; \
                e->first = d->last; \
                e->last = d->last; \
                d->next++; \
                d->count++; \
            } \
        } \
    } \
}

typedef struct { long at[3], until; } LongStart;
extern Spot ram_060C2A84[11], ram_060C2B08[27], ram_060C2C4C[14], ram_060C2CF4[55];
extern Sign ram_060C2F88[11], ram_060C2FF6[27], ram_060C3104[14], ram_060C3190[55];
void step_060AD5C0(Rows *t)
{
    long *m = top_matrix;
    LongStart *start = (LongStart *)t->start;
    int i;
    long unused[17], at[3], seen[3];
    short corner[4][2];

    switch (t->step) {
    case 0:
        t->at[0] = start->at[0] + ram_0607CF48.at[0];
        t->at[1] = start->at[1];
        t->at[2] = start->at[2] + ram_0607CF48.at[2];
        t->until = start->until + ram_0607CF48.at[2];
        t->step++;
    case 1:
        if (ram_0607CF48.at[2] < t->until) t->routine = 0;
        at[0] = -0x20000;
        at[1] = 0;
        at[2] = t->at[2] + -0x20000;
        if (!transform_near(at, seen, m)) {
            at[0] = 0x20000;
            at[2] = t->at[2] + -0x20000;
            if (!transform_near(at, seen, m)) {
                at[2] = t->at[2];
                if (!transform_near(at, seen, m)) {
                    at[0] = -0x20000;
                    if (!transform_near(at, seen, m)) return;
                }
            }
        }
        FIRST_ROW(ram_060C2A84, ram_060C2F88, 11, 0x1c000, 0x1f400)
        ROW(ram_060C2B08, ram_060C2FF6, 27, 0x14800, 0x1f400)
        ROW(ram_060C2C4C, ram_060C3104, 14, 0xc000, 0x1f400)
        ROW(ram_060C2CF4, ram_060C3190, 55, 0x4000, 0x1f400)
        break;
    }
}

void step_060ADDCA(Rows *t)
{
    long *m = top_matrix;
    Start *start = t->start;
    int i;
    long unused[17], at[3], seen[3];
    short corner[4][2];

    switch (t->step) {
    case 0:
        COPY(t->at, start->at)
        t->until = start->until;
        t->step++;
    case 1:
        if (ram_0607CF48.number == t->until) t->routine = 0;
        at[0] = -0x20000;
        at[1] = 0;
        at[2] = t->at[2] + -0x20000;
        if (!transform_near(at, seen, m)) {
            at[0] = 0x20000;
            at[2] = t->at[2] + -0x20000;
            if (!transform_near(at, seen, m)) {
                at[2] = t->at[2];
                if (!transform_near(at, seen, m)) {
                    at[0] = -0x20000;
                    if (!transform_near(at, seen, m)) return;
                }
            }
        }
        FIRST_ROW(ram_060C33B8, ram_060C38BC, 11, 0x1c000, 0x6400)
        ROW(ram_060C343C, ram_060C392A, 27, 0x14800, 0x6400)
        ROW(ram_060C3580, ram_060C3A38, 14, 0xc000, 0x6400)
        ROW(ram_060C3628, ram_060C3AC4, 55, 0x4000, 0x6400)
        break;
    }
}

/* where the four corners of something that stands upright are on the screen; no if one is too far off it */
int find_corners_060AE5C4(long *m, long *at, short *size, short (*out)[2])
{
    long seen[3];
    short middle[2], far[2];
    short a;

    if (!transform_near(at, seen, m)) return 0;
    project(seen, middle);
    seen[0] = size[0];
    seen[1] = size[1];
    project(seen, far);
    a = -ram_0607FB5C;
    out[0][0] = middle[0] - (far[0] * COSINE(a) >> 17) - (far[1] * SINE(a) >> 16);
    out[0][1] = middle[1] - (far[0] * SINE(a) >> 17) + (far[1] * COSINE(a) >> 16);
    if (IS_OFF(out[0])) return 0;
    out[1][0] = middle[0] + (far[0] * COSINE(a) >> 17) - (far[1] * SINE(a) >> 16);
    out[1][1] = middle[1] + (far[0] * SINE(a) >> 17) + (far[1] * COSINE(a) >> 16);
    if (IS_OFF(out[1])) return 0;
    out[2][0] = middle[0] + (far[0] * COSINE(a) >> 17);
    out[2][1] = middle[1] + (far[0] * SINE(a) >> 17);
    if (IS_OFF(out[2])) return 0;
    out[3][0] = middle[0] - (far[0] * COSINE(a) >> 17);
    out[3][1] = middle[1] - (far[0] * SINE(a) >> 17);
    if (IS_OFF(out[3])) return 0;
    return 1;
}

#define CHILD(n, step_, first) \
        t->part##n = (Part *)add_task(t, step_); \
        t->part##n->parts = (HungPart *)&t->parts[first];
#define PLACE() \
        push_matrix(); \
        translate_top(f->at); \
        rotate_top_y(2048);

/* the whole: it makes its parts, goes its way, and when it is beaten falls into the sea */
void step_060AE87C(Large *t)
{
    Flight *f = (Flight *)((char *)t + 24);
    Start *start = t->start;
    Smoke *p;
    int i;

    switch (t->step) {
    case 0:
        ram_06082940->shown++;
        COPY(f->at, start->at)
        t->flags = 0;
        t->body = new_body();
        t->body->place.group = 2;
        add_child(0, t->body);
        new_bodies(20, t->parts);
        for (i = 0; i < 20; i++) add_child(t->body, t->parts[i]);
        CHILD(0, step_060AECE0, 0)
        CHILD(1, step_060AF0B0, 2)
        CHILD(2, step_060AF2D4, 4)
        CHILD(3, step_060AF524, 6)
        CHILD(4, step_060AF79C, 8)
        CHILD(5, step_060AFB94, 11)
        CHILD(6, step_060AFF80, 14)
        CHILD(7, step_060B0394, 17)
        t->life = 300;
        t->step++;
    case 1: {
        long seen[3];
        long *m;

        if (ram_0607CF48.number == start->until) {
            t->step = 3;
            break;
        }
        if (t->body->is_hit) t->is_open = 1;
        else t->is_open = 0;
        go_060B07A4(t);
        show_on_radar(f->at, 375);
        PLACE()
        m = *top_matrix;
        transform_0601F2BC(ram_060C3CEC, seen, m);
        add_to_layer(t->body, seen);
        part_can_hit(t->body, 5, 0, 0);
        t->body->is_hit = 0;
        t->body->tests = 1;
        set_sphere(t->body, seen, ram_060C3CF8[0]);
        copy_matrix(m, t->matrix);
        pop_matrix();
        if (t->part1->flags || t->part2->flags || t->part3->flags) {
            t->part6->is_there = 1;
            t->part7->is_there = 1;
        }
        break;
    }
    case 2:
        if (f->at[1] < 0) {
            p = (Smoke *)add_task(t, step_0609C3D6);
            p->at[0] = f->at[0];
            p->at[1] = 0;
            p->at[2] = f->at[2];
            PLAY(20, 127)
            t->step++;
        }
        f->speed[1] -= 6;
        ADD(f->at, f->speed)
        if (++t->wait >= 6) {
            p = (Smoke *)add_task(t, step_0609C00E);
            p->at[0] = f->at[0];
            p->at[1] = f->at[1];
            p->at[2] = f->at[2];
            t->wait = 0;
        }
        PLACE()
        copy_matrix(*top_matrix, t->matrix);
        pop_matrix();
        break;
    case 3:
        free_body(t->body);
        free_bodies_of(20, t->parts);
        t->routine = 0;
        t->part0->routine = 0;
        t->part1->routine = 0;
        t->part2->routine = 0;
        t->part3->routine = 0;
        t->part4->routine = 0;
        t->part5->routine = 0;
        t->part6->routine = 0;
        t->part7->routine = 0;
        break;
    }
}

#define HURTS \
        if (t->parent->is_open == 1) { \
            for (n = 0; n < COUNT; n++) { \
                if (t->parts[n].body[0]->is_hit) { \
                    long *to; \
                    Flash *f; \
 \
                    switch (t->parts[n].body[0]->hit.c) { \
                    case 0: \
                        t->parent->life -= 6; \
                        break; \
                    case 6: \
                        t->parent->life -= 12; \
                        break; \
                    } \
                    to = t->parts[n].body[0]->touched; \
                    f = (Flash *)add_task(t, step_0601D070); \
                    f->to[0] = to[0]; \
                    f->to[1] = to[1]; \
                    f->to[2] = to[2]; \
                    PLAY(18, 127) \
                } \
            } \
        }
#define GO_BY(way) \
        translate_top_x(((long *)way)[t->phase]); \
        translate_top_y(((long *)(way + 320))[t->phase]); \
        translate_top_z(((long *)(way + 640))[t->phase]); \
        rotate_top_z(((short *)(way + 1280))[t->phase]); \
        rotate_top_y(((short *)(way + 1120))[t->phase]); \
        rotate_top_x(((short *)(way + 960))[t->phase]);
#define SMOKES(from) \
            Smoke *p = (Smoke *)add_task(t, step_0609BE30); \
 \
            p->at[0] = from[0]; \
            p->at[1] = from[1]; \
            p->at[2] = from[2]; \
            p->speed[0] = t->parent->speed[0]; \
            p->speed[1] = t->parent->speed[1]; \
            p->speed[2] = t->parent->speed[2];

#define COUNT 2
/* its body: when the last of its life is gone, all of it is */
void step_060AECE0(Part *t)
{
    long seen[3], at[3];
    long *m;
    int n;

    switch (t->step) {
    case 0:
        COPY(t->at, ram_060C3CFC)
        t->step++;
    case 1:
        HURTS
        push_this_matrix(t->parent->matrix);
        translate_top(t->at);
        m = *top_matrix;
        draw_060B0A7E();
        TOUCHES(ram_060C3D08)
        if (t->parent->life <= 0) {
            {
                Matrix *top = top_matrix;

                seen[0] = (*top)[9];
                seen[1] = (*top)[10];
                seen[2] = (*top)[11];
            }
            transform_0601F224(seen, at, ram_0607FD10);
            {
            SMOKES(at)
            }
            t->parent->step = 2;
            ram_06082940->gone++;
            t->phase = 0;
            t->parent->part1->flags |= 2;
            t->parent->part2->flags |= 2;
            t->parent->part3->flags |= 2;
            t->flags |= 2;
            t->step++;
        }
        pop_matrix();
        break;
    case 2:
        push_this_matrix(t->parent->matrix);
        GO_BY(0x2c5744)
        draw_060B0A7E();
        pop_matrix();
        if (t->phase < 79) t->phase++;
        break;
    }
}
#undef COUNT

/* a pair that goes along a way of its own, eighty pictures long, once the large one has come */
#define PAIR(start, list, way, draw) { \
    long seen[3]; \
    long *m; \
    int n; \
 \
    switch (t->step) { \
    case 0: \
        COPY(t->at, start) \
        t->step++; \
    case 1: \
        if (t->parent->is_open == 1 && (t->parts[0].body[0]->is_hit || t->parts[1].body[0]->is_hit)) PLAY(18, 127) \
        push_this_matrix(t->parent->matrix); \
        if (t->parent->step >= 2) { \
            GO_BY(way) \
            if (t->phase < 79) t->phase++; \
        } else translate_top(t->at); \
        m = *top_matrix; \
        draw(); \
        TOUCHES(list) \
        pop_matrix(); \
        break; \
    case 2: \
        break; \
    } }

#define COUNT 2
void step_060AF0B0(Part *t)
PAIR(ram_060C3D28, ram_060C3D34, 0x2c4664, draw_060B0AAC)

void step_060AF2D4(Part *t)
PAIR(ram_060C3D54, ram_060C3D60, 0x2c4c04, draw_060B0AF4)

void step_060AF524(Part *t)
PAIR(ram_060C3D80, ram_060C3D8C, 0x2c51a4, draw_060B0B22)

#undef COUNT
#define COUNT 3
#define SMOKE(from) { \
            SMOKES(from) \
            PLAY(19, 127) }

/* an arm or a gun: what hits it weakens the large one; it falls off, turning, when that is weak enough */
#define LIMB(start, turn_, move, draw, list, ACT, OFF, fall, spin, time, MORE) { \
    long seen[3]; \
    MORE \
    long at[3]; \
    long *m; \
    int n; \
 \
    switch (t->step) { \
    case 0: \
        COPY(t->at, start) \
        t->turn[2] = turn_; \
        t->step++; \
    case 1: \
        HURTS \
        move(t); \
        push_this_matrix(t->parent->matrix); \
        translate_top(t->at); \
        rotate_top_z(t->turn[2]); \
        m = *top_matrix; \
        draw(); \
        TOUCHES(list) \
        ACT \
        OFF \
        pop_matrix(); \
        break; \
    case 2: \
        push_this_matrix(t->parent->matrix); \
        t->speed[1] -= fall; \
        t->at[1] += t->speed[1]; \
        translate_top(t->at); \
        t->turn[2] += spin; \
        rotate_top_z(t->turn[2]); \
        t->turn[0] += 8; \
        rotate_top_x(t->turn[0]); \
        if (t->phase < time) t->phase++; \
        else { \
            Matrix *top = top_matrix; \
 \
            seen[0] = (*top)[9]; \
            seen[1] = (*top)[10]; \
            seen[2] = (*top)[11]; \
            transform_0601F224(seen, at, ram_0607FD10); \
            SMOKE(at) \
            t->step++; \
        } \
        draw(); \
        pop_matrix(); \
        break; \
    } }
#define ARM_OFF(strength, FIRST, THEN) \
        if (t->parent->life <= strength) { \
            SMOKE(t->seen) \
            FIRST \
            THEN \
            t->flags |= 2; \
        }
#define SHOOT(shoot) \
        if (ram_0607CF48.number >= 43) { \
            t->is_there = 1; \
            if (ram_0607CF48.number < 48) shoot(t); \
        }

void step_060AF79C(Part *t)
LIMB(ram_060C3DAC, -125, swing_060B0C7E, draw_060B0B68, ram_060C3DC4, , ARM_OFF(240, t->step++;, t->phase = 0;), 16, 28, 40, long unused[3];)

void step_060AFB94(Part *t)
LIMB(ram_060C3DF4, 0, swing_060B0EDA, draw_060B0B96, ram_060C3E0C, , ARM_OFF(180, t->phase = 0;, t->step++;), 16, 22, 40, long unused[3];)

void step_060AFF80(Part *t)
LIMB(ram_060C3E3C, -45, swing_060B10DE, draw_060B0BDC, ram_060C3E48, SHOOT(shoot_060B159C), ARM_OFF(120, t->phase = 0;, t->step++;), 19, -28, 30, long unused[3];)

void step_060B0394(Part *t)
LIMB(ram_060C3E78, 113, swing_060B1352, draw_060B0C0A, ram_060C3E90, SHOOT(shoot_060B166C), ARM_OFF(60, t->phase = 0;, t->step++;), 19, -22, 30,)

#define GOES \
        if ((t->left = t->left - 1) <= 0) t->phase = t->phase + 1; \
        ADD(f->at, f->speed) \
        break;

void go_060B07A4(Large *t)
{
    Flight *f = (Flight *)((char *)t + 24);

    switch (t->phase) {
    case 0:
        f->speed[0] = 0;
        f->speed[1] = 0;
        f->speed[2] = -2100;
        t->left = 73;
        t->phase = t->phase + 1;
    case 1:
        GOES
    case 2:
        f->speed[2] = -1750;
        t->left = 73;
        t->phase = t->phase + 1;
    case 3:
        GOES
    case 4:
        f->speed[2] = -933;
        t->left = 109;
        t->phase = t->phase + 1;
    case 5:
        GOES
    case 6:
        f->speed[0] = 195;
        f->speed[2] = -559;
        t->left = 182;
        t->phase = t->phase + 1;
    case 7:
        GOES
    case 8:
        f->speed[0] = 0;
        f->speed[1] = -559;
        f->speed[2] = -676;
        t->left = 36;
        t->phase = t->phase + 1;
    case 9:
        GOES
    case 10:
        f->speed[1] = 0;
        f->speed[2] = -676;
        t->left = 182;
        t->phase = t->phase + 1;
    case 11:
        GOES
    case 12:
        f->pace = 1555;
        f->way[0] = 0;
        f->way[1] = 1955;
        f->turn[0] = 0;
        f->turn[1] = 28;
        t->left = 146;
        t->phase = t->phase + 1;
    case 13: {
        long flat;

        f->way[0] += f->turn[0];
        f->way[1] += f->turn[1];
        f->speed[1] = fixed_mul(f->pace, SINE(f->way[0]));
        flat = fixed_mul(f->pace, COSINE(f->way[0]));
        f->speed[0] = fixed_mul(flat, SINE(f->way[1]));
        f->speed[2] = fixed_mul(flat, COSINE(f->way[1]));
        ADD(f->at, f->speed)
        f->at[1] += 367;
        f->at[2] += ram_0607FB7C[2];
        break;
    }
    }
}

#define DRAW_FAR(at) \
    Shape *s = (Shape *)at; \
 \
    if (is_in_view(s->width, s->depth)) share_06023408(s->far, shade_0609C96A(DEPTH));

void draw_060B0A7E(void)
{
    DRAW_FAR(0x2c10e4)
}

void draw_060B0AAC(void)
{
    DRAW_FAR(0x2c1110)
}

void draw_060B0AF4(void)
{
    DRAW_FAR(0x2c113c)
}

void draw_060B0B22(void)
{
    DRAW_FAR(0x2c1168)
}

void draw_060B0B68(void)
{
    DRAW_FAR(0x2c1194)
}

void draw_060B0B96(void)
{
    DRAW_FAR(0x2c11c0)
}

void draw_060B0BDC(void)
{
    DRAW_FAR(0x2c11ec)
}

void draw_060B0C0A(void)
{
    DRAW_FAR(0x2c1218)
}

void draw_060B0C50(void)
{
    DRAW_FAR(0x2c15f8)
}

#define NEXT t->phase++; t->left = TIME;
#define AGAIN t->phase = 1; t->left = TIME;
#define TURN(n, DO) \
        if (--t->left < 0) { DO } \
        t->turn[2] += n; \
        break;
#define REST(DO) \
        if (--t->left < 0) { \
            DO \
            PLAY(25, 127) \
        } \
        break;
#define REST_FIRST(DO) \
        if ((t->left = t->left - 1) < 0) { \
            DO \
            PLAY(25, 127) \
        } \
        break;
#define BEGINS t->is_shooting = 1; t->wait = WAIT; t->shots = 2;
#define ENDS t->is_shooting = 0;

#define TIME 21
void swing_060B0C7E(Part *t)
{
    switch (t->phase) {
    case 0:
        t->left = TIME;
        t->phase = t->phase + 1;
        PLAY(25, 127)
    case 1:
        TURN(9, NEXT)
    case 2:
        REST(NEXT)
    case 3:
        TURN(9, NEXT)
    case 4:
        REST(NEXT)
    case 5:
        TURN(-9, NEXT)
    case 6:
        REST(NEXT)
    case 7:
        TURN(-9, NEXT)
    case 8:
        REST(AGAIN)
    }
}
#undef TIME

#define TIME 20
void swing_060B0EDA(Part *t)
{
    switch (t->phase) {
    case 0:
        t->left = TIME;
        t->phase = t->phase + 1;
    case 1:
        REST_FIRST(NEXT)
    case 2:
        TURN(9, NEXT)
    case 3:
        REST(NEXT)
    case 4:
        TURN(-9, NEXT)
    case 5:
        REST(NEXT)
    case 6:
        TURN(-9, NEXT)
    case 7:
        REST(NEXT)
    case 8:
        TURN(9, AGAIN)
    }
}
#undef TIME

#define TIME 21
#define WAIT 7
void swing_060B10DE(Part *t)
{
    switch (t->phase) {
    case 0:
        t->left = TIME;
        ENDS
        t->phase = t->phase + 1;
        PLAY(25, 127)
    case 1:
        TURN(9, NEXT)
    case 2:
        REST(NEXT)
    case 3:
        TURN(-9, NEXT BEGINS)
    case 4:
        REST(NEXT)
    case 5:
        TURN(-9, NEXT)
    case 6:
        REST(NEXT)
    case 7:
        TURN(9, NEXT BEGINS)
    case 8:
        if (--t->left < 0) {
            int again;

            t->phase = again = 1;
            t->left = TIME;
            if (again) PLAY(25, 127)
        }
        break;
    }
}
#undef TIME
#undef WAIT

#define TIME 20
#define WAIT 5
void swing_060B1352(Part *t)
{
    switch (t->phase) {
    case 0:
        t->left = TIME;
        BEGINS
        t->phase = t->phase + 1;
    case 1:
        REST_FIRST(NEXT)
    case 2:
        TURN(9, NEXT ENDS)
    case 3:
        REST(NEXT)
    case 4:
        TURN(-9, NEXT BEGINS)
    case 5:
        REST(NEXT ENDS)
    case 6:
        TURN(-9, NEXT)
    case 7:
        REST(NEXT)
    case 8:
        TURN(9, AGAIN BEGINS)
    }
}
#undef TIME
#undef WAIT

void shoot_060B159C(Part *t)
{
    long seen[3], at[3];
    long *m = *top_matrix;
    Shot *s;

    if (t->is_there && t->is_shooting && (t->wait = t->wait - 1) <= 0) {
        transform_0601F2BC(ram_060C3EC0, seen, m);
        transform_0601F224(seen, at, ram_0607FD10);
        s = (Shot *)add_task(t, step_0601CAFC);
        s->pace = 512;
        s->at[0] = at[0];
        s->at[1] = at[1];
        s->at[2] = at[2];
        if (1) PLAY(17, 127)
        if ((t->shots = t->shots - 1) > 0) t->wait = 10;
        else t->is_shooting = 0;
    }
}

void shoot_060B166C(Part *t)
{
    long seen[3], at[3];
    long *m = *top_matrix;
    Shot *s;

    if (t->is_there && t->is_shooting && (t->wait = t->wait - 1) <= 0) {
        transform_0601F2BC(ram_060C3ECC, seen, m);
        transform_0601F224(seen, at, ram_0607FD10);
        s = (Shot *)add_task(t, step_0601CAFC);
        s->pace = 512;
        s->at[0] = at[0];
        s->at[1] = at[1];
        s->at[2] = at[2];
        if (1) PLAY(17, 127)
        if ((t->shots = t->shots - 1) > 0) t->wait = 10;
        else t->is_shooting = 0;
    }
}
