/* 060283B4: what's shown over the game: the life that's left, the enemy's, and the radar. */
/* compiler: PEP_OLD_POOL=1823 */
#include "drawing.h"

typedef struct {
    char unknown_00[4];
    short picture;                      /* 04 */
    short control;
    short mode;                         /* 08 */
    short unknown_0a;
    unsigned short colour;              /* 0C */
    char unknown_0e[12];
    short at[4];                        /* 1A: where it is, how wide and high */
    char unknown_22[34];
} Sprite;

typedef struct Gauge Gauge;
struct Gauge {
    void (*run)(Gauge *t);
    char unknown_04[9], step, unknown_0e[2];
    Gauge *parent;                      /* 10 */
    Gauge *inside;                      /* 14: what is drawn in the frame */
    long count;                         /* 18 */
    long length;                        /* 1C */
    Sprite sprite, left, right;         /* 20: the frame, and its two ends */
};

typedef struct Radar Radar;
struct Radar {
    void (*run)(Radar *t);
    char unknown_04[9], step, unknown_0e[2];
    Radar *parent;                      /* 10 */
    Sprite sprite;                      /* 14 */
    Radar *sweep;                       /* 58 */
    long glow;                          /* 5C */
};

typedef struct {
    long shown;
    long hidden;                        /* 04: every other picture, for what is at the radar's edge */
    long left, most;                    /* 08: of the enemy's life */
} Gauges;

typedef struct { long first, second; } Lengths;
typedef struct { long sines[1024], cosines[4096]; } Sines;

#define SINES ((Sines *)0x200000)       /* 4096 to a turn */

extern Gauges ram_06082930;
extern long ram_06084BD4, ram_06084BF0;
extern short ram_0607FB08, ram_0607FB9C;        /* the dragon's life, and the most it can have */
extern short ram_0607FB60;                      /* where it looks */
extern long ram_0607FB64[3], ram_0607FC80[];    /* where it is */
extern Lengths ram_06046E40[];
extern unsigned short ram_06046E80[32];
extern short ram_06046B40[8][16], ram_06046C40[8][16], ram_06046D40[8][16];
extern long round, difficulty;
extern Gauge tasks_root;

void *add_task(void *parent, void *routine);
int copy_later(void *from, void *to, int n);
long fixed_mul(long a, long b);
void start_div(long a, long b);
long end_div(void);
void ram_06024DB8(void);
short arctangent(long a, long b);
void transform_0601F224(long *v, long *to, long *m);
void step_06028536(Gauge *t);
void step_06028B1E(Gauge *t);
void step_06028E44(Radar *t);

#pragma inline(add_entry)
static void add_entry(Drawn *d, long depth)
{
    Entry *n = d->next;

    n->depth = depth;
    n->first = d->last;
    n->last = d->last;
    d->next++;
    d->count++;
}

#define WRITE_SPRITE(c, s) \
    c->control = (s)->control; \
    c->mode = (s)->mode; \
    c->colour = (s)->colour; \
    p = &pictures[(s)->picture]; \
    c->address = p->address; \
    c->size = p->size; \
    c->xa = (s)->at[0]; \
    c->ya = -(s)->at[1];
#define END_COMMAND(d, c) \
    d->last = ((long)c - COMMANDS) >> 3; \
    d->commands++;

/* as wide and high as it is open */
#define DRAW_OPENING(s) { \
    Drawn *d = &drawn; \
    Command *c = d->command++; \
    Picture *p; \
\
    WRITE_SPRITE(c, s) \
    c->xb = (s)->at[2]; \
    c->yb = (s)->at[3]; \
    END_COMMAND(d, c) \
    add_entry(d, 1); \
}

/* the frame of the dragon's life: it opens, and closes at the end */
void step_060283B4(Gauge *t)
{
    Sprite *s = &t->sprite;

    switch (t->step) {
    case 0:
        s->control = 0x1501;
        s->mode = 136;
        s->colour = 0xf104;
        s->picture = 372;
        s->at[0] = -142;
        s->at[1] = -91;
        s->at[2] = 151;
        s->at[3] = 0;
        t->step++;
    case 1:
        if (ram_06082930.shown == 0) return;
        if (ram_06084BD4 != 0) {
            t->run = 0;
            return;
        }
        t->step++;
    case 2:
        if (++s->at[3] < 8) break;
        s->control = 0x1000;
        t->inside = add_task(t, step_06028536);
        t->step++;
    case 3:
        if (ram_06082930.shown != 0) break;
        s->control = 0x1501;
        t->inside->run = 0;
        t->step++;
    case 4:
        if (--s->at[3] >= 0) break;
        t->run = 0;
        return;
    }
    DRAW_OPENING(s)
}

/* the life in it: it follows by one step at a time, and its colours move */
void step_06028536(Gauge *t)
{
    Sprite *s = &t->sprite;
    short *colours;
    int now, n;

    switch (t->step) {
    case 0:
        s->control = 0x1501;
        s->mode = 136;
        s->colour = 0xf104;
        s->picture = 371;
        s->at[0] = -135;
        s->at[1] = -94;
        s->at[3] = 2;
        s->at[2] = ram_06084BF0 != 0 ? 138 : ram_0607FB08 * 138 / ram_0607FB9C;
        t->count = 0;
        t->step++;
    case 1:
        n = ram_0607FB08;
        if (n < 0) n = 0;
        n = n * 138 / ram_0607FB9C;
        now = s->at[2];
        if (now > n) now--;
        else if (now < n) now++;
        else {
            if (ram_0607FB08 < 0) {
                ram_06082930.shown = 0;
                return;
            }
            goto draw;
        }
        s->at[2] = now;
        if (now & 1) return;
        break;
    }
draw:
    {
        Drawn *d = &drawn;
        Command *c = d->command++;
        Picture *p;

        if (now >= 69) colours = ram_06046B40[0];
        else if (now >= 34) colours = ram_06046C40[0];
        else colours = ram_06046D40[0];
        copy_later(colours + t->count * 16, (void *)0x25c78820, 16);
        t->count++;
        t->count &= 7;
        WRITE_SPRITE(c, s)
        c->xb = s->at[2];
        c->yb = s->at[3];
        END_COMMAND(d, c)
        add_entry(&drawn, 1);
    }
}

/* the frame of the enemy's life. Some rounds' enemies have two, one after the other */
#pragma inline(add_three)
static void add_three(Drawn *d)
{
    Entry *n = d->next;

    n->depth = 1;
    n->first = d->last - 8;
    n->last = d->last;
    d->next++;
    d->count++;
}

void step_06028718(Gauge *t)
{
    Gauges *g = &ram_06082930;
    Sprite *s = &t->sprite, *left = &t->left, *right = &t->right;

again:
    switch (t->step) {
    case 0:
        s->control = 0x501;
        s->mode = 136;
        s->colour = 0xf134;
        s->picture = 120;
        s->at[0] = -135;
        s->at[1] = 91;
        s->at[2] = 0;
        s->at[3] = 8;
        left->control = 0;
        left->mode = 136;
        left->colour = 0xf134;
        left->picture = 118;
        left->at[0] = -143;
        left->at[1] = 91;
        right->control = 0x1000;
        right->mode = 136;
        right->colour = 0xf134;
        right->picture = 119;
        right->at[0] = -135;
        right->at[1] = 91;
        g->left = 0;
        t->step++;
    case 1:
        if (g->left == 0) return;
        t->length = ram_06046E40[round].first;
        t->count = t->length / 4;
        t->step++;
    case 2:
        if (t->count-- != 0) {
            s->at[2] += 4;
            right->at[0] += 4;
            break;
        }
        t->step++;
    case 3:
        t->inside = add_task(t, step_06028B1E);
        if (t->inside != &tasks_root) {
            t->inside->sprite.colour = 0xf134;
            t->step++;
        } else break;
    case 4:
        if (t->inside->run != 0) break;
        t->step++;
    case 5:
        if (round == 1 || round == 2 || round == 4 || round == 7 && difficulty != 2) {
            t->count = t->length / 4;
            t->step = 10;
            goto again;
        }
        t->step++;
    case 6:
        if (ram_06082930.left <= 0) break;
        t->count = (ram_06046E40[round].second - t->length) / 4;
        t->length = ram_06046E40[round].second;
        t->step++;
    case 7:
        if (t->count > 0) {
            s->at[2] += 4;
            right->at[0] += 4;
            t->count--;
            break;
        }
        if (t->count < 0) {
            s->at[2] -= 4;
            right->at[0] -= 4;
            t->count++;
            break;
        }
        t->step++;
    case 8:
        t->inside = add_task(t, step_06028B1E);
        if (t->inside != &tasks_root) {
            t->inside->sprite.colour = 0xf100;
            t->step++;
        } else break;
    case 9:
        if (t->inside->run != 0) break;
        t->count = t->length / 4;
        t->step++;
    case 10:
        if (t->count-- != 0) {
            s->at[2] -= 4;
            right->at[0] -= 4;
            break;
        }
        t->run = 0;
        break;
    }
    {
        Drawn *d = &drawn;
        Command *c = d->command++;
        Picture *p;

        WRITE_SPRITE(c, s)
        c->xb = s->at[2];
        c->yb = s->at[3];
        END_COMMAND(d, c)
        c = d->command++;
        WRITE_SPRITE(c, left)
        END_COMMAND(d, c)
        c = d->command++;
        WRITE_SPRITE(c, right)
        END_COMMAND(d, c)
        add_three(d);
    }
}

/* the life in it */
void step_06028B1E(Gauge *t)
{
    Gauges *g = &ram_06082930;
    Sprite *s = &t->sprite;
    long n;

    switch (t->step) {
    case 0:
        s->control = 0x1501;
        s->mode = 136;
        s->picture = 371;
        s->at[0] = -135;
        s->at[1] = 88;
        s->at[2] = t->parent->length - 1;
        s->at[3] = 2;
        t->step++;
    case 1:
        if (g->left == 0) return;
        t->step++;
    case 2:
        n = g->left;
        if (n < 0) n = 0;
        if (s->at[2] <= t->parent->length * n / g->most - 1) {
            if (n <= 0) {
                t->run = 0;
                return;
            }
            goto draw;
        }
        s->at[2] -= 1;
        if (s->at[2] & 1) return;
        break;
    }
draw:
    DRAW_OPENING(s)
}

/* the radar: it opens and closes too */
void step_06028C6C(Radar *t)
{
    Sprite *s = &t->sprite;

    switch (t->step) {
    case 0:
        s->control = 0x1a01;
        s->mode = 136;
        s->colour = 0xf108;
        s->picture = 370;
        s->at[0] = 102;
        s->at[1] = 51;
        s->at[2] = 0;
        s->at[3] = 0;
        ram_06082930.hidden = 0;
        t->step++;
    case 1:
        if (ram_06082930.shown == 0) return;
        if (ram_06084BD4 != 0) {
            t->run = 0;
            return;
        }
        t->step++;
    case 2:
        s->at[2] += 3;
        s->at[3] += 3;
        if (s->at[2] < 24) break;
        s->control = 0x1000;
        s->at[0] = 90;
        s->at[1] = 63;
        t->sweep = add_task(t, step_06028E44);
        t->step++;
    case 3:
        ram_06082930.hidden ^= 1;
        if (ram_06082930.shown != 0) break;
        s->control = 0x1a01;
        s->at[0] = 102;
        s->at[1] = 51;
        t->sweep->run = 0;
        t->step++;
    case 4:
        s->at[2] -= 3;
        s->at[3] -= 3;
        if (s->at[2] >= 0) break;
        t->run = 0;
        return;
    }
    DRAW_OPENING(s)
}

/* the quarter of it that is looked at */
void step_06028E44(Radar *t)
{
    short a = ram_0607FB60 + 512;
    long sine, cosine;
    long high_y, high_x, low_y, low_x;
    Drawn *d;
    Shades *s;
    Command *c;
    Picture *p;
    long n;

    sine = SINES->sines[a & 4095];
    cosine = SINES->cosines[a & 4095];
    high_y = fixed_mul(40, sine);
    high_x = fixed_mul(44, sine);
    low_y = fixed_mul(40, cosine);
    low_x = fixed_mul(44, cosine);
    d = &drawn;
    s = --d->shades;
    n = t->glow++;
    s->corner[1] = ram_06046E80[n & 31];
    s->corner[0] = s->corner[2] = ram_06046E80[n + 8 & 31];
    s->corner[3] = ram_06046E80[n + 16 & 31];
    c = d->command++;
    c->control = 0x1002;
    c->mode = 0x18f;
    c->colour = 0xf100;
    p = &pictures[376];
    c->address = p->address;
    c->size = p->size;
    c->xa = 102 - high_x;
    c->ya = -56 - low_y;
    c->xb = low_x - high_x + 102;
    c->yb = -56 - high_y - low_y;
    c->xc = low_x + 102;
    c->yc = -56 - high_y;
    c->xd = 102;
    c->yd = -56;
    c->shading = (long)s >> 3;
    END_COMMAND(d, c)
    add_entry(d, 2);
}

/* 06028FBE: something on the radar, at its edge if it's too far */
void show_on_radar(long *at, int picture)
{
    Gauges *g = &ram_06082930;
    long sine, cosine;
    long to[3];
    long x, z;
    short far_x, far_z, a;
    Drawn *d;
    Command *c;
    Picture *p;

    if (ram_06084BD4 != 0) return;
    if (g->shown == 0) return;
    transform_0601F224(at, to, ram_0607FC80);
    x = to[0] - ram_0607FB64[0];
    start_div(x, 10);
    far_x = x >> 10;
    z = ram_0607FB64[2] - to[2];
    far_z = z >> 10;
    if (far_x * far_x + far_z * far_z <= 1600) far_x = x + end_div() >> 10;
    else {
        ram_06024DB8();
        if (g->hidden != 0) return;
        a = arctangent(z, x) - 1024;
        sine = SINES->sines[a & 4095];
        cosine = SINES->cosines[a & 4095];
        far_x = fixed_mul(44, -sine);
        far_z = fixed_mul(40, cosine);
    }
    d = &drawn;
    c = d->command++;
    c->control = 0x1000;
    c->mode = 136;
    c->colour = 0xf100;
    p = &pictures[picture];
    c->address = p->address;
    c->size = p->size;
    c->xa = far_x += 99;
    c->ya = -57 - far_z;
    END_COMMAND(d, c)
    add_entry(d, 0);
}
