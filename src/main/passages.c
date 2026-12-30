/* 0602C5B4: from one part of the game to the next: the title, and what comes before and after a round. */
#include "task.h"

typedef struct {
    long red, green, blue;              /* 00: now, 16.16 */
    long red_step, green_step, blue_step;
    short to_red, to_green, to_blue, left;
    char over;                          /* 20 */
} Fade;

typedef struct {
    short unknown_00[7], ramctl;
    long cycle_a0, cycle_a1, cycle_b0, cycle_b1;        /* 10 */
    short shown;                        /* 20: which planes are */
    char unknown_22[0xce];
    short order_f0, order_f2, order_f4, order_f6;
    short planes_f8, planes_fa, planes_fc, unknown_fe;
    char unknown_100[8];
    short unknown_108;
    char unknown_10a[8];
    short shifted;                      /* 112: which planes the second fade is for */
    char unknown_114[12];
} Registers;                            /* 288 bytes */

typedef struct {
    void (*routine)();
    long unknown_04[2];
    char unknown_0c, step, number, level;
    void *parent;                       /* 10 */
    long time;                          /* 14 */
    long chosen;                        /* 18 */
    long unknown_1c;
    void (*next)();                     /* 20 */
} Passage;

typedef struct { char c[8]; long unknown_08[2]; } Order;
typedef struct { short what; char side, volume; } Sound;
typedef struct { char unknown_00, unknown_01, unknown_02, last, first, done; char unknown_06[2]; long unknown_08; } Files;
typedef struct { long a, b, c; } Counts;
typedef struct { long shown, hidden, left, most; } Gauges;
typedef struct { long a[6]; } Switches;

extern Registers *registers, register_sets[2];
extern char changed, ram_06081D1A;
extern Fade ram_060825BC, ram_060825E0;
extern Sound sounds[32];
extern short last_sound, unpacking;
extern long round;
extern long ram_06082358;               /* buttons that are held */
extern long ram_06081DA0, ram_06084BA8, ram_06084BD0, ram_06084BD8, ram_06084BF0;
extern Files files;
extern Gauges ram_06082930;
extern Counts ram_06082940[8];          /* of each round */
extern Switches ram_0608239C;
extern long difficulty, frames_per_picture, invincible, extra_weapons_xyz, extra_weapons_abc, logo_a, logo_b;
extern long ram_06082390, ram_06084BBC, ram_06084BC0, ram_06084BCC, ram_06084BDC, ram_06084BE0, ram_06084BE4, ram_06084BEC;
extern short ram_0607FB9C;              /* the most it can have */
extern short ram_0607FB08;              /* the dragon's life */
extern void (*ram_06047F44[])();
typedef struct { char next; } Next;
extern Next ram_06047FE4[];             /* the round after each */

void *add_task(void *parent, void *routine);
void end_tasks_below(char level);
void add_command(Order *o);
void clear_text(void);
void load_program_files(int program);
void unpack_later(void *from, void *to);
void init_display_0602EA9C(void);
void fade_06028050(Fade *f, unsigned short from, unsigned short colour, int n);
void ram_06090000(Passage *t);          /* the program that was loaded */
void draw_sign_06004A06(int x, int y, long n);          /* a short there */
void take_back_buttons(void);
void play_ending();
void step_06024FB2();
void step_0602D890();
void ram_0602CBFA();
void ram_06004778();
void ram_0602BE14();
void ram_0602DB16();
void ram_0602E160();
void ram_0602E558();

/* the shift that a fade has come to, as a colour */
#define PART(n) (((n) >> 20) + 16)
#define NOW(f) (PART((f).blue) << 10 | PART((f).green) << 5 | PART((f).red) | 0x8000)

#pragma inline(play_sound)
static void play_sound(int what)
{
    Sound *s = &sounds[last_sound++];

    s->what = what;
    s->side = 0;
    s->volume = 127;
    sounds[last_sound].what = -1;
}

/* the title: what is chosen comes next, or the movie after a minute */
void step_title(Passage *t)
{
    long unused[3];

    switch (t->step) {
    case 0:
        ram_06084BD0 = 1;
        round = 1;
        end_tasks_below(t->level);
        if (1) play_sound(0);
        clear_text();
        add_task(t, ram_0602E558);
        fade_06028050(&ram_060825BC, 0xc210, 0xc210, 1);
        t->time = 3600;
        t->chosen = -1;
        t->step++;
    case 1:
        if (t->chosen >= 0) {
            t->next = ram_06047F44[t->chosen];
        } else {
            if (t->time-- <= 0) t->next = ram_0602BE14;
            else break;
        }
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0x8000, 60);
        t->step++;
    case 2:
        if (!ram_060825BC.over) break;
        end_tasks_below(t->level);
        t->routine = t->next;
        t->step = 0;
        break;
    }
}

/* 0602C73E: a round, from its start to its end */
void play_round(Passage *t)
{
    int i;
    long held;
    Counts *c;

    switch (t->step) {
    case 0:
        ram_06084BCC = 1;
        if (ram_06084BEC == 0) {
            c = ram_06082940;
            i = 7;
            do {
                c++;
                c->a = 0;
                c->b = 0;
                c->c = 0;
            } while (--i);
        }
        if (round != 1 || ram_06084BEC != 0) {
            t->step = 3;
            break;
        }
        t->step++;
    case 1:
        t->next = (void (*)())add_task(t, step_06024FB2);
        t->step++;
    case 2:
        if (((Passage *)t->next)->routine != 0) break;
        t->step++;
    case 3:
        ram_06081DA0 = frames_per_picture;
        ram_06084BD8 = 0;
        ram_06084BE4 = 0;
        ram_06084BE0 = 0;
        ram_06082930.shown = 0;
        ram_06082940[0].a = 0;
        ram_06082940[0].b = 0;
        ram_06082940[0].c = 0;
        files.unknown_08 = 10;
        load_program_files(round);
        init_display_0602EA9C();
        fade_06028050(&ram_060825BC, 0x8000, 0x8000, 1);
        fade_06028050(&ram_060825E0, 0x8000, 0x8000, 1);
        register_sets[0].shifted = register_sets[1].shifted = 8;
        t->step++;
    case 4:
        if (round != 7) unpack_later(*(void **)0x207204, (void *)0x25e06000);
        else unpack_later(*(void **)0x207208, (void *)0x25e06000);
        t->step++;
    case 5:
        if (unpacking != 0) break;
        if (round != 7) draw_sign_06004A06(31, 7, round);
        fade_06028050(&ram_060825E0, NOW(ram_060825E0), 0xc210, 60);
        t->step++;
    case 6:
        if (!ram_060825E0.over) break;
        if (files.last != files.done) break;
        files.unknown_08 = 1;
        ram_06090000(t);
        files.unknown_02 = 0;
        ram_0608239C.a[4] = 1;
        t->step++;
        break;
    case 7:
        take_back_buttons();
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0xc210, 60);
        t->step++;
    case 8:
        if (!ram_060825BC.over) break;
        t->time = 20;
        t->step++;
    case 9:
        if (t->time-- != 0) break;
        clear_text();
        register_sets[0].shifted = register_sets[1].shifted = 0;
        ram_0608239C.a[3] = 1;
        t->time = 18000;
        t->step++;
    case 10:
        held = ram_06082358;
        if (held & 4 && held & 1 && held & 2 && held & 0x800 && held & 0x8000) ram_0607FB08 = -1;
        if (t->time-- == 0) ram_06084BD8 = 1;
        if (ram_06084BE0 != 0) {
            t->step++;
        } else if (ram_06084BD8 != 0) {
            ram_06084BBC++;
            ram_0608239C.a[3] = 0;
            ram_0608239C.a[4] = 0;
            if (round == 7) {
                ram_06084BDC = 1;
                t->routine = play_ending;
                if (invincible == 0) {
                    if (ram_06084BC0 == 0 && ram_06084BBC == 7) {
                        if (difficulty == 1) extra_weapons_xyz = 1;
                        else if (difficulty == 2) extra_weapons_abc = 1;
                    }
                    if (difficulty == 2 && ram_0607FB08 == ram_0607FB9C) logo_a = 1;
                    if (ram_06082390 == 2 && ram_06084BBC == 7) logo_b = 1;
                }
            } else {
                t->routine = ram_0602CBFA;
            }
            t->step = 0;
            break;
        }
    case 11:
        if (ram_06084BE4 != 0) {
            ram_0608239C.a[3] = 0;
            ram_0608239C.a[4] = 0;
            t->routine = step_0602D890;
            t->step = 0;
        }
        break;
    }
}

void step_0602D4A6(Passage *t)
{
    Order o;

    switch (t->step) {
    case 0:
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0x8000, 60);
        t->step++;
    case 1:
        if (!ram_060825BC.over) break;
        end_tasks_below(t->level);
        add_task(t, ram_06004778);
        t->time = 300;
        t->step++;
    case 2:
        if (t->time-- != 0) break;
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0x8000, 60);
        t->step++;
    case 3:
        if (!ram_060825BC.over) break;
        o.c[0] = 13;
        o.c[2] = 0;
        o.c[3] = 0;
        o.c[4] = 0;
        o.c[5] = 0;
        o.c[6] = 0;
        o.c[7] = 0;
        add_command(&o);
        ram_06081D1A = 1;
        t->routine = ram_0602E160;
        t->step = 0;
        break;
    }
}

/* loads the round's other program and runs it until it is over or a button is pressed */
void step_0602D654(Passage *t)
{
    Order o;

    switch (t->step) {
    case 0:
        init_display_0602EA9C();
        if (ram_06082358 & 8) {
            t->step = 5;
            break;
        }
        t->time = ram_0607FB08;
        ram_06084BF0 = 1;
        ram_06084BD8 = 0;
        load_program_files(round | 8);
        ram_06090000(t);
        ram_06081D1A = 0;
        t->step++;
        break;
    case 1:
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0xc210, 60);
        t->step++;
    case 2:
        if (!ram_060825BC.over) break;
        t->step++;
    case 3:
        if (ram_06082358 & 8) ram_06084BD8 = 1;
        if (ram_06084BD8 == 0) break;
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0x8000, 60);
        t->step++;
    case 4:
        if (!ram_060825BC.over) break;
        ram_06084BF0 = 0;
        ram_0607FB08 = t->time;
        t->step++;
    case 5:
        end_tasks_below(t->level);
        o.c[0] = 13;
        o.c[2] = 0;
        o.c[3] = 0;
        o.c[4] = 0;
        o.c[5] = 0;
        o.c[6] = 0;
        o.c[7] = 0;
        add_command(&o);
        round = ram_06047FE4[round].next;
        t->routine = play_round;
        t->step = 3;
        break;
    }
}

void step_0602D890(Passage *t)
{
    Order o;

    switch (t->step) {
    case 0:
        registers->shown &= ~8;
        changed = 1;
        t->step++;
        break;
    case 1:
        t->step++;
        break;
    case 2:
        unpack_later(*(void **)0x20720c, (void *)0x25e06000);
        t->step++;
    case 3:
        if (unpacking != 0) break;
        fade_06028050(&ram_060825E0, 0xc210, 0xc210, 1);
        register_sets[0].shifted = register_sets[1].shifted = 8;
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0x8000, 60);
        registers->shown |= 8;
        changed = 1;
        t->step++;
    case 4:
        if (!ram_060825BC.over) break;
        ram_06081DA0 = 3;
        end_tasks_below(t->level);
        t->time = 20;
        t->step++;
    case 5:
        if (t->time-- != 0) break;
        o.c[0] = 13;
        o.c[2] = 0;
        o.c[3] = 0;
        o.c[4] = 0;
        o.c[5] = 0;
        o.c[6] = 0;
        o.c[7] = 0;
        add_command(&o);
        ram_06081D1A = 1;
        if (ram_06084BA8 != 0) {
            t->routine = ram_0602DB16;
            t->step = 0;
            break;
        }
        fade_06028050(&ram_060825E0, NOW(ram_060825E0), 0x8000, 60);
        t->step++;
    case 6:
        if (!ram_060825E0.over) break;
        register_sets[0].shifted = register_sets[1].shifted = 0;
        t->routine = ram_0602E160;
        t->step = 0;
        break;
    }
}
