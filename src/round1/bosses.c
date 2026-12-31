/* Routines of the first episode's boss: the seven stages of the fight, and small ones that belong to them. */
#include "collide.h"
#include "task.h"
#include "drawing.h"
#define TASK \
    TaskRoutine routine; \
    Task *next; \
    void *memory; \
    char is_over, step, unknown_0e[2];
typedef struct { short what; char side, volume; } Sound;
extern Sound sounds[32];        /* waiting to be played; what -1: no more */
extern short last_sound, first_sound;
#define PLAY(n, loud) { \
    Sound *s = &sounds[last_sound++]; \
    s->what = n; \
    s->side = 0; \
    s->volume = loud; \
    sounds[last_sound].what = -1; \
}
typedef long Matrix[12];
extern Matrix *top_matrix;
typedef struct { short xa, ya, width, height; unsigned short picture; } Shape;
typedef struct { char unknown_00[20]; long at[3]; char unknown_20[24]; long speed; } Way;  /* 38 */
extern Way ram_0607CF48;
extern Shape ram_060B7EA0[];
typedef struct { TASK Task *parent; long at[3]; } Puff;
typedef struct { char unknown_00[28]; long at[3]; short unknown_28[3]; } Ridden;
typedef struct {
    TASK
    Ridden *parent;
    long unknown_14, at[3], by[3];      /* 18, 24 */
    char unknown_30[60];
    short state, wait;                  /* 6C */
} Arriving;
typedef struct { unsigned long is_there : 1, unknown_00 : 2, is_on : 1, is_down : 1, unknown_05 : 27; } Bits;
typedef struct {
    TASK
    Task *parent;
    char unknown_14[64];
    long life;                          /* 54 */
    char unknown_58[4];
    Bits a;                             /* 5C */
    char unknown_60[16];
    short state, wait;                  /* 70 */
    char unknown_74[52];
    Bits b;                             /* A8 */
    long unknown_ac, at[3];             /* B0 */
    short harm;                         /* BC */
} Falling;
typedef struct { long at[3], speed[3], unknown_18[4], pull[3]; } Motion;     /* 28 */
typedef struct {
    TASK
    Ridden *parent;
    long unknown_14;
    Motion motion;                      /* 18 */
    char unknown_4c[32];
    short state;                        /* 6C */
} Swaying;
typedef struct {                        /* a shot */
    TASK
    Task *parent;
    void *kind;                         /* 14 */
    char unknown_18[4];
    long at[3], by[3];                  /* 1C, 28 */
    char unknown_34[48];
    long speed;                         /* 64 */
} Shot;
typedef struct {
    TASK
    Task *parent;
    char unknown_14[92];
    short state, wait;                  /* 70 */
    char unknown_74[108];
    long at[3];                         /* E0 */
    short life;                         /* EC */
} Shooting;
typedef struct { long unknown_00, at[3]; short angle[3], unknown_16; long depth, width; void *shape; } Model;
typedef struct { unsigned long unknown_00 : 2, is_hit : 1, is_shown : 1, unknown_04 : 28; } Seen;
typedef struct { TASK Task *parent; char unknown_14[192]; Body *a, *b; } Parts;         /* D4, D8 */
typedef struct {                        /* two parts of one boss */
    TASK
    Parts *parent;
    char unknown_14[172];
    Seen a;                             /* C0 */
    long can_be_shot_a, place_a[3];     /* C4, C8 */
    short life_a, unknown_d6;           /* D4 */
    Seen b;                             /* D8 */
    long can_be_shot_b, place_b[3];     /* DC, E0 */
    short life_b, unknown_ee;           /* EC */
    char unknown_f0[28];
    short angle_a, angle_b;             /* 10C */
} Turrets;
typedef struct {
    TASK
    Task *parent;
    char unknown_14[76];
    Body body;                          /* 60 */
    long now;                           /* E0 */
} Mark;
typedef struct { unsigned long is_there : 1, unknown_01 : 1, is_hit : 1, is_shown : 1, unknown_04 : 28; long can_be_shot, at[3]; short life, unknown_16; } Piece;
typedef struct { char unknown_00[24]; long time; long at[3]; short angle[3]; } Carrier;
typedef struct {
    TASK
    Carrier *parent;
    char unknown_14[60];
    long score, total;                  /* 50 */
    long unknown_58;
    struct { unsigned long unknown_00 : 1, is_first : 1, unknown_02 : 2, is_down : 1, unknown_05 : 27; } now;  /* 5C */
    char unknown_60[12];
    short state, unknown_6e, wait, unknown_72;  /* 6C */
    long unknown_74;
    Piece a, b, c, d, e;                  /* 78 */
    char unknown_f0[36];
    long is_bare;                       /* 114 */
} Boss;
Task *add_task(void *parent, void *routine);
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *at);
void add_to_layer(Body *b, long *at);
void draw_0601D4E8(Shape *s, unsigned short control, unsigned short mode, unsigned short colour, Shades *shades);
void step_06090818(Task *t);
void step_0601B890(Task *t);
void translate_top_y(long y);
void translate_top_z(long z);
void rotate_top_y(int a);
void transform_0601F224(long *v, long *to, long *m);
void transform_0601F2BC(long *v, long *to, Matrix *m);
int is_in_view(long width, long depth);
int share_06023208(void *shape);
int share_06023408(void *shape, unsigned short colour);
void add_target(void *t, long *at, long *can_be_shot, void *unused, long *seen);
extern long ram_0607FD10[12];
extern char ram_060B3504[];
void add_06090D54(void *parent, long *from);
void step_06091EF8(Boss *t);
void step_0609231C(Boss *t);
void step_060928C0(Boss *t);
void step_06093096(Boss *t);
void step_06093452(Boss *t);
void step_06093B90(Boss *t);
void step_060944AA(Boss *t);
void step_06094734(Boss *t);
void step_06094BF0(Boss *t);
void step_06095290(Boss *t);
void step_06095480(Boss *t);
void step_06095854(Boss *t);
void step_06095C50(Boss *t);
void step_060961F4(Boss *t);
void step_06096902(Boss *t);
void step_06096DD4(Boss *t);
void step_06097500(Boss *t);
void step_060976D4(Boss *t);
void find_hits(Boss *t);
void draw_0609A594(Boss *t);
void draw_0609BB10(void);
void draw_0609BB40(int is_hit);
void rotate_top_zyx(short *angle);
extern long ram_06082938;
void step_060925BC(Shooting *t);
void step_06095F4C(Falling *t);

/* it comes in from above, and stops the one that carries it */
void step_06091CA8(Arriving *t)
{
    long *at = t->at;
    Way *w;

    switch (t->state) {
    case 0:
        t->wait = 73;
        at[0] = 0;
        at[1] = 0x9b00;
        at[2] = 0x4600;
        at[3] = 0;
        at[4] = -525;
        at[5] = 0;
        {
            short *q = &t->parent->unknown_28[1];

            *q = 0;
        }
        t->state++;
    case 1:
        if (--t->wait <= 0) ((Bits *)((char *)t + 92))->is_there = 1;
        at[0] += at[3];
        at[1] += at[4];
        at[2] += at[5];
        break;
    }
    w = &ram_0607CF48;
    t->parent->at[0] = at[0] + w->at[0];
    t->parent->at[1] = at[1] + w->at[1];
    t->parent->at[2] = at[2] + w->at[2];
}

/* the seven parts of the fight; each goes on for its own time, with its own pieces, and gives points for the time left */
void step_06091D48(Boss *t)
{
    switch (t->step) {
    case 0:
        t->state = 0;
        t->wait = 0;
        t->parent->time = 400;
        t->a.is_there = 1;
        t->b.is_there = 1;
        t->c.is_there = 0;
        t->d.is_there = 0;
        t->e.is_there = 1;
        t->a.is_shown = 0;
        t->b.is_shown = 1;
        t->c.is_shown = 1;
        t->d.is_shown = 0;
        t->e.is_shown = 1;
        t->step++;
    case 1:
        find_hits(t);
        step_06091EF8(t);
        step_0609231C(t);
        push_matrix();
        translate_top(t->parent->at);
        rotate_top_zyx(t->parent->angle);
        draw_0609A594(t);
        translate_top_y(-t->parent->at[1]);
        draw_0609BB10();
        translate_top_y(t->c.at[1] + 1024);
        translate_top_z(t->c.at[2] - t->parent->at[2] - 512);
        draw_0609BB40(0);
        pop_matrix();
        step_060925BC((Shooting *)t);
        if (t->now.is_down == 1) {
            t->total = t->score + t->parent->time * 3 + 5778;
            ram_06082938 = t->total;
            t->now.is_down = 0;
        }
        break;
    }
}

/* two shots, and then one after the other */
void step_060925BC(Shooting *t)
{
    Shot *s;

    if (t->life <= 0) return;
    {
        switch (t->state) {
        case 0:
            t->wait = 40;
            t->state = t->state + 1;
        case 1:
            if (--t->wait <= 0) {
                PLAY(23, 127)
                s = (Shot *)add_task(t, step_0601B890);
                s->kind = ram_060B3504;
                s->at[0] = t->at[0];
                s->at[1] = t->at[1];
                s->at[2] = t->at[2];
                s->speed = 384;
                t->wait = 16;
                t->state++;
            }
            break;
        case 2:
            if (--t->wait <= 0) {
                PLAY(23, 127)
                s = (Shot *)add_task(t, step_0601B890);
                s->kind = ram_060B3504;
                s->at[0] = t->at[0];
                s->at[1] = t->at[1];
                s->at[2] = t->at[2];
                s->speed = 384;
                t->wait = 80;
                t->state = 1;
            }
            break;
        case 3:;
        }
    }
}

void step_06092704(Boss *t)
{
    switch (t->step) {
    case 0:
        t->state = 0;
        t->wait = 0;
        t->a.is_there = 1;
        t->b.is_there = 1;
        t->c.is_there = 1;
        t->d.is_there = 1;
        t->e.is_there = 1;
        t->a.is_shown = 0;
        t->b.is_shown = 1;
        t->c.is_shown = 1;
        t->d.is_shown = 1;
        t->e.is_shown = 1;
        t->parent->time = 505;
        t->step++;
    case 1:
        find_hits(t);
        step_060928C0(t);
        step_06093096(t);
        push_matrix();
        translate_top(t->parent->at);
        rotate_top_zyx(t->parent->angle);
        draw_0609A594(t);
        translate_top_y(-t->parent->at[1]);
        draw_0609BB10();
        translate_top_y(t->c.at[1] + 1024);
        translate_top_z(t->c.at[2] - t->parent->at[2] - 512);
        draw_0609BB40(0);
        pop_matrix();
        step_06093452(t);
        t->parent->time--;
        if (t->now.is_down == 1) {
            t->total = t->score + t->parent->time * 3 + 4263;
            ram_06082938 = t->total;
            t->now.is_down = 0;
        }
        break;
    }
}

void step_060939C8(Boss *t)
{
    switch (t->step) {
    case 0:
        t->state = 0;
        t->wait = 0;
        t->a.is_there = 1;
        t->b.is_there = 1;
        t->c.is_there = 1;
        t->d.is_there = 1;
        t->e.is_there = 1;
        t->a.is_shown = 0;
        t->b.is_shown = 1;
        t->c.is_shown = 1;
        t->d.is_shown = 1;
        t->e.is_shown = 1;
        t->now.is_first = 0;
        t->parent->time = 237;
        t->step++;
    case 1:
        find_hits(t);
        step_06093B90(t);
        step_060944AA(t);
        push_matrix();
        translate_top(t->parent->at);
        rotate_top_zyx(t->parent->angle);
        draw_0609A594(t);
        translate_top_y(-t->parent->at[1]);
        draw_0609BB10();
        translate_top_y(t->c.at[1] + 1024);
        translate_top_z(t->c.at[2] - t->parent->at[2] - 512);
        draw_0609BB40(0);
        pop_matrix();
        step_06094734(t);
        t->parent->time--;
        if (t->now.is_down == 1) {
            t->total = t->score + t->parent->time * 3 + 3552;
            ram_06082938 = t->total;
            t->now.is_down = 0;
        }
        break;
    }
}

void step_06094A40(Boss *t)
{
    switch (t->step) {
    case 0:
        t->state = 0;
        t->wait = 0;
        t->parent->time = 360;
        t->a.is_there = 1;
        t->b.is_there = 1;
        t->c.is_there = 1;
        t->d.is_there = 1;
        t->e.is_there = 0;
        t->a.is_shown = 0;
        t->b.is_shown = 1;
        t->c.is_shown = 1;
        t->d.is_shown = 1;
        t->e.is_shown = 0;
        t->step++;
    case 1:
        find_hits(t);
        step_06094BF0(t);
        step_06095290(t);
        push_matrix();
        translate_top(t->parent->at);
        rotate_top_zyx(t->parent->angle);
        draw_0609A594(t);
        translate_top_y(-t->parent->at[1]);
        draw_0609BB10();
        translate_top_y(t->c.at[1] + 1024);
        translate_top_z(t->c.at[2] - t->parent->at[2] - 512);
        draw_0609BB40(0);
        pop_matrix();
        step_06095480(t);
        if (t->now.is_down == 1) {
            t->total = t->score + t->parent->time * 3 + 2472;
            ram_06082938 = t->total;
            t->now.is_down = 0;
        }
        break;
    }
}

void step_06095698(Boss *t)
{
    switch (t->step) {
    case 0:
        t->state = 0;
        t->wait = 0;
        t->a.is_there = 0;
        t->b.is_there = 1;
        t->c.is_there = 1;
        t->d.is_there = 0;
        t->e.is_there = 0;
        t->a.is_shown = 0;
        t->b.is_shown = 1;
        t->c.is_shown = 1;
        t->d.is_shown = 0;
        t->e.is_shown = 1;
        t->parent->time = 202;
        t->step++;
    case 1:
        find_hits(t);
        step_06095854(t);
        step_06095C50(t);
        push_matrix();
        translate_top(t->parent->at);
        rotate_top_zyx(t->parent->angle);
        draw_0609A594(t);
        translate_top_y(-t->parent->at[1]);
        draw_0609BB10();
        translate_top_y(t->c.at[1] + 1024);
        translate_top_z(t->c.at[2] - t->parent->at[2] - 512);
        draw_0609BB40(0);
        pop_matrix();
        step_06095F4C((Falling *)t);
        t->parent->time--;
        if (t->now.is_down == 1) {
            t->total = t->score + t->parent->time * 3 + 1866;
            ram_06082938 = t->total;
            t->now.is_down = 0;
        }
        break;
    }
}

/* what was done to one part is taken from the whole, with an explosion */
void step_06095F4C(Falling *t)
{
    Puff *p;

    switch (t->state) {
    case 0:
        t->wait = 114;
        t->state = t->state + 1;
    case 1:
        if (--t->wait > 0) break;
        if (t->harm > 0) {
            t->life = t->life - t->harm * 20;
            t->harm = 0;
            p = (Puff *)add_task(t, step_06090818);
            p->at[0] = t->at[0];
            p->at[1] = t->at[1];
            p->at[2] = t->at[2];
            add_06090D54(t, t->at);
            PLAY(19, 127)
            t->b.is_down = 1;
            t->a.is_on = 0;
        }
        t->state++;
        break;
    case 2:
        break;
    }
}

void step_06096040(Boss *t)
{
    switch (t->step) {
    case 0:
        t->state = 0;
        t->wait = 0;
        t->a.is_there = 1;
        t->b.is_there = 1;
        t->c.is_there = 0;
        t->d.is_there = 1;
        t->e.is_there = 1;
        t->a.is_shown = 0;
        t->b.is_shown = 1;
        t->c.is_shown = 0;
        t->d.is_shown = 1;
        t->e.is_shown = 1;
        t->parent->time = 146;
        t->step++;
    case 1:
        find_hits(t);
        step_060961F4(t);
        step_06096902(t);
        push_matrix();
        translate_top(t->parent->at);
        rotate_top_zyx(t->parent->angle);
        draw_0609A594(t);
        translate_top_y(-t->parent->at[1]);
        draw_0609BB10();
        translate_top_y(t->c.at[1] + 1024);
        translate_top_z(t->c.at[2] - t->parent->at[2] - 512);
        draw_0609BB40(0);
        pop_matrix();
        t->parent->time--;
        if (t->now.is_down == 1) {
            t->total = t->score + t->parent->time * 3 + 1428;
            ram_06082938 = t->total;
            t->now.is_down = 0;
        }
        break;
    }
}

void step_06096C10(Boss *t)
{
    switch (t->step) {
    case 0:
        t->state = 0;
        t->wait = 0;
        t->parent->time = 300;
        t->a.is_there = 1;
        t->b.is_there = 1;
        t->c.is_there = 0;
        t->d.is_there = 1;
        t->e.is_there = 1;
        t->a.is_shown = 0;
        t->b.is_shown = 1;
        t->c.is_shown = 0;
        t->d.is_shown = 1;
        t->e.is_shown = 1;
        t->is_bare = 0;
        t->step++;
    case 1:
        find_hits(t);
        step_06096DD4(t);
        step_06097500(t);
        push_matrix();
        translate_top(t->parent->at);
        rotate_top_zyx(t->parent->angle);
        draw_0609A594(t);
        translate_top_y(-t->parent->at[1]);
        draw_0609BB10();
        if (!t->is_bare) {
            translate_top_y(t->c.at[1] + 1024);
            translate_top_z(t->c.at[2] - t->parent->at[2] - 512);
            draw_0609BB40(0);
        }
        pop_matrix();
        step_060976D4(t);
        if (t->now.is_down == 1) {
            t->total = t->score + t->parent->time * 3 + 528;
            ram_06082938 = t->total;
            t->now.is_down = 0;
        }
        break;
    }
}

/* forth and back beside the way */
void step_06098B44(Swaying *t)
{
    long most = 0x8000;
    Way *w = &ram_0607CF48;
    Motion *m = &t->motion;

    switch (t->state) {
    case 0:
        t->parent->at[2] += w->speed;
        m->at[0] = t->parent->at[0] - w->at[0];
        m->at[1] = t->parent->at[1] - w->at[1];
        m->at[2] = t->parent->at[2] - w->at[2];
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = most;
        m->pull[0] = 0;
        m->pull[1] = 0;
        m->pull[2] = -245;
        t->state = t->state + 1;
    case 1:
        if (m->speed[2] > most) {
            m->speed[2] = most;
            m->pull[2] = -245;
        } else if (m->speed[2] < -0x8000) {
            m->speed[2] = -0x8000;
            m->pull[2] = 245;
        }
        m->speed[0] += m->pull[0];
        m->speed[1] += m->pull[1];
        m->speed[2] += m->pull[2];
        m->at[0] += m->speed[0] >> 8;
        m->at[1] += m->speed[1] >> 8;
        m->at[2] += m->speed[2] >> 8;
        break;
    }
    t->parent->at[0] = m->at[0] + w->at[0];
    t->parent->at[1] = m->at[1] + w->at[1];
    t->parent->at[2] = m->at[2] + w->at[2];
}

#pragma inline(can_hit)
static void can_hit(Body *b, int kind, int power, long *from)
{
    int how;

    if (kind == 0) how = 4;
    if (kind == 1) how = 6;
    if (kind == 2) how = 8;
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

void draw_060998D2(Mark *t, long *at)
{
    long seen[3];

    push_matrix();
    translate_top(at);
    {
        Matrix *m = top_matrix;

        seen[0] = (*m)[9];
        seen[1] = (*m)[10];
        seen[2] = (*m)[11];
    }
    add_to_layer(&t->body, seen);
    can_hit(&t->body, 0, 0, 0);
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_sphere(&t->body, seen, 230);
    draw_0601D4E8(&ram_060B7EA0[(char)t->now], 4096, 136, 0xf084, 0);
    pop_matrix();
}

void draw_0609AD40(Turrets *t)
{
    Model *m = (Model *)0x282174;
    long seen[3];

    translate_top_y(m->at[1]);
    translate_top_z(m->at[2]);
    rotate_top_y(t->angle_a);
    transform_0601F2BC((long *)0x289190, seen, top_matrix);
    transform_0601F224(seen, t->place_a, ram_0607FD10);
    if (t->life_a > 0) {
        can_hit(t->parent->a, 1, 30, 0);
        t->parent->a->is_hit = 0;
        t->parent->a->tests = 1;
        set_sphere(t->parent->a, seen, ((long *)0x289190)[3]);
        if (t->a.is_shown == 1) add_target(t, t->place_a, &t->can_be_shot_a, 0, seen);
        if (is_in_view(m->width, m->depth)) {
            if (t->a.is_hit) share_06023408(*(void **)0x284728, 0xffff);
            else share_06023208(m->shape);
        }
        t->a.is_hit = 0;
    } else {
        can_hit(t->parent->a, 1, 0, 0);
        t->parent->a->is_hit = 0;
        t->parent->a->tests = 1;
        set_sphere(t->parent->a, (long *)0x2891e0, 0);
    }
}

void draw_0609AEC8(Turrets *t)
{
    Model *m = (Model *)0x2821a0;
    long seen[3];

    translate_top_y(m->at[1]);
    translate_top_z(m->at[2]);
    rotate_top_y(t->angle_b);
    transform_0601F2BC((long *)0x2891a0, seen, top_matrix);
    transform_0601F224(seen, t->place_b, ram_0607FD10);
    if (t->life_b > 0) {
        can_hit(t->parent->b, 1, 30, 0);
        t->parent->b->is_hit = 0;
        t->parent->b->tests = 1;
        set_sphere(t->parent->b, seen, ((long *)0x2891a0)[3]);
        if (t->b.is_shown == 1) add_target(t, t->place_b, &t->can_be_shot_b, 0, seen);
        if (is_in_view(m->width, m->depth)) {
            if (t->b.is_hit == 1) share_06023408(*(void **)0x284754, 0xffff);
            else share_06023208(m->shape);
        }
        t->b.is_hit = 0;
    } else {
        can_hit(t->parent->b, 1, 0, 0);
        t->parent->b->is_hit = 0;
        t->parent->b->tests = 1;
        set_sphere(t->parent->b, (long *)0x2891e0, 0);
    }
}
