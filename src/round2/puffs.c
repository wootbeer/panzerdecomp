/* 06090EC4: what goes off, and what falls; and a few things along the way: colours, sounds */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct {
    TASK
    Task *parent;
    long unknown_14;
    long at[3], speed[3];               /* 18 */
    char unknown_30[32];
    Moving moving;                      /* 50 */
} Puff;
typedef struct { TASK Task *parent; Moving moving; char unknown_28[12]; long at[3]; } Splash;
typedef struct { long at[3], speed[3], unknown_18[4], pull[3]; } Fall;
typedef struct {
    TASK
    Task *parent;
    Fall motion;                        /* 14 */
    long unknown_48;
    short angle[3];                     /* 4C */
    void *shape;                        /* 54 */
} Piece;
typedef struct { char unknown_00[172]; unsigned long table; char unknown_b0[60]; short ccctl; char unknown_ee[36]; short plane, unknown_114[6]; } Registers;
extern Registers register_sets[2], *registers;
extern char ram_060825E0[], ram_06082600[], changed;
extern short ram_0607FBBC;
extern long ram_0604BF20[];
extern Moment ram_060AD9D8[], ram_060ADAB0[], ram_060ADBF0[], ram_060ADD20[];
extern char ram_060AC3F0[], ram_060AA710[];
extern long ram_060ADD98[], ram_060ADDA4[];
typedef struct { TASK Task *parent; short *what; } Played;
void copy_later(void *from, void *to, int n);
void fade_06028050(void *to, unsigned short from, unsigned short colour, short n);
void set_display_4(long *options);
/* the lines' table of colours: one colour, for all of them */
#define LINE_COLOUR(c) *(short *)0x25e25002 = c, registers->table = registers->table & 0xfff80000 | 0x12801;

void step_06090EC4(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060AD9D8;
        START_MOVING(m, 7, 136, 0xf0e8)
        t->step++;
    case 1:
        push_matrix();
        translate_top(at);
        draw_moving(m);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}

void step_06090F48(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        at[3] = 0;
        at[4] = 0;
        at[5] = ram_0607FB7C[2] >> 1;
        p = ram_060ADAB0;
        START_MOVING(m, 16, 136, 0xf0e4)
        t->step++;
    case 1:
        at[0] += at[3];
        at[1] += at[4];
        at[2] += at[5];
        push_matrix();
        translate_top(at);
        draw_moving_nearer(m, 0);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}

/* another between the 29th and the 58th place of the way */
#pragma inline(colour_by_place)
static void colour_by_place(Moving *m, short n)
{
    if (n <= 28 || n >= 59) m->colour = 0xf0e0;
    else m->colour = 0xf0f8;
}

void step_0609100C(Splash *t)
{
    Moving *m = &t->moving;
    long *at = t->at;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060ADBF0;
        m->moments = p;
        m->count = 19;
        m->left = p->time;
        m->now = 0;
        m->mode = 136;
        colour_by_place(m, ram_0607CF48.number);
        m->unknown_01 = 0;
        t->step++;
    case 1:
        push_matrix();
        translate_top(at);
        draw_moving_nearer(m, -2560);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}

void step_060910DA(Puff *t)
{
    Moving *m = &t->moving;
    long *at = t->at;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_060ADD20;
        START_MOVING(m, 15, 136, 0xf1b0)
        t->step++;
    case 1:
        push_matrix();
        translate_top(at);
        draw_moving_nearer(m, -2560);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}

void step_06091184(Piece *t)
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
        t->angle[0] += 56;
        t->angle[1] += 113;
        t->angle[2] += 28;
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

void step_0609127A(Piece *t)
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
        t->angle[0] += 56;
        t->angle[1] += 113;
        t->angle[2] += 28;
        if (m->at[1] <= 0) t->routine = 0;
        push_matrix();
        translate_top(m->at);
        rotate_top_z(t->angle[2]);
        rotate_top_x(t->angle[0]);
        rotate_top_y(t->angle[1]);
        share_06023388(t->shape);
        pop_matrix();
        break;
    }
}

void change_0609136E(Task *t)
{
    switch (t->step) {
    case 0:
        register_sets[0].plane = register_sets[1].plane = 119;
        fade_06028050(ram_060825E0, 0x8000, 0x8000, 1);
        copy_later(ram_060AC3F0, (void *)0x25c78d80, 16);
        LINE_COLOUR(0xc62)
        t->step++;
        break;
    case 1:
        set_display_4(ram_060ADD98);
        t->step++;
        break;
    case 2:
        copy_later((void *)0x2e9928, (void *)0x25f0092a, 48);
        copy_later((void *)0x2e9afe, (void *)0x25f00a00, 128);
        registers->ccctl = registers->ccctl & ~0x100 | (0 ? 0x100 : 0), changed = 1;
        fade_06028050(ram_060825E0, 0x8000, 0xc210, 60);
        ram_0607FBBC = 4;
        t->step++;
    case 3:
        if (*ram_06082600 == 1) {
            register_sets[0].plane = register_sets[1].plane = 0;
            t->routine = 0;
            break;
        }
    }
    ram_0607FBBC = 4;
}

void change_0609149A(Task *t)
{
    switch (t->step) {
    case 0:
        register_sets[0].plane = register_sets[1].plane = 119;
        fade_06028050(ram_060825E0, 0xffff, 0xffff, 1);
        LINE_COLOUR(0x39ef)
        copy_later(ram_060AA710, (void *)0x25c78d80, 16);
        t->step++;
    case 1:
        t->step++;
        break;
    case 2:
        set_display_4(ram_060ADDA4);
        copy_later((void *)0x2e95fe, (void *)0x25f00800, 256);
        copy_later((void *)0x2e99fe, (void *)0x25f00a00, 128);
        registers->ccctl = registers->ccctl & ~0x100 | (1 ? 0x100 : 0), changed = 1;
        fade_06028050(ram_060825E0, 0xffff, 0xc210, 60);
        ram_0607FBBC = 3;
        t->step++;
    case 3:
        if (*ram_06082600 == 1) {
            register_sets[0].plane = register_sets[1].plane = 0;
            t->routine = 0;
            break;
        }
    }
    ram_0607FBBC = 3;
}

void clear_0609162C(Task *t)
{
    long *p = ram_0604BF20;
    unsigned long i = 0;

    do {
        p[i] = 0;
        i++;
    } while (i < 1024);
    t->routine = 0;
}

void play_06091650(Played *t)
{
    short *what = t->what;

    if (*what >= 0) PLAY(*what, 127)
    t->routine = 0;
}

/* one that is waiting isn't played: the next in front of it */
void play_06091688(Played *t)
{
    struct { short *w; } what;
    Sound *s;

    what.w = t->what;
    s = &sounds[first_sound--];
    s->what = *what.w;
    s->side = 2;
    s->volume = 0;
    sounds[first_sound].what = -1;
    t->routine = 0;
}
