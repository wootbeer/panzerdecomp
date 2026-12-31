/* 060A78F0: what happens along the way, started by the lists of the episode: fades, files, the sky, music. */
#include "task.h"
#define TASK \
    TaskRoutine routine; \
    Task *next; \
    void *memory; \
    char is_over, step, unknown_0e[2]; \
    Task *parent;
typedef struct { signed char time, unknown_01[7]; } Moment;
typedef struct {
    signed char state, unknown_01, count, left, now, unknown_05;
    unsigned short mode, colour;        /* 06 */
    short unknown_0a;
    Moment *moments;                    /* 0C */
    long unknown_10;
} Moving;
typedef struct {
    TASK
    long at[3];                         /* 14 */
    char unknown_20[44];
    Moving moving;                      /* 4C */
} Puff;
typedef struct {                        /* a line that sweeps over the picture */
    TASK
    short unknown_14, now;
    long *from;                         /* 18 */
    long at[3];                         /* 1C */
} Sweep;
typedef struct { short x, y; } Pixel;
typedef struct { TaskRoutine routine; void *with; } Start;
typedef struct { void *from; long to, size; } Load;
typedef struct { TASK Load *load; } Loading;
typedef struct { TASK Start *list; } Starting;
typedef struct {
    short wait, plane;                  /* 00 */
    Start *list;                        /* 04 */
    short from, to, pictures;           /* 08 */
    short pause;                        /* 0E */
    short back_from, back_to, back_pictures; /* 10 */
} Change;
typedef struct { TASK Change *change; short wait; } Changing;
typedef struct { char unknown_00[172]; unsigned long table; char unknown_b0[98]; short plane, unknown_114[6]; } Registers;
typedef struct { char unknown_00[72]; short flags, life; long speed; } Way;
typedef struct { long unknown_00[4], busy; } Going;
/* the lines' table of colours: one colour, for all of them */
#define LINE_COLOUR(c) *(short *)0x25e25002 = c, registers->table = registers->table & 0xfff80000 | 0x12801;
extern Registers register_sets[2], *registers;
extern char ram_060825E0[];
extern short unpacking;
extern short ram_0607FBBC;
extern long ram_06049F30[];
extern Going ram_06049F20;
extern Way ram_0607CF48;
typedef long Matrix[12];
extern Matrix *top_matrix;
extern Moment ram_060CB274[], ram_060CB314[];
extern short ram_060CB334[];
extern long ram_060CBA3C[], ram_060CBA48[];
extern char ram_060CBA54[];
Task *add_task(void *parent, void *routine);
void transform_0601F2BC(long *v, long *to, Matrix *m);
int see_point(long *at, short *to);
void draw_line(Pixel *ends, int how, unsigned short colour);
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *at);
int next_picture(Moving *m);
void draw_moving_nearer(Moving *m, long depth);
void copy_later(void *from, void *to, int n);
void unpack_later(void *from, void *to);
void copy_bytes(void *from, void *to, int n);
void copy_words(void *from, void *to, int n);
void fade_06028050(void *to, short from, short colour, short n);
void set_display_4(long *options);
void queue_file(char *name, void *to);
int start_song(int n, int how);
void step_060A790A(Sweep *t);

void add_060A78F0(Task *t, long *from)
{
    Sweep *s = (Sweep *)add_task(t, step_060A790A);

    s->from = from;
}

void step_060A790A(Sweep *t)
{
    Pixel seen;
    struct { Pixel a, b; } l;

    if (t->parent->routine == 0) {
        t->routine = 0;
        return;
    }
    transform_0601F2BC(t->from, t->at, top_matrix);
    switch (t->step) {
    case 0:
        t->step++;
    case 1:
        if (see_point(t->at, &seen.x)) {
            l.a.x = (seen.x + 176) * t->now / 16 - 176;
            l.a.y = 112;
            l.b.x = l.a.x;
            l.b.y = -112;
            draw_line(&l.a, 0, 0xa11f);
        }
        if (++t->now >= 16) t->step++;
        break;
    case 2:
        t->routine = 0;
        break;
    case 3:
        break;
    }
}

#define START(m, list, n, m_, c) { \
    (m)->moments = list; \
    (m)->count = n; \
    (m)->left = (list)->time; \
    (m)->now = 0; \
    (m)->mode = m_; \
    (m)->colour = c; \
    (m)->unknown_01 = 0; }

void step_060A79D4(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;

    switch (t->step) {
    case 0:
        START(m, ram_060CB274, 15, 139, 0xf024)
        t->step++;
    case 1:
        push_matrix();
        translate_top(at);
        draw_moving_nearer(m, 0);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}

void step_060A7A6E(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;

    switch (t->step) {
    case 0:
        START(m, ram_060CB314, 4, 139, 0xf16c)
        t->step++;
    case 1:
        push_matrix();
        translate_top(at);
        draw_moving_nearer(m, 0);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}

void set_two(Task *t)
{
    ram_0607FBBC = 2;
    t->routine = 0;
}

void set_one(Task *t)
{
    ram_0607FBBC = 1;
    t->routine = 0;
}

void copy_colours(Loading *t)
{
    Load *l = t->load;

    copy_later(l->from, (void *)(0x25f00000 + (l->to << 9)), 256);
    t->routine = 0;
}

void unpack_one(Loading *t)
{
    Load *l = t->load;

    unpack_later(l->from, (void *)l->to);
    t->routine = 0;
}

void copy_one(Loading *t)
{
    Load *l = t->load;

    copy_bytes(l->from, (void *)l->to, l->size);
    t->routine = 0;
}

/* everything fades to one colour, what is listed happens, and it comes back */
void change_scene(Changing *t)
{
    Change *c = t->change;
    Starting *n;

    switch (t->step) {
    case 0:
        ram_06049F20.busy = 0;
        t->wait = c->wait;
        t->step++;
    case 1:
        if (--t->wait <= 0) t->step++;
        break;
    case 2:
        register_sets[0].plane = register_sets[1].plane = c->plane;
        fade_06028050(ram_060825E0, c->from, c->to, c->pictures);
        t->wait = c->pictures / 3;
        t->step++;
    case 3:
        if (--t->wait <= 0) t->step++;
        break;
    case 4:
        ram_06049F20.busy = 1;
        while (c->list->routine) {
            n = (Starting *)add_task(t, c->list->routine);
            n->list = c->list->with;
            c->list++;
        }
        t->step++;
        break;
    case 5:
        t->wait = c->pause;
        t->step++;
    case 6:
        if (--t->wait <= 0 && (unpacking == 0) == 1) t->step++;
        break;
    case 7:
        fade_06028050(ram_060825E0, c->back_from, c->back_to, c->back_pictures);
        t->wait = c->back_pictures / 3;
        t->step++;
    case 8:
        if (--t->wait <= 0) t->step++;
        break;
    case 9:
        register_sets[0].plane = register_sets[1].plane = 0;
        t->routine = 0;
        break;
    }
}

void show_060A7D8A(Task *t)
{
    set_display_4(ram_060CBA3C);
    LINE_COLOUR(0x2d05)
    t->routine = 0;
}

void show_060A7DDC(Task *t)
{
    set_display_4(ram_060CBA48);
    LINE_COLOUR(0x5e92)
    t->routine = 0;
}

void end_060A7E10(Task *t)
{
    Way *w = &ram_0607CF48;

    w->flags |= 1;
    w->life = 144;
    t->routine = 0;
}

void rush_060A7E2A(Task *t)
{
    Way *w = &ram_0607CF48;

    switch (t->step) {
    case 0:
        w->flags |= 4;
        w->speed = 0x7f00;
        t->step++;
        t->unknown_0c = 3;
        break;
    case 1:
        if (--t->unknown_0c <= 0) {
            w->flags &= -5;
            t->routine = 0;
        }
    default:
        break;
    }
}

void start_listed(Starting *t)
{
    Start *s;
    Starting *n;

    if (ram_06049F30[0] != 0) {
        s = t->list;
        if (s) {
            while (s->routine) {
                n = (Starting *)add_task(t, s->routine);
                n->list = s->with;
                s++;
            }
        }
        t->routine = 0;
        ram_06049F30[0] = 0;
    }
}

void copy_060A7EF4(Task *t)
{
    copy_words(ram_060CB334, (void *)0x25c793a0, 32);
    t->routine = 0;
}

void step_060A7F10(Task *t)
{
    queue_file(ram_060CBA54, (void *)0x25a26e90);
    start_song(2, 4);
    t->routine = 0;
}
