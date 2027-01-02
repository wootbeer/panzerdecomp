/* 0609BD9C: what the boss throws from where it has lost a part, as lists say: what, and how long until the next; three parts that are drawn along their ways; a ball of fire and what it leaves behind, and smoke */
#include "collide.h"
#include "body.h"
typedef struct { TASK Task *parent; long at[3], speed[3], unknown_2c[8]; Moving moving; } Puff;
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
typedef struct { long at[3]; short angle[3], unknown_12; long until; } Thing;
typedef struct { TASK Task *parent; Thing *thing; long until; } Scenery;
extern Moment ram_060B8F84[], ram_060B9034[], ram_060B9B68[];
extern long ram_060B9074[5];            /* how far each shape is for */
extern void *ram_060B9088[5];
extern char ram_060B9AC4[];
void translate_top_by(long x, long y, long z);
void rotate_top_xyz(short *angle);
int draw_moving_at(Moving *m, long *at);
void step_0601BCC8(Task *t);
void step_0609CBC4(Puff *t);
typedef struct { long fast; short wait; } Step;
typedef struct { long unknown_00; short turn, wait, aims, unknown_0a; long unknown_0c; } Ray;
typedef struct { long speed[3], fast; short turns, lasts, wait, unknown_16; } Throw;
#define LIST(STEP) struct { short count; STEP *steps; }
typedef struct { TASK Boss *parent; LIST(Step) *list; Step *now; short left, wait; } Steps;
typedef struct { TASK Boss *parent; LIST(Ray) *list; Ray *now; long *at; short left, wait; } Rays;
typedef struct { TASK Boss *parent; LIST(Throw) *list; Throw *now; short left, wait, side; } Sides;
typedef struct { TASK Task *parent; LIST(Throw) *list; Throw *now; long at[3]; short left, wait; } Throws;
/* what is thrown */
typedef struct { TASK Task *parent; long unknown_14[2], at[3], speed[3]; long unknown_34[12], fast; long unknown_68[33]; long turns, lasts; } Shot;
typedef struct { long at[3], speed[3], unknown_18[4], pull[3]; } Flight;
typedef struct {
    TASK
    Task *parent;
    Flight flight;                      /* 14 */
    long unknown_48;
    Body body;                          /* 4C */
    long fast, leaves, age;             /* CC */
    unsigned short colour;              /* D8 */
    short aims, turn, turns_by, lasts, now, begun, wait, unknown_e8, flags;     /* DA */
} Beam;
typedef struct { TASK Task *parent; long film, unknown_18, at[3], speed[3]; } Remains;
typedef struct { long sine[1024], cosine[4096]; } SineTable;
#define SINES ((SineTable *)0x200000)->sine
#define COSINES ((SineTable *)0x200000)->cosine
typedef struct { TASK Task *parent; long unknown_14[8]; long *from; } With;
void step_0601C944(Shot *t);
void step_0601CD10(Shot *t);
void step_06091EC6(With *t);
void step_0609C290(Beam *t);
void draw_0609C810(short now, unsigned short colour);
void draw_0609C6DC(short now);
void translate_top_by(long x, long y, long z);
extern long ram_0607FB84[];
void step_0609C94C(Ball *t);
#define FIRST(w) \
    t->left = t->list->count; \
    t->now = t->list->steps; \
    t->wait = t->now->w; \
    t->step++;
#define NEXT(w) \
    if (--t->left <= 0) { \
        t->step++; \
    } else { \
        t->step--; \
        t->now++; \
        t->wait = t->now->w; \
    }

void lose_0609BD9C(Boss *t, int n)
{
    Lost *p;

    if (t->left > 0) {
        p = (Lost *)add_task(t, lose_0609BF28);
        PLAY(23, 127)
        p->kind = &ram_060B8944[n];
    }
}

void lose_0609BE08(Boss *t, int n)
{
    Lost *p;

    if (t->right > 0) {
        p = (Lost *)add_task(t, lose_0609C008);
        p->kind = &ram_060B8C04[n];
        PLAY(23, 127)
    }
}

void lose_0609BE74(Boss *t, int n)
{
    Lost *p;

    if (t->right > 0) {
        p = (Lost *)add_task(t, lose_0609C182);
        PLAY(16, 127)
        p->kind = &ram_060B8DC4[n];
        p->at = t->tail_at;
    }
}

void lose_0609BED2(Lost *t, int n)
{
    Lost *p = (Lost *)add_task(t, lose_0609C5B0);

    p->kind = &ram_060B8ED4[n];
    p->at = (long *)t->kind;
    p->unknown_20 = t->unknown_18;
    p->unknown_24 = t->at;
}

void lose_0609BF28(Steps *t)
{
    Boss *from = t->parent;

    if (!from->routine || from->left <= 0) t->step = 3;
    switch (t->step) {
    case 0:
        FIRST(wait)
    case 1:
        if (--t->wait <= 0) t->step++;
        break;
    case 2: {
        Shot *p = (Shot *)add_task(t, step_0601C944);

        p->fast = t->now->fast;
        p->at[0] = from->low[0];
        p->at[1] = from->low[1];
        p->at[2] = from->low[2];
        NEXT(wait)
        break;
    }
    case 3:
        t->routine = 0;
        break;
    }
}

/* from the two sides in turn */
void lose_0609C008(Sides *t)
{
    Boss *from = t->parent;

    if (!from->routine || from->right <= 0) t->step = 3;
    switch (t->step) {
    case 0:
        t->side = 0;
        FIRST(wait)
    case 1:
        if (--t->wait > 0) break;
        t->step++;
        break;
    case 2: {
        Shot *p = (Shot *)add_task(t, step_0601CD10);

        p->fast = t->now->fast;
        p->at[0] = from->sides[(char)t->side][0];
        p->at[1] = from->sides[(char)t->side][1];
        p->at[2] = from->sides[(char)t->side][2];
        p->speed[0] = t->now->speed[0];
        p->speed[1] = t->now->speed[1];
        p->speed[2] = t->now->speed[2] + ram_0607FB84[0];
        p->turns = t->now->turns;
        p->lasts = t->now->lasts;
        p->step = 1;
        t->side ^= 1;
        NEXT(wait)
        break;
    }
    case 3:
        t->routine = 0;
        break;
    }
}

void lose_0609C182(Rays *t)
{
    Boss *from = t->parent;

    if (!from->routine || from->right <= 0) t->step = 3;
    switch (t->step) {
    case 0:
        FIRST(wait)
    case 1:
        if (--t->wait <= 0) t->step++;
        break;
    case 2: {
        Beam *p = (Beam *)add_task(t, step_0609C290);

        With *w = (With *)add_task(t, step_06091EC6);

        w->from = t->at;
        p->fast = t->now->unknown_00;
        p->lasts = t->now->turn;
        p->leaves = t->now->unknown_0c;
        p->flight.at[0] = from->tail[0];
        p->flight.at[1] = from->tail[1];
        p->flight.at[2] = from->tail[2];
        p->aims = from->aims + t->now->aims;
        NEXT(wait)
        break;
    }
    case 3:
        t->routine = 0;
        break;
    }
}

#pragma inline(draw_ball)
static void draw_ball(short now, unsigned short colour)
{
    if (colour != 0) draw_0609C810(now, colour);
    else draw_0609C6DC(now);
}

/* a ball that gets yellower and turns; after a while it opens, and throws what its list says */
void step_0609C290(Beam *t)
{
    long at[3];
    Flight *f = &t->flight;

    switch (t->step) {
    case 0:
        t->body.place.group = 2;
        add_child((char)0, &t->body);
        t->colour = 0;
        t->unknown_e8 = 10;
        f->speed[0] = t->fast * SINES[t->aims & 0xfff] >> 16;
        f->speed[1] = 0;
        f->speed[2] = (t->fast * COSINES[t->aims & 0xfff] >> 16) + ram_0607FB84[0];
        t->wait = t->lasts;
        t->turns_by = 204;
        t->age = 0;
        t->step++;
    case 1:
        if (--t->wait <= 16) t->step++;
        break;
    case 2:
        if (--t->wait <= 0) t->step++;
        t->colour = ((16 - t->age / 2) << 10) | ((t->age + 16) << 5) | (t->age + 16) | 0x8000;
        t->age++;
        break;
    case 3:
        t->colour = 0;
        t->turns_by = 0;
        if (t->flags & 4) t->flags |= 2;
        lose_0609BED2((Lost *)t, t->leaves);
        t->wait = 40;
        t->begun = 1;
        t->step++;
    case 4:
        if (--t->wait <= 0) t->step++;
        break;
    case 5:
        t->routine = 0;
        break;
    }
    if (t->body.is_hit) {
        if (t->body.hit.group == 1) {
            Remains *r = (Remains *)add_task(t, step_0601BCC8);

            r->film = 0x233ff8;
            r->at[0] = f->at[0];
            r->at[1] = f->at[1];
            r->at[2] = f->at[2];
            r->speed[0] = f->speed[0];
            r->speed[1] = f->speed[1];
            r->speed[2] = f->speed[2];
        }
        t->routine = 0;
    }
    f->speed[0] += f->pull[0];
    f->speed[1] += f->pull[1];
    f->speed[2] += f->pull[2];
    f->at[0] += f->speed[0];
    f->at[1] += f->speed[1];
    f->at[2] += f->speed[2];
    t->turn += t->turns_by;
    push_matrix();
    translate_top(f->at);
    rotate_top_y(0x800);
    rotate_top_z(t->turn);
    draw_ball(t->now, t->colour);
    WHERE(at)
    add_to_layer(&t->body, at);
    HARMS(&t->body, 2, 17, (long *)0)
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_sphere(&t->body, at, 0x300);
    add_target(t, f->at, &t->flags, 0, at);
    pop_matrix();
    if (t->begun) {
        if (++t->now >= 40) t->now = 39;
    }
    show_on_radar(f->at, 0x176);
}

void lose_0609C5B0(Throws *t)
{
    switch (t->step) {
    case 0:
        FIRST(wait)
    case 1:
        if (--t->wait <= 0) t->step++;
        break;
    case 2: {
        Ball *p = (Ball *)add_task(t, step_0609C94C);

        p->fast = t->now->fast;
        p->at[0] = t->at[0];
        p->at[1] = t->at[1];
        p->at[2] = t->at[2];
        p->speed[0] = t->now->speed[0];
        p->speed[1] = t->now->speed[1];
        p->speed[2] = t->now->speed[2] + ram_0607FB84[0];
        p->turns = t->now->turns;
        p->lasts = t->now->lasts;
        p->step = 1;
        NEXT(wait)
        break;
    }
    case 3:
        t->routine = 0;
        break;
    }
}

void draw_0609C6BE(short now, unsigned short colour)
{
    if (colour != 0) draw_0609C810(now, colour);
    else draw_0609C6DC(now);
}

#define SHARE_PART(shape, x, y, z, ax, ay) \
    push_matrix(); \
    translate_top_by(HEIGHTS(x)[now], HEIGHTS(y)[now], HEIGHTS(z)[now]); \
    rotate_top_y(TURNS(ay)[now]); \
    rotate_top_x(TURNS(ax)[now]); \
    share_06023388((void *)shape); \
    pop_matrix();

void draw_0609C6DC(short now)
{
    SHARE_PART(0x291c88, 0x291dec, 0x291e8c, 0x291f2c, 0x291fcc, 0x29201c)
    SHARE_PART(0x291c98, 0x29206c, 0x29210c, 0x2921ac, 0x29224c, 0x29229c)
    SHARE_PART(0x291ca8, 0x2922ec, 0x29238c, 0x29242c, 0x2924cc, 0x29251c)
}

#define SHOW_PART(shape, x, y, z, ax, ay) \
    push_matrix(); \
    translate_top_by(((long *)x)[now], ((long *)y)[now], ((long *)z)[now]); \
    rotate_top_y(((short *)ay)[now]); \
    rotate_top_x(((short *)ax)[now]); \
    share_06023526((void *)shape, colour); \
    pop_matrix();

void draw_0609C810(short now, unsigned short colour)
{
    SHOW_PART(0x291c88, 0x291dec, 0x291e8c, 0x291f2c, 0x291fcc, 0x29201c)
    SHOW_PART(0x291c98, 0x29206c, 0x29210c, 0x2921ac, 0x29224c, 0x29229c)
    SHOW_PART(0x291ca8, 0x2922ec, 0x29238c, 0x29242c, 0x2924cc, 0x29251c)
}

/* it turns to the dragon for a while, and leaves small ones behind it */
void step_0609C94C(Ball *t)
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
        p = ram_060B8F84;
        START_MOVING(m, 12, 136, 0xf040)
        t->body.place.group = 2;
        add_child((Body *)0, &t->body);
        t->step++;
    case 2:
        if (t->age > 200) {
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
        HARMS(&t->body, 2, 17, d)
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_sphere(&t->body, seen, 512);
        draw_moving_at(m, seen);
        next_picture(m);
        show_on_radar(at, 373);
        {
            Ball *b = (Ball *)add_task(t, step_0609CBC4);
            b->at[0] = at[0];
            b->at[1] = at[1];
            b->at[2] = at[2];
            b->speed[0] = at[3] / 2;
            b->speed[1] = at[4] / 2;
            b->speed[2] = at[5] / 2 + ram_0607FB7C[2];
            *(char *)&b->fast = t->age & 7;
        }
        t->age++;
        break;
    }
}

void step_0609CBC4(Puff *t)
{
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060B9034;
        m->moments = p;
        m->count = 8;
        m->left = p->time;
        m->now = 0;
        m->mode = 136;
        m->colour = 0xf03c;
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
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
        break;
    }
}

/* a thing that is drawn by how far away it is */
void step_0609CCA8(Scenery *t)
{
    Thing *thing = t->thing;
    long seen[3];
    int i;

    switch (t->step) {
    case 0:
        t->until = thing->until;
        t->step++;
    case 1:
        if (ram_0607CF48.number >= t->until) t->routine = 0;
        push_matrix();
        translate_top(thing->at);
        {
            Matrix *m = top_matrix;

            seen[0] = (*m)[9];
            seen[1] = (*m)[10];
            seen[2] = (*m)[11];
        }
        for (i = 0; seen[2] > ram_060B9074[i]; i++) ;
        rotate_top_xyz(thing->angle);
        {
            long *move;
            long parts, places, depths;

            move = 0;
            parts = 0;
            places = 0;
            depths = 0;
            draw_0602374C(ram_060B9088[i], &move, 0, &parts, &places, &depths);
        }
        pop_matrix();
        break;
    }
}

void step_0609CD88(Task *t)
{
    set_06011412(5, ram_060B9AC4, 5, 0);
    t->routine = 0;
}

void step_0609CDB0(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060B9B68;
        START_MOVING(m, 14, 136, 0xf268)
        t->step++;
    case 1:
        at[0] += at[3];
        at[1] += at[4];
        at[2] += at[5];
        push_matrix();
        translate_top(at);
        draw_moving(m);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}
