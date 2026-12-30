/* 060250EC: the menu of the settings, and the one of the buttons; and pictures with their middle where they are put, from a list. */
#include "drawing.h"
#include "machine.h"

typedef struct {
    char x, y, z;                       /* 00 */
    long held, pressed, let_go;         /* 04, a bit for each button */
    long repeated, repeated_fast, tapped;       /* 10 */
    long held_on, tapped_twice;         /* 1C */
    long long_press, long_let_go;       /* 24: of the fire button */
    long both_pressed;                  /* 2C */
} Pad;

typedef struct {
    char c0, c1, c2, c3, c4, c5, c6, c7, c8;
    long buttons_12, buttons_16;        /* 0C */
    long unknown_14, unknown_18, unknown_1c;
    long unknown_20;
    long time;                          /* 24: the fire button's */
    long both_time;                     /* 28: since one of the two was pressed, or minus that */
    long repeats[32], fast_repeats[32], taps[32], holds[32];            /* 2C */
    long buttons[16];                   /* 22C: which does what */
    long kept_buttons[16];              /* 26C */
    Pad pads[16];                       /* 2AC: the last ones */
} Input;

typedef struct {
    void (*routine)();
    long unknown_04[2];
    char unknown_0c, step, number, level;
    void *parent;                       /* 10 */
    long unknown_14, place;             /* 14: the mark's */
    short at[2];                        /* 1C: the mark */
    long changed;                       /* 20: something that is kept */
    long kind, unknown_28, sound, shake, song, unknown_38;      /* 24: which of its values each line has */
    long buttons[8];                    /* 3C: what each does */
} Settings;

typedef struct { long a[6]; } Chosen;   /* the same by the number of the line */

enum { KIND, BUTTONS, SOUND, SHAKE, SONG, LEAVE };       /* the lines of the menu */

typedef struct {
    long red, green, blue;              /* 00: now, 16.16 */
    long red_step, green_step, blue_step;
    short to_red, to_green, to_blue, left;
    char over;                          /* 20 */
} Fade;

typedef struct {
    short unknown_00[7], ramctl;
    long cycle_a0, cycle_a1, cycle_b0, cycle_b1;        /* 10 */
    char unknown_20[0xc0];
    short kinds;                        /* E0 */
    char unknown_e2[14];
    short order_f0, order_f2, order_f4, order_f6;
    short planes_f8, planes_fa, planes_fc, unknown_fe;
    short mix_a, mix_b, mix_c, mix_d;   /* 100 */
    short unknown_108;
    char unknown_10a[8];
    short shifted;                      /* 112: which planes the second fade is for */
    char unknown_114[12];
} Registers;                            /* 288 bytes */

typedef struct { short what; char side, volume; } Sound;
typedef struct { long held, pressed, let_go, repeated; } Pressed;
typedef struct { char c[8]; long unknown_08[2]; } Order;
typedef struct { char unknown_00, unknown_01, unknown_02, last, first, done; } Files;

typedef struct { short colour, picture, at[2]; } Shown;
typedef struct { short colour, picture, x; } ShownInLine;
typedef struct { char unknown_00[28]; short at[2]; } Middle;
typedef struct {
    char unknown_00[13], step, unknown_0e[2];
    Middle *parent;                     /* 10 */
    unsigned long count;                /* 14 */
} Turner;

typedef struct { char x0, a, x1, b, x2, c, x3, d; } Smpc;
extern Input input;
extern Registers *registers;
extern char changed, ram_06081D1E;
extern unsigned char smpc_memory[4];
extern Files files;
extern Fade ram_060825BC;
extern char ram_06046210[];
extern Pressed ram_06082358;
extern Sound sounds[32];
extern short last_sound;
extern Registers register_sets[2];
extern Fade ram_060825E0;
extern char ram_06081D1A;
extern long ram_0604621C[];             /* songs to listen to */
extern char ram_0603E7B4[];
extern short ram_00237A0C[];            /* how high the mark is at each place */
extern short ram_00237A18[];            /* and in the menu of the buttons */
extern short ram_00237A2C[];
extern Shown ram_00237A3C[], ram_00237A7C[];            /* what is always there */
extern Shown *ram_00237B24[], *ram_00237B6C[], *ram_00237C04[], *ram_00237D28[], *ram_00237EB0[], *ram_00237EC8[];
extern ShownInLine *ram_00237DDC[];
extern long ram_00237EF8[];
extern short ram_0604624C[20];
extern long ram_00237EF0[], ram_00237F00[], ram_00237F0C[], ram_00237F2C[];

void queue_file(char *name, void *to);
int copy_later(void *from, void *to, int n);
void init_display_06004B8C(void);
void ram_06027ED0(void *from);
void fade_06028050(Fade *f, unsigned short from, unsigned short colour, int n);
void *add_task(void *parent, void *routine);
void step_06025C36(Turner *t);
void choose_settings(Settings *t);
void choose_buttons(Settings *t);
void draw_list(Shown *s);
void draw_line_of_pictures(ShownInLine *s, short y);
void draw_06025C88(int colour, int picture, short *at);
void keep_buttons(void);
void set_sound_mode(int mode);
void end_tasks_below(char level);
void add_task_list(void *parent, void *list);
void add_command(Order *o);
void step_title();
void find_settings(Settings *t);

/* the shift that a fade has come to, as a colour */
#define PART(n) (((n) >> 20) + 16)
#define NOW(f) (PART((f).blue) << 10 | PART((f).green) << 5 | PART((f).red) | 0x8000)

#define SMPC (*(volatile unsigned char *)0x2010001f)
#define BUSY (*(volatile unsigned char *)0x20100063)
#define TELL(what) { \
    while (BUSY & 1) ; \
    BUSY = 1; \
    SMPC = what; \
}

/* the next value or the one before, and round again */
#define TURN(n, most) { \
    if (ram_06082358.repeated & 128) { \
        if (++(n) > most) n = 0; \
    } \
    if (ram_06082358.repeated & 64) { \
        if (--(n) < 0) n = most; \
    } \
}

typedef struct { unsigned char a, b, c, d; } SmpcMemory;
typedef struct { char a; } One;
typedef struct { volatile char a; } VOne;
#pragma inline(play_sound)
static void play_sound(int what)
{
    Sound *s = &sounds[last_sound++];

    s->what = what;
    s->side = 0;
    s->volume = 127;
    sounds[last_sound].what = -1;
}

/* loads what the menu needs */
void start_options(Settings *t)
{
    switch (t->step) {
    case 0:
        queue_file(ram_06046210, (void *)0x25c28740);
        pictures = (Picture *)0x26c66c;
        copy_later((void *)0x236a00, (void *)0x25f00000, 0x800);
        init_display_06004B8C();
        registers->order_f0 = 0x607;
        registers->order_f2 = 0x707;
        registers->order_f4 = 0x707;
        registers->order_f6 = 0x707, changed = 1;
        ram_06027ED0((void *)0x237a00);
        registers->kinds = registers->kinds & ~0x3000 | 0x1000, changed = 1;
        registers->kinds = registers->kinds & ~0x700 | 0x600, changed = 1;
        {
            Registers *r = registers;

            r->mix_a = 16;
            r->mix_b = 0;
            r->mix_c = 0;
            r->mix_d = 0;
        }
        changed = 1;
        t->place = 5;
        t->at[0] = -168;
        t->at[1] = ram_00237A0C[t->place];
        t->unknown_14 = 0;
        find_settings(t);
        t->step++;
    case 1:
        if (files.last != files.done) break;
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0xc210, 60);
        add_task(t, step_06025C36);
        t->routine = choose_settings;
        t->step = 0;
        break;
    }
}

/* where the menu of the settings stands: which line each of them is on now */
void find_settings(Settings *t)
{
    unsigned long i, n;
    long mask;

    t->changed = 0;
    i = 0;
    while (input.unknown_20 != ram_00237EF0[i]) i++;
    t->kind = i;
    t->sound = (smpc_memory[2] & 2) >> 1;
    i = 0;
    while (ram_06081D1E != ram_00237F00[i]) i++;
    t->shake = i;
    n = t->song = 0;
    for (; n < 8; n++) {
        mask = ram_00237F0C[n];
        for (i = 0; i < 6; i++) {
            if (input.buttons[ram_00237F2C[i]] & mask) break;
        }
        t->buttons[n] = i;
    }
}

/* 0602537C: the menu */
void choose_settings(Settings *t)
{
    Order o;

    if (ram_06082358.pressed & 8) goto leave;
    if (ram_06082358.pressed & 6) {
        switch (t->place) {
        case BUTTONS:
            play_sound(11);
            t->routine = choose_buttons;
            t->at[0] = -106;
            t->place = 9;
            t->at[1] = ram_00237A18[9];
            fade_06028050(&ram_060825E0, 0xc210, 0xc210, 1);
            register_sets[0].shifted = register_sets[1].shifted = 1;
            fade_06028050(&ram_060825E0, 0xc210, 0xa94a, 10);
            return;
        case SONG:
            { Files *q = &files; q->unknown_01 = ram_0604621C[t->song]; }
            ram_06081D1A = 0;
            break;
        case LEAVE:
leave:
            if (t->changed != 0) {
                unsigned char *from = smpc_memory;
                char *to;

                set_imask(15);
                TELL(26)
                while (BUSY & 1) ;
                BUSY = 1;
                                {
                Smpc *s = (Smpc *)0x20100000;
                s->a = from[0];
                s->b = from[1];
                s->c = from[2];
                s->d = from[3];
                }
                SMPC = 23;
                while (BUSY & 1) ;
                TELL(25)
                set_imask(0);
            }
            end_tasks_below(t->level);
            add_task_list(t, ram_0603E7B4);
            (&files)->unknown_01 = 2;
            ram_06081D1A = 0;
            register_sets[0].shifted = register_sets[1].shifted = 0;
            fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0xc210, 60);
            t->routine = step_title;
            t->step = 0;
            break;
        }
    }
    if (ram_06082358.pressed & 1) {
        switch (t->place) {
        case SONG:
            ram_06081D1A = 1;
            break;
        }
    }
    if (ram_06082358.repeated & 0xc0) {
        long place = t->place;
        long *n = &((Chosen *)&t->kind)->a[place];

        switch (place) {
        case KIND:
            play_sound(10);
            TURN(*n, 1)
            if ((input.unknown_20 = ram_00237EF0[t->kind]) == 0) {
                input.buttons[4] = 16;
                input.buttons[5] = 32;
            } else {
                input.buttons[4] = 32;
                input.buttons[5] = 16;
            }
            keep_buttons();
            break;
        case SOUND:
            play_sound(10);
            TURN(*n, 1)
            ((SmpcMemory *)smpc_memory)->c = ((SmpcMemory *)smpc_memory)->c & ~2 | t->sound << 1;
            set_sound_mode(ram_00237EF8[t->sound]);
            t->changed = 1;
            break;
        case SHAKE:
            play_sound(10);
            TURN(*n, 2)
            ram_06081D1E = ram_00237F00[t->shake];
            o.c[0] = -128;
            o.c[2] = ram_06081D1E * 32;
            o.c[3] = ram_06081D1E * 32;
            o.c[4] = 0;
            o.c[5] = 0;
            o.c[6] = 0;
            o.c[7] = 0;
            add_command(&o);
            break;
        case SONG:
            play_sound(10);
            TURN(*n, 11)
            break;
        }
    }
    if (ram_06082358.repeated & 0x30) {
        play_sound(9);
        if (ram_06082358.repeated & 16) {
            if (--t->place < 0) t->place = 5;
        }
        if (ram_06082358.repeated & 32) {
            if (++t->place > 5) t->place = 0;
        }
        t->at[1] = ram_00237A0C[t->place];
    }
    draw_list(ram_00237A3C);
    draw_list(ram_00237B24[t->kind]);
    draw_list(ram_00237B6C[t->sound]);
    draw_list(ram_00237C04[t->shake]);
    draw_list(ram_00237D28[t->song]);
    draw_list(ram_00237EB0[t->place]);
}

/* 06025900: the menu of the buttons: what each of eight does; then back to the usual ones; then the way out */
void choose_buttons(Settings *t)
{
    unsigned long i, n;
    long mask;

    if (ram_06082358.pressed & 8) goto leave;
    if (ram_06082358.pressed & 6) {
        switch (t->place) {
        case 8:
            play_sound(10);
            t->buttons[0] = 0;
            t->buttons[1] = 0;
            t->buttons[2] = 0;
            t->buttons[3] = 3;
            t->buttons[4] = 4;
            t->buttons[5] = 5;
            t->buttons[6] = 1;
            t->buttons[7] = 2;
            break;
        case 9:
leave:
            play_sound(11);
            for (n = 0; n < 6; n++) {
                mask = 0;
                i = 0;
                do {
                    if (t->buttons[i] == n) mask |= ram_00237F0C[i];
                } while (++i < 8);
                input.buttons[ram_00237F2C[n]] = mask;
            }
            keep_buttons();
            t->routine = choose_settings;
            t->at[0] = -168;
            t->place = 1;
            t->at[1] = ram_00237A0C[1];
            fade_06028050(&ram_060825E0, 0xa94a, 0xc210, 10);
            return;
        }
    }
    if (ram_06082358.repeated & 0xc0) {
        long place = t->place;
        long *p = &t->buttons[place];

        switch (place) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
            play_sound(10);
            TURN(*p, 6)
        }
    }
    if (ram_06082358.repeated & 0x30) {
        play_sound(9);
        if (ram_06082358.repeated & 16) {
            if (--t->place < 0) t->place = 9;
        }
        if (ram_06082358.repeated & 32) {
            if (++t->place > 9) t->place = 0;
        }
        t->at[1] = ram_00237A18[t->place];
    }
    draw_list(ram_00237A7C);
    {
        long *b = t->buttons;
        short *y = ram_00237A2C;
        long left = 8;

        while (left--) draw_line_of_pictures(ram_00237DDC[*b++], *y++);
    }
    draw_list(ram_00237EC8[t->place]);
}

/* a list of them ends with a negative number */
void draw_list(Shown *s)
{
    while (s->colour >= 0) {
        draw_06025C88(s->colour, s->picture, s->at);
        s++;
    }
}

void draw_line_of_pictures(ShownInLine *s, short y)
{
    short at[2];

    while (s->colour >= 0) {
        at[0] = s->x;
        at[1] = y;
        draw_06025C88(s->colour, s->picture, at);
        s++;
    }
}

void step_06025C36(Turner *t)
{
    unsigned long n;

    switch (t->step) {
    case 0:
        t->count = 0;
        t->step++;
    case 1:
        draw_06025C88(256, ram_0604624C[t->count], t->parent->at);
        if (++t->count >= 20) t->count = 0;
        break;
    }
}

void draw_06025C88(int colour, int picture, short *at)
{
    Command *c = drawn.command++;
    Picture *p;
    Entry *n;

    c->control = 0x1000;
    c->mode = colour == 128 || colour == 0x4080 ? 128 : 160;
    c->colour = colour;
    p = &pictures[picture];
    c->address = p->address;
    c->size = p->size;
    c->xa = at[0];
    c->ya = -at[1];
    drawn.last = ((long)c - COMMANDS) >> 3;
    drawn.commands++;
    n = drawn.next;
    n->depth = 0;
    n->first = drawn.last;
    n->last = drawn.last;
    drawn.next++;
    drawn.count++;
}
