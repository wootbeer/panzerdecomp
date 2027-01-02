/* 0609D824: one to three foes that stand together, what each does as it is passed, and the balls that they throw */
#include "collide.h"
#include "task.h"
#define share_06023208 unknown_06023208     /* here the shade that they return is used */
#define share_06023388 unknown_06023388
#include "enemy.h"
#undef share_06023208
#undef share_06023388
struct Guard;
typedef struct { long wait; void (*act)(struct Guard *t); long *does; } Post;
typedef struct Guard {
    TASK
    Task *parent;
    Post *post;                         /* 14 */
    long wait, which, unknown_20;       /* 18 */
    long leg, left, unknown_2c;         /* 24 */
    long at[3];                         /* 30 */
    short angle[3], unknown_42;         /* 3C */
    long unknown_44[4];
    Body body;                          /* 54 */
    short flags, life[1];               /* D4 */
} Guard;
typedef struct { long at[3]; short angle[3], until; Post **posts; } Stand;
typedef struct {
    TASK
    Task *parent;
    Stand *stand;                       /* 14 */
    long count;                         /* 18 */
    Guard *guards[4];                   /* 1C */
    long flags[4];                      /* 2C */
} Guards;
typedef struct { char unknown_00[24]; long depth, width; void *shape; } Model;
typedef struct { char a[26], b[26]; } Two;
typedef struct { char a[26], b[26], c[26], d[26], e[26], f[26]; } Six;
typedef struct { short xa, ya, width, height; unsigned short picture; } Shape;
typedef struct { TASK Task *parent; long at[3]; } Puff;
typedef struct { TASK Task *parent; void *shape; long unknown_18, at[3], speed[3]; } Shot;
typedef struct { long at[3], speed[3]; } Flight;
typedef struct {
    TASK
    Task *parent;
    long unknown_14;
    Flight flight;                      /* 18 */
    long unknown_30[8];
    Body body;                          /* 50 */
    long left, kind, now;               /* D0 */
} Ball;
typedef struct {
    TASK
    Task *parent;
    long unknown_14;
    Body body;                          /* 18 */
    long at[3], unknown_a4, kind, colour, now[1];  /* 98 */
} Trail;
extern Model *ram_060BC02C[3], *ram_060BC038[3], *ram_060BC044[3];
extern Shape ram_060BC050[12], ram_060BC0C8[16], ram_060BC168[8], ram_060BC1B8[8], ram_060BC208[8];
extern long *ram_060BC458[];
int is_in_view(long width, long depth);
int share_06023388(void *shape);
int share_06023208(void *shape);
void draw_or_wait(void *what, int shade);
void draw_0601D788(Shape *s, unsigned short control, unsigned short mode, unsigned short colour, int shades);
void draw_0601D34A(long *place, Shape *s, int control, int mode, int colour, int shades);
void step_0601B678(Task *t);
void break_0601B748(Task *t);
void step_0601B890(Task *t);
void step_0609DB68(Guard *t);
void draw_0609DCD6(Guard *t);
void draw_0609DDBE(Guards *t);
void draw_0609DE90(Guards *t);
void draw_0609DF3A(Guards *t);
void step_0609E49E(Ball *t);
void step_0609E6A4(Trail *t);

typedef struct { long sine[1024], cosine[4096]; } SineTable;
#define SINE(a) ((SineTable *)0x200000)->sine[(a) & 0xfff]
#define COSINE(a) ((SineTable *)0x200000)->cosine[(a) & 0xfff]
#define WHERE(to) \
    { \
        Matrix *m = top_matrix; \
 \
        to[0] = (*m)[9]; \
        to[1] = (*m)[10]; \
        to[2] = (*m)[11]; \
    }

/* one of them in the middle, or so far to the side */
#define IN_THE_MIDDLE(k, up) \
    t->guards[k]->at[0] = s->at[0]; \
    t->guards[k]->at[1] = s->at[1] + up; \
    t->guards[k]->at[2] = s->at[2]; \
    t->guards[k]->angle[1] = s->angle[1] - 1024;
#define TO_THE_SIDE(k, far, up) \
    t->guards[k]->at[0] = s->at[0] + fixed_mul(far, COSINE(s->angle[1])); \
    t->guards[k]->at[1] = s->at[1] + up; \
    t->guards[k]->at[2] = s->at[2] - fixed_mul(far, SINE(s->angle[1])); \
    t->guards[k]->angle[1] = s->angle[1] - 1024;

void step_0609D824(Guards *t)
{
    Stand *s = t->stand;
    int i;

    switch (t->step) {
    case 0:
        for (i = 0; s->posts[i]; i++) {
            t->guards[i] = (Guard *)add_task(t, step_0609DB68);
            t->guards[i]->post = s->posts[i];
            t->guards[i]->which = i;
        }
        t->count = i;
        switch (t->count) {
        case 1:
            IN_THE_MIDDLE(0, 0xf00)
            break;
        case 2:
            TO_THE_SIDE(0, -3200, 0x1900)
            TO_THE_SIDE(1, 3200, 0x1900)
            break;
        case 3:
            TO_THE_SIDE(0, -6400, 0x2300)
            IN_THE_MIDDLE(1, 0x2300)
            TO_THE_SIDE(2, 6400, 0x2300)
            break;
        }
        t->step++;
    case 1:
        if (ram_0607CF48.number == s->until) {
            t->routine = 0;
            break;
        }
        for (i = 0; i < t->count; i++) {
            if (t->flags[i] & 2) continue;
            if (t->guards[i]->routine == 0) t->flags[i] |= 2;
        }
        push_matrix();
        translate_top(s->at);
        rotate_top_y(s->angle[1]);
        switch (t->count) {
        case 1:
            draw_0609DDBE(t);
            break;
        case 2:
            draw_0609DE90(t);
            break;
        case 3:
            draw_0609DF3A(t);
            break;
        }
        pop_matrix();
    }
}

void step_0609DB68(Guard *t)
{
    Post *from = t->post;

    switch (t->step) {
    case 0:
        ram_06082940[0].shown++;
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->life[0] = 30;
        t->wait = from->wait;
        t->step++;
    case 1:
        if (!t->parent->routine) {
            t->routine = 0;
            return;
        }
        if (t->body.is_hit) {
            Puff *p = (Puff *)add_task(t, step_0601B678);

            p->at[0] = t->at[0];
            p->at[1] = t->at[1];
            p->at[2] = t->at[2];
            switch (t->body.hit.c) {
            case 0:
                t->life[0] -= 6;
                break;
            case 6:
                t->life[0] -= 30;
                break;
            }
            if (t->life[0] <= 0) {
                ram_06082940[0].gone++;
                p = (Puff *)add_task(t, break_0601B748);
                p->at[0] = t->at[0];
                p->at[1] = t->at[1];
                p->at[2] = t->at[2];
                PLAY(19, 127)
                t->routine = 0;
                break;
            }
        }
        push_matrix();
        translate_top(t->at);
        rotate_top_y(t->angle[1]);
        draw_0609DCD6(t);
        pop_matrix();
        if (from->act) from->act(t);
        show_on_radar(t->at, 0x176);
    }
}

void draw_0609DCD6(Guard *t)
{
    long at[3];
    int i;

    WHERE(at)
    for (i = 0; at[2] > ((long *)0x29f7c4)[i]; i++) ;
    add_to_layer(&t->body, at);
    HARMS(&t->body, 4, 0, (long *)0)
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_sphere(&t->body, at, 0xf00);
    if (--t->wait <= 0) add_target(t, t->at, &t->flags, 0, at);
    if (is_in_view(ram_060BC02C[0]->width, ram_060BC02C[0]->depth)) share_06023388(ram_060BC02C[i]->shape);
}

/* what they stand on, by how many there are; where one is gone it is broken */
void draw_0609DDBE(Guards *t)
{
    long at[3];
    int i;
    int shade;

    WHERE(at)
    for (i = 0; at[2] > ((long *)0x29f7c4)[i]; i++) ;
    if (is_in_view(ram_060BC038[0]->width, ram_060BC038[0]->depth)) {
        shade = share_06023388(ram_060BC038[i]->shape);
        if (t->flags[0] & 2) {
            draw_or_wait((*(Two (*)[3])0x29ddbc)[i].a, shade);
            draw_or_wait((*(Two (*)[3])0x29ddbc)[i].b, shade);
        } else {
            draw_or_wait((*(Two (*)[3])0x29dd20)[i].a, shade);
            draw_or_wait((*(Two (*)[3])0x29dd20)[i].b, shade);
        }
    }
}

void draw_0609DE90(Guards *t)
{
    long unused[3];
    int shade;

    if (is_in_view(((Model *)0x29e11c)->width, ((Model *)0x29e11c)->depth)) {
        shade = share_06023208(((Model *)0x29e11c)->shape);
        if (t->flags[0] & 2) {
            draw_or_wait(((Six *)0x29e208)->a, shade);
            draw_or_wait(((Six *)0x29e208)->b, shade);
        } else {
            draw_or_wait(((Six *)0x29e1a0)->a, shade);
            draw_or_wait(((Six *)0x29e1a0)->b, shade);
        }
        if (t->flags[1] & 2) {
            draw_or_wait(((Six *)0x29e208)->c, shade);
            draw_or_wait(((Six *)0x29e208)->d, shade);
        } else {
            draw_or_wait(((Six *)0x29e1a0)->c, shade);
            draw_or_wait(((Six *)0x29e1a0)->d, shade);
        }
    }
}

void draw_0609DF3A(Guards *t)
{
    long at[3];
    int i;
    int shade;

    WHERE(at)
    for (i = 0; at[2] > ((long *)0x29f7c4)[i]; i++) ;
    if (is_in_view(ram_060BC044[0]->width, ram_060BC044[0]->depth)) {
        shade = share_06023388(ram_060BC044[i]->shape);
        if (t->flags[0] & 2) {
            draw_or_wait((*(Six (*)[3])0x29f5c0)[i].a, shade);
            draw_or_wait((*(Six (*)[3])0x29f5c0)[i].f, shade);
        } else {
            draw_or_wait((*(Six (*)[3])0x29f3ec)[i].a, shade);
            draw_or_wait((*(Six (*)[3])0x29f3ec)[i].f, shade);
        }
        if (t->flags[1] & 2) {
            draw_or_wait((*(Six (*)[3])0x29f5c0)[i].b, shade);
            draw_or_wait((*(Six (*)[3])0x29f5c0)[i].e, shade);
        } else {
            draw_or_wait((*(Six (*)[3])0x29f3ec)[i].b, shade);
            draw_or_wait((*(Six (*)[3])0x29f3ec)[i].e, shade);
        }
        if (t->flags[2] & 2) {
            draw_or_wait((*(Six (*)[3])0x29f5c0)[i].c, shade);
            draw_or_wait((*(Six (*)[3])0x29f5c0)[i].d, shade);
        } else {
            draw_or_wait((*(Six (*)[3])0x29f3ec)[i].c, shade);
            draw_or_wait((*(Six (*)[3])0x29f3ec)[i].d, shade);
        }
    }
}

/* what one does: it waits until the dragon is near, then throws, and turns, until the dragon is past */
#define THROW(type, routine, fast, time) \
    type *p = (type *)add_task(t, routine); \
 \
    p->AT[0] = t->at[0]; \
    p->AT[1] = t->at[1] + 1203; \
    p->AT[2] = t->at[2]; \
    p->SPEED[0] = fixed_mul(fast, COSINE(t->angle[1])); \
    p->SPEED[1] = (ram_0607FB70[1] - t->at[1] - 1203) / time; \
    p->SPEED[2] = -fixed_mul(fast, SINE(t->angle[1]));

#define AT at
#define SPEED speed
void act_0609E09A(Guard *t)
{
    long *does = t->post->does;

    switch (t->leg) {
    case 0:
        if (ram_0607FB70[2] - t->at[2] < does[0]) t->leg++;
        break;
    case 1:
        if (ram_0607FB70[2] - t->at[2] < does[1]) t->leg++;
        if (--t->left < 0) {
            THROW(Shot, step_0601B890, does[2], 30)
            p->shape = (void *)0x29f794;
            PLAY(17, 127)
            t->left = does[3];
        }
        t->angle[1] += does[4];
        break;
    case 2:
        break;
    }
}
#undef AT
#undef SPEED

/* the same by the place on the way, and twice; it throws balls */
#define AT flight.at
#define SPEED flight.speed
#define THROW_BALLS(until, fast, wait, turn, time) \
        if (w->number >= does[until]) t->leg++; \
        if (--t->left < 0) { \
            THROW(Ball, step_0609E49E, does[fast], time) \
            p->kind = (ram_0607FB70[2] & 0x300) >> 8; \
            PLAY(17, 127) \
            t->left = does[wait]; \
        } \
        t->angle[1] += does[turn]; \
        break;
void act_0609E1D4(Guard *t)
{
    long *does = t->post->does;
    Way *w = &ram_0607CF48;

    switch (t->leg) {
    case 0:
        if (w->number >= does[0]) {
            t->left = does[1];
            t->leg++;
        }
        break;
    case 1:
        if (--t->left < 0) t->leg++;
        break;
    case 2:
        THROW_BALLS(2, 3, 4, 5, 46)
    case 3:
        if (w->number >= does[6]) {
            t->left = does[7];
            t->leg++;
        }
        break;
    case 4:
        if (--t->left < 0) t->leg++;
        break;
    case 5:
        THROW_BALLS(8, 9, 10, 11, 50)
    case 6:
        break;
    }
}

void step_0609E49E(Ball *t)
{
    Flight *f = &t->flight;
    long at[3];

    switch (t->step) {
    case 0:
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->left = 80;
        t->step++;
    case 1:
        if (t->left-- <= 0) {
            t->routine = 0;
            break;
        }
        if (t->body.is_hit) {
            t->now = 0;
            t->step++;
        }
        if (!(t->left & 1)) {
            Trail *p = (Trail *)add_task(t, step_0609E6A4);

            p->at[0] = f->at[0];
            p->at[1] = f->at[1];
            p->at[2] = f->at[2];
            p->kind = t->kind;
            p->colour = (ram_0607FB70[0] & 0x300) >> 8;
        }
        f->at[0] += f->speed[0];
        f->at[1] += f->speed[1];
        f->at[2] += f->speed[2];
        push_matrix();
        translate_top(f->at);
        WHERE(at)
        add_to_layer(&t->body, at);
        HARMS(&t->body, 1, 20, (long *)0)
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_sphere(&t->body, at, 563);
        draw_0601D788(&ram_060BC050[t->now], 4096, 136, 0xf41c, 0);
        pop_matrix();
        if (++t->now >= 12UL) t->now = 0;
        break;
    case 2:
        push_matrix();
        translate_top(f->at);
        draw_0601D788(&ram_060BC0C8[t->now], 4096, 128, 0x6b0, 0);
        pop_matrix();
        if (++t->now >= 16UL) t->routine = 0;
        break;
    }
}

void step_0609E6A4(Trail *t)
{
    long at[3];
    Shape *s;
    int n;

    switch (t->step) {
    case 0:
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->step++;
    case 1:
        n = ram_060BC458[t->kind][t->now[0]++];
        if (n == -1) {
            t->routine = 0;
            break;
        }
        switch (t->colour) {
        case 0:
            s = &ram_060BC168[n];
            break;
        case 1:
            s = &ram_060BC1B8[n];
            break;
        case 2:
            s = &ram_060BC1B8[n];
            break;
        case 3:
            s = &ram_060BC208[n];
            break;
        }
        push_matrix();
        translate_top(t->at);
        WHERE(at)
        if (n < 5) {
            add_to_layer(&t->body, at);
            HARMS(&t->body, 1, 10, (long *)0)
            t->body.is_hit = 0;
            t->body.tests = 1;
            set_sphere(&t->body, at, 512);
        }
        draw_0601D34A(at, s, 4096, 136, 0xf420, 0);
        pop_matrix();
        break;
    }
}
