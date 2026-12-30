/* 0602E93C: the title: words that come and go; and 06024F48: the movie before it */
#include "task.h"

typedef struct {
    Task *task[3];
    char unknown_0c, step, unknown_0e[6];
    long time;                          /* 14 */
    long shown;                         /* 18 */
} Words;

typedef struct { void *file, *pcm; long samples; } Stream;

typedef struct {
    short unknown_00[7], ramctl;
    long cycle_a0, cycle_a1, cycle_b0, cycle_b1;        /* 10 */
    char unknown_20[0xd0];
    short order_f0, order_f2, order_f4, order_f6;
    short planes_f8, planes_fa, planes_fc;
} Registers;

extern Registers *registers;
extern char changed;
extern unsigned short text_base;
extern long text_x, text_y;
extern char ram_060481B1[], ram_060461BC[], ram_060825BC[];
extern Stream ram_0604CF34;
extern long ram_060455F8[];
extern char ram_0604530C[];
void set_display(long *options);
void ram_060299A6(long *options);
void unpack_later(void *from, void *to);
int copy_later(void *from, void *to, int n);
int print_high_line(char *s);
typedef struct { char *name; long with; } MovieOf;
typedef struct {
    void (*routine)();
    long unknown_04[2];
    char unknown_0c, step, unknown_0e[6];
    long now;                           /* 14 */
} Movies;
extern MovieOf ram_060461C8[3];
extern long ram_06082358;
void load_pictures(void);
void step_0601E9DA(Movies *t);
void *add_task(void *parent, void *routine);
void init_registers(void);
void init_text(int plane);
void init_movie_display(void);
void open_stream(Stream *s, char *name);
int play_stream(Stream *s);
void close_stream(Stream *s);
void fade_06028050(void *to, unsigned short from, unsigned short colour, int n);

void step_06024F48(Task *t)
{
    Stream *s = &ram_0604CF34;

    switch (t->step) {
    case 0:
        init_movie_display();
        fade_06028050(ram_060825BC, 0xc210, 0xc210, 1);
        open_stream(s, ram_060461BC);
        t->step++;
        break;
    case 1:
        if (play_stream(s)) break;
        close_stream(s);
        fade_06028050(ram_060825BC, 0x8000, 0x8000, 1);
        t->routine = 0;
        break;
    }
}

/* 06024FB2: three movies, until a button is pressed */
void step_06024FB2(Movies *t)
{
    Stream *s = &ram_0604CF34;
    MovieOf *m;
    Movies *b;

    switch (t->step) {
    case 0:
        if (ram_06082358 & 8) {
            t->routine = 0;
            break;
        }
        init_movie_display();
        load_pictures();
        fade_06028050(ram_060825BC, 0xc210, 0xc210, 1);
        t->now = 0;
        t->step++;
    case 1:
        m = &ram_060461C8[t->now];
        open_stream(s, m->name);
        b = add_task(t, step_0601E9DA);
        b->now = m->with;
        t->step++;
        break;
    case 2:
        if (ram_06082358 & 8) {
            close_stream(s);
            fade_06028050(ram_060825BC, 0x8000, 0x8000, 1);
            t->routine = 0;
            break;
        }
        if (play_stream(s)) break;
        close_stream(s);
        if (++t->now == 3) {
            fade_06028050(ram_060825BC, 0x8000, 0x8000, 1);
            t->routine = 0;
            break;
        }
        t->step = 1;
        break;
    }
}

void step_0602E93C(Words *t)
{
    switch (t->step) {
    case 0:
        t->shown = 1;
        t->step++;
    case 1:
        text_base = 0xe000;
        text_x = 13;
        text_y = 23;
        print_high_line(ram_060481B1 + (char)((char)t->shown * 20));
        t->time = 4;
        t->step++;
    case 2:
        if (t->time--) break;
        t->shown ^= 1;
        t->step = 1;
        break;
    }
}

void init_display_0602EA9C(void)
{
    init_registers();
    registers->cycle_a0 = 0xff37ffff, changed = 1;
    init_text(3);
    registers->order_f0 = 0x707;
    registers->order_f2 = 0x707;
    registers->order_f4 = 0x707;
    registers->order_f6 = 0x707, changed = 1;
    registers->planes_f8 = 0;
    registers->planes_fa = 0x700;
    registers->planes_fc = 0, changed = 1;
}

void init_display_06015B80(void)
{
    init_registers();
    registers->ramctl = registers->ramctl & ~0x300, changed = 1;
    registers->cycle_a0 = 0x0fffffff, changed = 1;
    (&registers->cycle_a0)[2] = 0x44ffffff, changed = 1;
    set_display(ram_060455F8);
    ram_060299A6(ram_060455F8);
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
