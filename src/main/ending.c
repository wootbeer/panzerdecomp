/* 060151B0: the endings: the movies, and the pictures and names after them. */
#include "drawing.h"
#include "task.h"

typedef struct { void *file, *pcm; long samples; } Stream;

typedef struct {
    short unknown_00[7], ramctl;
    long cycle_a0, cycle_a1, cycle_b0, cycle_b1;        /* 10 */
    char unknown_20[0xd0];
    short order_f0, order_f2, order_f4, order_f6;
    short planes_f8, planes_fa, planes_fc, unknown_fe;
    char unknown_100[8];
    short unknown_108;
    char unknown_10a[8];
    short shifted;                      /* 112: which planes the second fade is for */
    char unknown_114[12];
} Registers;                            /* 288 bytes */

typedef struct {
    long red, green, blue;              /* 00: now, 16.16 */
    long red_step, green_step, blue_step;
    short to_red, to_green, to_blue, left;
    char over;                          /* 20 */
} Fade;

typedef struct { short x0, y0, x1, y1, x2, y2, x3, y3; } Corners;

typedef struct {
    long picture;                       /* 00: packed; 0: the one before stays; less: the end */
    TaskRoutine with;                   /* what moves it */
    short wait, show;                   /* 08 */
    void *map;                          /* 0C: the names */
} Slide;

typedef struct {
    TaskRoutine routine;
    long unknown_04[2];
    char unknown_0c, step, number, level;
    Task *parent;
    Slide *slide;                       /* 14 */
    long time;                          /* 18 */
    short at[8];                        /* 1C: corners */
} Ending;

typedef struct { char c[8]; long unknown_08[2]; } Order;

#define SHORT(t, n) (*(short *)((char *)(t) + (n)))
#define LONG(t, n) (*(long *)((char *)(t) + (n)))

extern Registers *registers, register_sets[2];
extern char changed, ram_06081D1A;
typedef struct { char unknown_00, kept; } Kept;
extern Kept files;
extern Fade ram_060825BC, ram_060825E0;
extern Stream ram_0604CF34;
extern long ram_0604CF20, ram_0604CF3C, ram_06081DA0;
extern long invincible, frames_per_picture;
extern long ram_060455F8[];
extern char ram_0604530C[], ram_060455D4[], ram_060455E0[], ram_060455EC[], ram_0604550C[], ram_0604552C[], ram_0604554C[];
extern Picture ram_060455BC[];
extern Slide ram_060451DC[];

void init_registers(void);
void set_display(long *options);
void set_display_1(long *options);
void unpack_later(void *from, void *to);
void unpack_0601DEB4(long from, void *to);
int copy_later(void *from, void *to, int n);
void copy_words(void *from, void *to, int n);
void load_file(char *name, void *to);
Task *add_task(void *parent, TaskRoutine routine);
void end_tasks_below(char level);
void add_command(Order *o);
void init_movie_display(void);
void open_stream(Stream *s, char *name);
int play_stream(Stream *s);
void close_stream(Stream *s);
void fade_06028050(Fade *f, unsigned short from, unsigned short colour, int n);
void set_maps(int plane, void *a, void *b, void *c, void *d);
void step_0601EAEC(Task *t);
void ram_0602BE14(Task *t);
void ram_0602E160(Task *t);
void init_display_06015B80(void);
void show_names(Ending *t);

/* the shift that a fade has come to, as a colour */
#define PART(n) (((n) >> 20) + 16)
#define NOW(f) (PART((f).blue) << 10 | PART((f).green) << 5 | PART((f).red) | 0x8000)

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

void play_ending(Ending *t)
{
    Stream *s = &ram_0604CF34;
    Order o;

    switch (t->step) {
    case 0:
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0x8000, 60);
        t->step++;
    case 1:
        if (!ram_060825BC.over) break;
        end_tasks_below(t->level);
        o.c[0] = 13;
        o.c[2] = 0;
        o.c[3] = 0;
        o.c[4] = 0;
        o.c[5] = 0;
        o.c[6] = 0;
        o.c[7] = 0;
        add_command(&o);
        ram_06081D1A = 1;
        if (invincible != 0) {
            t->routine = ram_0602E160;
            t->step = 0;
            return;
        }
        init_movie_display();
        fade_06028050(&ram_060825BC, 0xc210, 0xc210, 1);
        open_stream(s, ram_060455D4);
        t->step++;
        break;
    case 2:
        if (play_stream(s)) break;
        close_stream(s);
        fade_06028050(&ram_060825BC, 0x8000, 0x8000, 1);
        t->routine = (TaskRoutine)show_names;
        t->step = 0;
        break;
    }
}

/* after the hard rounds: another movie, and a picture over it */
void play_hard_ending(Ending *t)
{
    Stream *s = &ram_0604CF34;
    Registers *r = register_sets;

    switch (t->step) {
    case 0:
        if (invincible != 0 || frames_per_picture == 2) {
            t->routine = ram_0602BE14;
            t->step = 0;
            return;
        }
        copy_later(ram_0604550C, (void *)0x25f00000, 16);
        copy_words((void *)0x230950, (void *)0x25c28740, 0xa70);
        init_movie_display();
        open_stream(s, ram_060455E0);
        fade_06028050(&ram_060825BC, 0x8000, 0x8000, 1);
        fade_06028050(&ram_060825E0, 0x8000, 0x8000, 1);
        r[0].shifted = r[1].shifted = 3;
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0xc210, 60);
        t->step++;
    case 1:
        play_stream(s);
        ram_0604CF20 = 0;
        if (!ram_060825BC.over) break;
        t->step++;
        break;
    case 2:
        play_stream(s);
        ram_0604CF20 = 0;
        if (ram_0604CF3C <= 9000) break;
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0x8000, 60);
        t->step++;
        break;
    case 3:
        play_stream(s);
        ram_0604CF20 = 0;
        if (!ram_060825BC.over) break;
        copy_words((void *)0x231e30, (void *)0x25c28740, 0xf80);
        pictures = ram_060455BC;
        copy_later(ram_0604552C, (void *)0x25f00000, 16);
        ((Ending *)add_task(t, step_0601EAEC))->slide = (Slide *)ram_0604554C;
        r[0].shifted = r[1].shifted = 64;
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0xc210, 60);
        t->step++;
        return;
    case 4:
        if (play_stream(s)) return;
        close_stream(s);
        r[1].shifted = 0;
        r[0].shifted = 0;
        fade_06028050(&ram_060825BC, 0x8000, 0x8000, 1);
        t->routine = ram_0602BE14;
        t->step = 0;
        return;
    }
    {
        Drawn *d = &drawn;
        Command *c = d->command++;

        c->control = 0x1000;
        c->mode = 128;
        c->colour = 0;
        c->address = 0x50e8;
        c->size = 0x2524;
        c->xa = -148;
        c->ya = -20;
        d->last = ((long)c - COMMANDS) >> 3;
        d->commands++;
        add_entry(d, 0);
    }
}

/* 060156A2: the pictures, one after another, with who made the game */
void show_names(Ending *t)
{
    long p;

    switch (t->step) {
    case 0:
        init_display_06015B80();
        load_file(ram_060455EC, (void *)0x280000);
        register_sets[0].shifted = register_sets[1].shifted = 1;
        fade_06028050(&ram_060825E0, 0x8000, 0x8000, 1);
        ram_06081DA0 = 1;
        t->slide = ram_060451DC;
        t->step++;
        register_sets[0].unknown_108 = register_sets[1].unknown_108 = 0;
        {
            Kept *k = &files;

            k->kept = 15;
        }
        ram_06081D1A = 0;
    case 1:
        if ((p = t->slide->picture) != 0) {
            if (p < 0) {
                { short n = 0; register_sets[1].shifted = n; register_sets[0].shifted = n; }
                ram_06081DA0 = 3;
                t->routine = ram_0602E160;
                t->step = 0;
                return;
            }
            unpack_0601DEB4(p, (void *)0x25c28740);
            t->at[0] = t->at[6] = -176;
            t->at[2] = t->at[4] = 175;
            t->at[1] = t->at[3] = 112;
            t->at[5] = t->at[7] = -111;
            fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0xc210, 60);
        }
        t->step++;
    case 2:
        if (!ram_060825BC.over) break;
        t->time = t->slide->wait;
        t->step++;
    case 3:
        if (t->time-- != 0) break;
        {
            Slide *s = t->slide;

            if (s->with != 0) add_task(t, s->with);
            t->time = s->show;
            set_maps(0, s->map, 0, 0, 0);
        }
        changed = 1;
        fade_06028050(&ram_060825E0, NOW(ram_060825E0), 0xc210, 60);
        t->step++;
    case 4:
        if (!ram_060825E0.over) break;
        t->step++;
    case 5:
        if (t->time-- != 0) break;
        fade_06028050(&ram_060825E0, NOW(ram_060825E0), 0x8000, 60);
        if ((++t->slide)->picture != 0) fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0x8000, 60);
        t->step++;
    case 6:
        if (!ram_060825E0.over) break;
        t->step = 1;
        break;
    }
    {
        Drawn *d = &drawn;
        Command *c = d->command++;

        c->control = 0x1002;
        c->mode = 40;
        c->address = 0x50e8;
        c->size = 0x2ce0;
        c->xa = t->at[0];
        c->ya = -t->at[1];
        c->xb = t->at[2];
        c->yb = -t->at[3];
        c->xc = t->at[4];
        c->yc = -t->at[5];
        c->xd = t->at[6];
        c->yd = -t->at[7];
        d->last = ((long)c - COMMANDS) >> 3;
        d->commands++;
        add_entry(d, 0);
    }
}

/* the ones that move a picture's edges: it seems to turn */
void step_06015AC8(Task *t)
{
    Corners *p = (Corners *)&SHORT(t->parent, 28);
    short *q;

    switch (t->step) {
    case 0:
        LONG(t, 20) = 32;
        t->step++;
    case 1:
        if (LONG(t, 20)-- == 0) t->routine = 0;
        q = &p->x0;
        p->x1 -= 5;
        q[4] -= 5;
        q[3] -= 2;
        q[5] += 2;
    }
}

void step_06015B26(Task *t)
{
    Corners *p = (Corners *)&SHORT(t->parent, 28);
    short *q;

    switch (t->step) {
    case 0:
        LONG(t, 20) = 32;
        t->step++;
    case 1:
        if (LONG(t, 20)-- == 0) t->routine = 0;
        q = &p->x0;
        p->x3 += 5;
        q[0] += 5;
        q[1] -= 2;
        q[7] += 2;
    }
}

void init_display_06015B80(void)
{
    init_registers();
    registers->ramctl = registers->ramctl & ~0x300, changed = 1;
    registers->cycle_a0 = 0x0fffffff, changed = 1;
    (&registers->cycle_a0)[2] = 0x44ffffff, changed = 1;
    set_display(ram_060455F8);
    set_display_1(ram_060455F8);
    unpack_later((void *)0x2864c6, (void *)0x25e00000);
    unpack_later((void *)0x280000, (void *)0x25e40000);
    copy_later(ram_0604530C, (void *)0x25f00000, 256);
    registers->order_f0 = 0x707;
    registers->order_f2 = 0x707;
    registers->order_f4 = 0x707;
    registers->order_f6 = 0x707, changed = 1;
    registers->planes_f8 = 7;
    registers->planes_fa = 0;
    registers->planes_fc = 0, changed = 1;
}
