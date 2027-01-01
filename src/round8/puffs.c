/* 0609143C: what goes off and falls */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct {
    TASK
    Task *parent;
    long at[3], speed[3];               /* 14 */
    char unknown_2c[32];
    Moving moving;                      /* 4C */
} Puff;
typedef struct { long at[3], speed[3], unknown_18, unknown_1c; short unknown_20, spin[3]; long pull[3], unknown_34; } Fall;
typedef struct {
    TASK
    Task *parent;
    Fall motion;                        /* 14 */
    short angle[3];                     /* 4C */
    void *shape;                        /* 54 */
} Piece;
extern Moment ram_060B10C4[];
extern Moment ram_060B11DC[];
typedef struct {
    TASK
    Task *parent;
    long at[3], speed[3];               /* 14 */
    char unknown_2c[32];
    Moving moving;                      /* 4C */
    long unknown_60[3], fast, age;      /* 60 */
    Body body;                          /* 74 */
    long turns, lasts;                  /* F4: from when it goes for the dragon, and until when */
} Ball;
typedef struct { TASK Task *parent; void *kind; long unknown_18, at[3], by[3]; } Thrown;
typedef struct {
    TASK
    Task *parent;
    long at[3], unknown_20[11];         /* 14 */
    short wait;                         /* 4C */
} Blast;
typedef struct {
    TASK
    Task *parent;
    long at[3], speed[3], unknown_2c[8];        /* 14 */
    short angle, age, now, left, mode, colour, mode_left;       /* 4C */
} Ring;
typedef struct { long at[3]; short control, more; } Leak;
typedef struct { TASK Task *parent; Leak *from; long unknown_18[14]; short to, count; } Drops;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[4], pull[3]; } Drop;
typedef struct { ENEMY_AT } Sender;
typedef struct { long *x, *y, *z; char now; } Spray;
typedef struct {
    TASK
    Task *parent;
    long at[3], unknown_20[11];         /* 14 */
    struct { Moving moving; long unknown_14[3]; } parts[9];     /* 4C */
    short age, colour;                  /* 16C */
    char near;                          /* 170 */
} Sprayed;
void step_06091AFC(Sprayed *t);
extern long ram_0607FB70[3];
extern Moment ram_060B12D4[];
extern long ram_060B13C4[8][3];
extern long ram_060B2F90[80], ram_060B30D0[80], ram_060B3210[80];
extern short ram_060B34C2[8][8][2], ram_060B3602[8][8][2], ram_060B34A8[8];
extern unsigned short ram_060B34B8[5];
typedef struct { short xa, ya, width, height; unsigned short picture; } Shape;
extern Shape ram_060B37D4, ram_060B37DE;
char aim_0601BF1C(long *at, long speed, long *to);
int draw_moving_at(Moving *m, long *at);
void step_0601BCC8(Task *t);
void step_060914BA(Puff *t), step_0609157A(Ball *t), step_0609181E(Puff *t), step_06091A4E(Puff *t);

void draw_06092064(Ring *t), step_06092214(Drop *t);
void draw_0601D4E8(Shape *s, unsigned short control, unsigned short mode, unsigned short colour, float shades);     /* not really a float: but only so is the 0 loaded anew */
int is_in_view(long a, long b);
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
extern Moment ram_060B1384[], ram_060B149C[];
extern unsigned short ram_060B14FC[];

void step_0609143C(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060B10C4;
        m->moments = p;
        m->count = 15;
        m->left = p->time;
        m->now = 0;
        m->mode = 136;
        m->colour = 0xf24c;
        m->unknown_01 = 0;
        t->step++;
    case 1:
        push_matrix();
        translate_top(at);
        draw_moving(m);
        pop_matrix();
        if (next_picture(m) & 1) t->routine = 0;
    }
}

void step_060914BA(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        at[3] = 0;
        at[4] = 0;
        at[5] = ram_0607FB7C[2] >> 1;
        p = ram_060B11DC;
        START_MOVING(m, 16, 136, 0xf234)
        t->step++;
    case 1:
        at[0] += at[3];
        at[1] += at[4];
        at[2] += at[5];
        push_matrix();
        translate_top(at);
        draw_moving_nearer(m, 0);
        pop_matrix();
        if (next_picture(m) & 1) t->routine = 0;
    }
}

/* a ball of fire: it turns to the dragon for a while, and leaves small ones behind it */
void step_0609157A(Ball *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;
    Matrix *matrix = top_matrix;
    long seen[3];
    short unused[4];
    long d[3];

    switch (t->step) {
    case 0:
        aim_0601BF1C(at, t->fast, at + 3);
        t->step++;
    case 1:
        p = ram_060B12D4;
        START_MOVING(m, 12, 136, 0xf22c)
        t->body.place.group = 2;
        add_child((Body *)0, &t->body);
        t->step++;
    case 2:
        if (t->age > 250) {
            t->routine = 0;
            break;
        }
        if (t->body.is_hit != 0) {
            if (t->body.hit.group == 1) {
                Thrown *b = (Thrown *)add_task(t, step_0601BCC8);
                b->kind = (void *)0x233ff8;
                b->at[0] = at[0];
                b->at[1] = at[1];
                b->at[2] = at[2];
                b->by[0] = at[3];
                b->by[1] = at[4];
                b->by[2] = at[5];
            }
            t->routine = 0;
            break;
        }
        if (at[1] <= 0) {
            t->routine = 0;
            break;
        }
        if ((at[2] - ram_0607FB70[2]) * (at[5] - ram_0607FB7C[2]) > 0) t->age += 5;
        if (t->age >= t->turns && t->age <= t->lasts) aim_0601BF1C(at, t->fast, t->speed);
        at[0] += at[3];
        at[1] += at[4];
        at[2] += at[5];
        d[0] = at[3] - ram_0607FB7C[0];
        d[1] = at[4] - ram_0607FB7C[1];
        d[2] = at[5] - ram_0607FB7C[2];
        transform_0601F2BC(at, seen, (long *)matrix);
        add_to_layer(&t->body, seen);
        HARMS(&t->body, 2, 20, d)
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_sphere(&t->body, seen, 512);
        draw_moving_at(m, seen);
        next_picture(m);
        show_on_radar(at, 373);
        {
            Ball *b = (Ball *)add_task(t, step_0609181E);
            b->at[0] = at[0];
            b->at[1] = at[1];
            b->at[2] = at[2];
            b->speed[0] = at[3] / 2 + ram_0607CF48.speed[0];
            b->speed[1] = at[4] / 2 + ram_0607CF48.speed[1];
            b->speed[2] = at[5] / 2 + ram_0607CF48.speed[2];
            *(char *)&b->fast = t->age & 7;
        }
        t->age++;
        break;
    }
}

/* as small ones do: it goes on by its own speed until its pictures are over */
void step_0609181E(Puff *t)
{
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060B1384;
        m->moments = p;
        m->count = 8;
        m->left = p->time;
        m->now = 0;
        m->mode = 136;
        m->colour = 0xf230;
        m->unknown_01 = 0;
        t->step++;
        break;
    case 1:
        t->step++;
        break;
    case 2:
        t->at[0] += t->speed[0];
        t->at[1] += t->speed[1];
        t->at[2] += t->speed[2];
        push_matrix();
        translate_top(t->at);
        draw_moving(m);
        pop_matrix();
        if (next_picture(m) & 1) t->routine = 0;
        break;
    }
}

/* where a big one was: a cloud every six pictures while it's there, then eight bursts */
void step_060918EE(Blast *t)
{
    Sender *from = (Sender *)t->parent;
    Puff *p;

    switch (t->step) {
    case 0:
        t->wait = 6;
        t->step++;
    case 1:
        if (from->routine != 0) {
            if (++t->wait < 6) break;
            p = (Puff *)add_task(t, step_06091AFC);
            p->at[0] = from->at[0];
            p->at[1] = from->at[1];
            p->at[2] = from->at[2];
            t->wait = 0;
            break;
        }
        t->at[0] = from->at[0];
        t->at[1] = from->at[1];
        t->at[2] = from->at[2];
        t->wait = 0;
        t->step++;
        break;
    case 2:
        p = (Puff *)add_task(t, step_06091A4E);
        p->at[0] = t->at[0] + ram_060B13C4[t->wait][0];
        p->at[1] = t->at[1] + ram_060B13C4[t->wait][1];
        p->at[2] = t->at[2] + ram_060B13C4[t->wait][2];
        p->speed[0] = 0;
        p->speed[1] = 0;
        p->speed[2] = 0;
        PLAY(26, 127)
        if (++t->wait >= 8) t->routine = 0;
        break;
    }
}

void step_06091A4E(Puff *t)
{
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060B149C;
        m->moments = p;
        m->count = 12;
        m->left = p->time;
        m->now = 0;
        m->mode = 136;
        m->unknown_01 = 0;
        t->step++;
    case 1:
        t->at[0] += t->speed[0];
        t->at[1] += t->speed[1];
        t->at[2] += t->speed[2];
        m->colour = ram_060B14FC[m->now];
        push_matrix();
        translate_top(t->at);
        draw_moving_nearer(m, -2560);
        pop_matrix();
        if (next_picture(m) & 1) t->routine = 0;
    }
}

/* nine pictures that fly apart, each along its own three lists */
extern Moment ram_060B2EB4[];
extern short ram_060B2EF4[6];
extern Spray ram_060B2F00[9];
void step_06091AFC(Sprayed *t)
{
    short i;
    Spray *p;
    unsigned short mode;

    switch (t->step) {
    case 0:
        i = 0;
        do {
            t->parts[i].moving.moments = ram_060B2EB4;
            t->parts[i].moving.count = 8;
            t->parts[i].moving.left = ram_060B2EB4->time;
            t->parts[i].moving.now = 0;
            t->parts[i].moving.now = ram_060B2F00[i].now;
            t->parts[i].moving.unknown_01 = 0;
            i++;
 } while (i < 9);
        t->age = 0;
        t->step++;
    case 1:
        if (t->age % 12 == 0) {
            t->colour = ram_060B2EF4[t->age / 12];
            i = 0;
            do {
                t->parts[i].moving.colour = t->colour;
                i++;
 } while (i < 9);
        }
        if (t->age >= 48) t->step++;
    case 2:
        if (t->age >= 59) t->routine = 0;
        mode = 136;
        if (t->age >= 36) mode = 139;
        if (t->age >= 52) mode |= 256;
        i = 0;
        do {
            t->parts[i].moving.mode = mode;
            i++;
 } while (i < 9);
        push_matrix();
        translate_top(t->at);
        p = ram_060B2F00;
        translate_top_x(p->x[t->age]);
        translate_top_y(p->y[t->age]);
        translate_top_z(p->z[t->age]);
        t->near = (*top_matrix)[11] > 0x12c00 ? 0 : 1;
        if (is_in_view(0, -5120)) {
            draw_moving(&t->parts[0].moving);
            next_picture(&t->parts[0].moving);
        }
        pop_matrix();
        if (t->near) {
            i = 1;
            do {
                push_matrix();
                translate_top(t->at);
                translate_top_x(ram_060B2F00[i].x[t->age]);
                translate_top_y(ram_060B2F00[i].y[t->age]);
                translate_top_z(ram_060B2F00[i].z[t->age]);
                if (is_in_view(0, -5120)) {
                    draw_moving(&t->parts[i].moving);
                    next_picture(&t->parts[i].moving);
                }
                pop_matrix();
                i++;
 } while (i < 9);
        }
        t->age++;
        break;
    }
}

/* where the way is broken: eight rings, one after the other */
typedef struct { long at[3]; short angle, more; } Hole;
typedef struct {
    TASK
    Task *parent;
    Hole *hole;                         /* 14 */
    long at[3], unknown_24[11];         /* 18 */
    short count, left, to;              /* 50 */
} Rings;
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[8]; short angle, age, kind; } OneRing;
extern long ram_060B3438[8][3];
extern short ram_060B3498[8];
void step_06091F24(Ring *t);
void step_06091DD6(Rings *t)
{
    long *at = t->at;
    Hole *h = t->hole;
    OneRing *p;

    switch (t->step) {
    case 0:
        at[0] = h->at[0];
        at[1] = h->at[1];
        at[2] = h->at[2];
        t->to = ram_0607CF48.number + h->more;
        t->count = 0;
        t->left = 0;
        PLAY(23, 127)
        t->step++;
    case 1:
        if (t->to <= ram_0607CF48.number) t->routine = 0;
        if (--t->left <= 0) {
            p = (OneRing *)add_task(t, step_06091F24);
            p->at[0] = at[0];
            p->at[1] = at[1];
            p->at[2] = at[2];
            p->speed[0] = ram_060B3438[t->count][0];
            p->speed[1] = ram_060B3438[t->count][1];
            p->speed[2] = ram_060B3438[t->count][2];
            p->kind = ram_060B3498[t->count];
            p->angle = h->angle;
            t->left = 8;
            if (++t->count >= 8) t->count = 0;
            break;
        }
    }
}

/* a picture that goes up and away along three lists */
void step_06091F24(Ring *t)
{
    switch (t->step) {
    case 0:
        t->age = 0;
        t->mode = 0;
        t->left = 8;
        t->colour = 0;
        t->mode_left = 8;
        t->step++;
    case 1:
        t->at[0] += t->speed[0];
        t->at[1] += t->speed[1];
        t->at[2] += t->speed[2];
        push_matrix();
        translate_top(t->at);
        rotate_top_y(t->angle);
        translate_top_x(ram_060B2F90[t->age]);
        translate_top_y(ram_060B30D0[t->age]);
        translate_top_z(ram_060B3210[t->age]);
        draw_06092064(t);
        pop_matrix();
        if (++t->age >= 80) t->routine = 0;
        if (++t->now >= 8) t->now = 0;
        if (--t->mode_left <= 0) {
            t->colour++;
            t->mode_left = 8;
        }
        if (t->age > 40) {
            if (--t->left <= 0) {
                t->mode++;
                t->left = 8;
            }
        }
        break;
    }
}

void draw_06092064(Ring *t)
{
    Shape s;
    unsigned short mode = 136;

    if (t->age >= 40) mode = 139;
    if (t->age >= 70) mode |= 256;
    s.xa = ram_060B34C2[t->colour][t->now][0];
    s.ya = ram_060B34C2[t->colour][t->now][1];
    s.width = ram_060B3602[t->colour][t->now][0];
    s.height = ram_060B3602[t->colour][t->now][1];
    s.picture = ram_060B34A8[t->now];
    draw_0601D4E8(&s, 0x1001, mode, ram_060B34B8[t->mode], 0);
}

/* it drips, until the way is so far on */
void step_06092144(Drops *t)
{
    Leak *from = t->from;
    Drop *p;

    switch (t->step) {
    case 0:
        t->to = from->more + ram_0607CF48.number;
        t->count = 0;
        t->step++;
    case 1:
        if (t->to <= ram_0607CF48.number) t->routine = 0;
        if (++t->count >= 20) {
            p = (Drop *)add_task(t, step_06092214);
            p->at[0] = from->at[0];
            p->at[1] = from->at[1];
            p->at[2] = from->at[2];
            t->count = 0;
        }
        push_matrix();
        translate_top(from->at);
        draw_0601D4E8(&ram_060B37D4, from->control, 136, 0xf0e4, 0);
        pop_matrix();
    }
}

void step_06092214(Drop *t)
{
    Fall *m = (Fall *)t->at;

    switch (t->step) {
    case 0:
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = 0;
        m->pull[0] = 0;
        m->pull[1] = -62;
        m->pull[2] = 0;
        t->step++;
    case 1:
        m->speed[0] += m->pull[0];
        m->speed[1] += m->pull[1];
        m->speed[2] += m->pull[2];
        m->at[0] += m->speed[0];
        m->at[1] += m->speed[1];
        m->at[2] += m->speed[2];
        if (m->at[1] <= 0) t->routine = 0;
        push_matrix();
        translate_top(m->at);
        draw_0601D4E8(&ram_060B37DE, 0x1001, 136, 0xf0e4, 0);
        pop_matrix();
    }
}

void step_060922AC(Piece *t)
{
    Fall *m = &t->motion;

    switch (t->step) {
    case 0:
        t->angle[0] = 0;
        t->angle[1] = 0;
        t->angle[2] = 0;
        t->step++;
    case 1:
        m->speed[0] += m->pull[0];
        m->speed[1] += m->pull[1];
        m->speed[2] += m->pull[2];
        m->at[0] += m->speed[0];
        m->at[1] += m->speed[1];
        m->at[2] += m->speed[2];
        t->angle[0] += m->spin[0];
        t->angle[1] += m->spin[1];
        t->angle[2] += m->spin[2];
        if (m->at[1] <= 0) t->routine = 0;
        push_matrix();
        translate_top(m->at);
        rotate_top_z(t->angle[2]);
        rotate_top_x(t->angle[0]);
        rotate_top_y(t->angle[1]);
        share_06023208(t->shape);
        pop_matrix();
        break;
    }
}
