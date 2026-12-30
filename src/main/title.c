/* 06024F48: the movies before the title */
#include "task.h"

typedef struct { void *file, *pcm; long samples; } Stream;

extern char ram_060461BC[], ram_060825BC[];
extern Stream ram_0604CF34;
extern long ram_060455F8[];
extern char ram_0604530C[];
void set_display(long *options);
void set_display_1(long *options);
void unpack_later(void *from, void *to);
int copy_later(void *from, void *to, int n);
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
