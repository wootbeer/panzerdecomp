/* 0602BDF4: from one part of the game to the next: the title, and what comes before and after a round. */
/* compiler: PEP_OLD_POOL=287 */
#include "task.h"
#include "drawing.h"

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
    char unknown_22[0x8a];
    long shown_from;                    /* AC */
    char unknown_b0[0x30];
    short kinds;                        /* E0 */
    char unknown_e2[10];
    short sides;                        /* EC */
    short unknown_ee;
    short order_f0, order_f2, order_f4, order_f6;
    short planes_f8, planes_fa, planes_fc, unknown_fe;
    short mix_a, mix_b, mix_c, mix_d;   /* 100 */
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
    void (*next)();                     /* 20: or a task that is waited for */
} Passage;

typedef struct {
    void (*routine)();
    long unknown_04[2];
    char unknown_0c, step, number, level;
    void *parent;                       /* 10 */
    long time;                          /* 14: or what is counted up */
    long total;                         /* 18: in thousandths; then the credits won */
    long shine;                         /* 1C: the colour of what shines */
    long y;                             /* 20 */
} Results;

typedef struct { char c[8]; long unknown_08[2]; } Order;
typedef struct { void *file, *pcm; long samples; } Stream;
typedef struct { short what; char side, volume; } Sound;
typedef struct { char unknown_00, unknown_01, unknown_02, last, first, done; char unknown_06[2]; long unknown_08; } Files;
typedef struct { long a, b, c; } Counts;
typedef struct { long shown, hidden, left, most; } Gauges;
typedef struct { long a[6]; } Switches;
typedef struct {
    Task *task[3];
    char unknown_0c, step, unknown_0e[6];
    long time;                          /* 14 */
    long shown;                         /* 18 */
} Words;

typedef struct {
    void (*routine)();
    long unknown_04[2];
    char unknown_0c, step, number, level;
    Passage *parent;                    /* 10 */
    long time;                          /* 14 */
    long bright;                        /* 18: what is chosen, now: it blinks */
    long place;                         /* 1C: 1: the options */
    unsigned long difficulty;           /* 20 */
} Choosing;

typedef struct { char *name; char x, y; short unknown_06; } Item;
typedef struct { char next; } Next;
typedef struct { short least, x; char *name; } Rank;     /* least: thousandths */
typedef struct { short at[8]; void (*next)(); } Choice;  /* its mark's corners, and what follows */

extern Registers *registers, register_sets[2];
extern char changed, ram_06081D1A;
extern Fade ram_060825BC, ram_060825E0;
extern Sound sounds[32];
extern short last_sound, unpacking;
extern long round;
extern long ram_06082358;               /* buttons that are held */
extern long ram_06081DA0, ram_06084BA8, ram_06084BD0, ram_06084BD8, ram_06084BF0;
extern Files files;
extern char ram_06086D19, ram_06086D1B;
extern Gauges ram_06082930;
extern Counts ram_06082940[8];          /* of each round */
extern Switches ram_0608239C;
extern long difficulty, frames_per_picture, invincible, extra_weapons_xyz, extra_weapons_abc, logo_a, logo_b;
extern long ram_06082390, ram_06084BBC, ram_06084BC0, ram_06084BCC, ram_06084BDC, ram_06084BE0, ram_06084BE4, ram_06084BEC;
extern long ram_06082364;               /* and again and again while held */
extern long ram_0608235C;               /* pressed just now */
extern long ram_06082394, ram_06082398, ram_06084BB4, ram_06084BC4, ram_06084BC8, ram_06084BD4;
extern long rider_only;
extern short dragon_only;
extern long text_x, text_y;
extern unsigned short text_base;
extern Stream ram_0604CF34;
extern Next ram_06047F3C[];             /* the round that is shown after each */
extern unsigned short ram_06047F4C[];
extern char ram_06047F5C[], ram_06047F68[], ram_06047F74[], ram_06047F80[], ram_06047F9C[], ram_06047FA4[], ram_06047FB8[];
extern char ram_06047FBC[], ram_06047FC0[], ram_06047FD0[], ram_06047FEC[];
extern char ram_0603E7B4[];
extern Choice ram_06047FF8[2];
extern long ram_06048020[];
extern char ram_0604802C[], ram_06048038[], ram_06048044[], ram_060480D8[], ram_060480EC[], ram_060480F4[], ram_06048114[];
extern Rank ram_06048048[];
extern Item ram_06048148[3][2];         /* by difficulty: its name, and the options */
extern long ram_06048178[3];            /* credits */
extern short ram_06048184[2];  /* colours: not chosen, chosen */
extern char ram_06048188[], ram_06048198[], ram_060481A4[];
extern long rolling_mode;
extern long dragon_only_open;
extern char plane, ram_060481B1[];
extern short ram_0607FB9C;              /* the most it can have */
extern short ram_0607FB08;              /* the dragon's life */
extern void (*ram_06047F44[])();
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
void usual_buttons(void);
void add_task_list(void *parent, void *list);
void close_stream(Stream *s);
void end_when_quiet(Task *t);
int start_song(int n, int how);
void step_title();
void step_0601ECD0();
void step_06024F48();
void step_0602D4A6();
void step_0602D654();
void step_0602E93C(Words *t);
void init_registers(void);
void init_text(int plane);
int print_line(char *s);
int print_high_line(char *s);
int print_060274F4(char *s, ...);
int ram_0602788A(char *s, ...);
void play_ending();
void step_06024FB2();
void step_0602D890();
void show_results();
void ram_06004778();
void step_opening();
void ask_to_continue();
void show_rank();
void play_round();
void play_hard_ending();
void ram_06027ED0(long *options);
void set_plane_place(long x, long y);
void choose_difficulty(Choosing *t);
void check_hidden_codes();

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

void stop_0602BDF4(void)
{
    ram_0608239C.a[0] = 0;
    ram_0608239C.a[1] = 0;
    ram_0608239C.a[2] = 0;
    ram_0608239C.a[3] = 0;
    ram_0608239C.a[4] = 0;
    ram_0608239C.a[5] = 0;
    ram_06084BC8 = 0;
    start_song(0, 0);
}

/* 0602BE14: what goes on until a button is pressed: movies, the title, and rounds that play themselves */
void step_opening(Passage *t)
{
    Order o;

again:
    switch (t->step) {
    case 0:
        ram_06084BCC = 0;
        ram_06084BD0 = 0;
        ram_06084BEC = 0;
        ram_06084BF0 = 1;
        ram_06084BD4 = 0;
        ram_06084BB4 = 1;
        ram_06084BDC = 0;
        ram_06084BBC = 0;
        ram_06084BC0 = 0;
        rider_only = 0;
        dragon_only = 0;
        if (ram_06084BC8 != 0) {
            t->step = 5;
            goto again;
        }
        ram_06084BC8 = 1;
        if (ram_06084BC4 != 0) {
            t->step = 12;
            goto again;
        }
        ram_06084BC4 = 1;
        t->step++;
    case 1:
        t->next = (void (*)())add_task(t, step_0601ECD0);
        t->step++;
    case 2:
        if (((Passage *)t->next)->routine != 0) break;
        t->step++;
    case 3:
        t->next = (void (*)())add_task(t, step_06024FB2);
        t->step++;
    case 4:
        if (((Passage *)t->next)->routine != 0) break;
        t->step = 12;
        goto again;
    case 5:
        ram_06084BD8 = 0;
        init_display_0602EA9C();
        load_program_files(10);
        ram_06090000(t);
        t->step++;
        break;
    case 6:
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0xc210, 60);
        t->step++;
    case 7:
        if (!ram_060825BC.over) break;
        t->step++;
    case 8:
        if (ram_06084BD8 == 0) break;
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0x8000, 60);
        t->step++;
    case 9:
        if (!ram_060825BC.over) break;
        end_tasks_below(t->level);
        t->step++;
    case 10:
        t->next = (void (*)())add_task(t, step_06024F48);
        t->step++;
    case 11:
        if (((Passage *)t->next)->routine != 0) break;
        t->step++;
    case 12:
        ram_06084BD8 = 0;
        init_display_0602EA9C();
        load_program_files(8);
        add_task(t, step_0602E93C);
        ram_06090000(t);
        files.unknown_02 = 0;
        t->step++;
        break;
    case 13:
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0xc210, 60);
        t->step++;
    case 14:
        if (!ram_060825BC.over) break;
        t->step++;
    case 15:
        if (ram_06084BD8 == 0) break;
        t->step++;
    case 16:
        t->time = 800;
        t->step++;
    case 17:
        if (ram_0608235C & 8) {
            ram_06084BD4 = 0;
            register_sets[0].shifted = register_sets[1].shifted = 0;
            t->routine = step_title;
            t->step = 0;
            return;
        }
        if (t->time-- != 0) break;
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0x8000, 60);
        t->step++;
    case 18:
        if (!ram_060825BC.over) break;
        end_tasks_below(t->level);
        t->step++;
    case 19:
        round = ram_06084BB4;
        ram_06084BB4 = ram_06047F3C[round].next;
        ram_06082930.shown = 0;
        files.unknown_08 = 10;
        load_program_files(round);
        init_display_0602EA9C();
        t->step++;
    case 20:
        if (files.last != files.done) break;
        add_task(t, step_0602E93C);
        files.unknown_08 = 1;
        ram_06090000(t);
        files.unknown_02 = 0;
        t->step++;
        break;
    case 21:
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0xc210, 60);
        ram_06082394 = ram_06082398;
        usual_buttons();
        ram_06084BD4 = 1;
        t->step++;
    case 22:
        if (!ram_060825BC.over) break;
        t->time = 600;
        t->step++;
    case 23:
        if (t->time-- != 0) break;
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0x8000, 60);
        t->step++;
    case 24:
        if (!ram_060825BC.over) break;
        ram_06084BD4 = 0;
        end_tasks_below(t->level);
        register_sets[0].shifted = register_sets[1].shifted = 0;
        o.c[0] = 13;
        o.c[2] = 0;
        o.c[3] = 0;
        o.c[4] = 0;
        o.c[5] = 0;
        o.c[6] = 0;
        o.c[7] = 0;
        add_command(&o);
        files.unknown_02 = 1;
        t->step = 5;
        goto again;
    }
    if (ram_0608235C & 8 && t->step != 17) {
        Stream *s = &ram_0604CF34;
        int step;

        if (s->file != 0) close_stream(s);
        ram_06084BD4 = 0;
        end_tasks_below(t->level);
        step = t->step;
        if (step < 12 || step > 17) {
            o.c[0] = 13;
            o.c[2] = 0;
            o.c[3] = 0;
            o.c[4] = 0;
            o.c[5] = 0;
            o.c[6] = 0;
            o.c[7] = 0;
            add_command(&o);
            add_task(t, end_when_quiet);
        }
        register_sets[0].shifted = register_sets[1].shifted = 0;
        fade_06028050(&ram_060825BC, 0x8000, 0x8000, 1);
        ram_06081DA0 = 3;
        add_task_list(t, ram_0603E7B4);
        add_task(t, step_0602E93C);
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0xc210, 60);
        t->step = 16;
    }
}

void end_when_quiet(Task *t)
{
    Files *f;

    if (ram_06086D19 || ram_06086D1B) return;
    f = &files;
    f->unknown_01 = 2;
    ram_06081D1A = 0;
    t->routine = 0;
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
        add_task(t, choose_difficulty);
        fade_06028050(&ram_060825BC, 0xc210, 0xc210, 1);
        t->time = 3600;
        t->chosen = -1;
        t->step++;
    case 1:
        if (t->chosen >= 0) {
            t->next = ram_06047F44[t->chosen];
        } else {
            if (t->time-- <= 0) t->next = step_opening;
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
                t->routine = show_results;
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

/* what is left to go on with */
#define PRINT_CREDITS(y) { \
    text_x = 31; \
    text_y = y; \
    if (ram_06084BA8 < 0) { \
        text_base = 0xa000; \
        print_line(ram_06047F5C); \
    } else { \
        text_base = 0xf000; \
        if (ram_06084BA8 < 2) print_060274F4(ram_06047F68, ram_06084BA8); \
        else print_060274F4(ram_06047F74, ram_06084BA8); \
    } \
}

/* 0602CBFA: after a round: how many were hit, and the credits that brings */
void show_results(Results *t)
{
    long missed, x, at;
    char *s;
    Order o;

again:
    switch (t->step) {
    case 0:
        registers->shown &= ~8;
        changed = 1;
        t->shine = 0;
        t->step++;
        break;
    case 1:
        t->step++;
        break;
    case 2:
        unpack_later(*(void **)0x207210, (void *)0x25e06000);
        t->step++;
    case 3:
        if (unpacking != 0) break;
        draw_sign_06004A06(31, 3, round);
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
        PRINT_CREDITS(25)
        t->time = 20;
        t->step++;
    case 5:
        if (!(ram_0608235C & 8) && t->time-- != 0) break;
        text_x = 9;
        text_y = 16;
        text_base = 0x9000;
        print_high_line(ram_06047F80);
        {
            Counts *c = ram_06082940;

            Counts *to = &ram_06082940[(char)round];

            to->a = c->a;
            to->b = c->b;
            to->c = c->c;
            t->total = c->c * 1000 / c->b;
        }
        if (t->total > 1000) t->total = 1000;
        t->time = 0;
        t->step++;
    case 6:
        if (ram_0608235C & 8) t->time = t->total;
        text_x = 27;
        text_y = 16;
        text_base = 0xe000;
        ram_0602788A(ram_06047F9C, t->time / 10, t->time % 10);
        play_sound(7);
        if (t->time < t->total) {
            t->time += 23;
            if (t->time > t->total) t->time = t->total;
            break;
        }
        t->time = 20;
        if (ram_06084BA8 < 0 || t->total < 850) {
            t->total = 0;
            t->step = 8;
            goto again;
        }
        t->step++;
    case 7:
        if (!(ram_0608235C & 8) && t->time-- != 0) break;
        if (t->total == 1000) t->total = 3;
        else if (t->total >= 950) t->total = 2;
        else t->total = 1;
        text_x = 14;
        text_y = 19;
        text_base = 0x9000;
        print_high_line(ram_06047FA4);
        if (t->total > 1) {
            text_x = 30;
            text_y = 19;
            print_high_line(ram_06047FB8);
        }
        text_x = 22;
        text_y = 19;
        text_base = 0xe000;
        ram_0602788A(ram_06047FBC, t->total);
        play_sound(7);
        t->time = 20;
        t->step++;
    case 8:
        if (!(ram_0608235C & 8) && t->time-- != 0) break;
        {
            Counts *c = ram_06082940;

            missed = c->b - c->c;
        }
        if (t->total != 0) t->y = 22;
        else t->y = 20;
        if (missed == 0) {
            t->shine = 7;
        } else {
            if (missed == 1) {
                x = 29;
                s = ram_06047FC0;
                at = 14;
            } else {
                s = ram_06047FD0;
                if (missed < 10) {
                    at = 13;
                    x = 30;
                } else {
                    at = 12;
                    x = 29;
                }
            }
            text_x = at;
            text_y = t->y;
            text_base = 0x9000;
            print_high_line(s);
            text_x = x;
            text_y = t->y;
            text_base = 0xa000;
            ram_0602788A(ram_06047FBC, missed);
        }
        play_sound(7);
        if (t->total == 0) {
            t->time = 70;
            t->step = 11;
            break;
        }
        t->time = 20;
        t->step++;
    case 9:
        if (!(ram_0608235C & 8) && t->time-- != 0) break;
        t->time = 10;
        t->step++;
    case 10:
        if (ram_0608235C & 8) {
            ram_06084BA8 += t->total;
            play_sound(12);
            PRINT_CREDITS(25)
        } else {
            if (t->time-- != 0) break;
            ram_06084BA8++;
            play_sound(12);
            PRINT_CREDITS(25)
            if (--t->total != 0) {
                t->time = 10;
                break;
            }
        }
        t->time = 70;
        t->step++;
        break;
    case 11:
        if (!(ram_0608235C & 8) && t->time-- != 0) break;
        fade_06028050(&ram_060825E0, NOW(ram_060825E0), 0x8000, 60);
        t->step++;
    case 12:
        if (!ram_060825E0.over) break;
        register_sets[1].shifted = 0;
        register_sets[0].shifted = 0;
        o.c[0] = 13;
        o.c[2] = 0;
        o.c[3] = 0;
        o.c[4] = 0;
        o.c[5] = 0;
        o.c[6] = 0;
        o.c[7] = 0;
        add_command(&o);
        ram_06081D1A = 1;
        ram_06084BF0 = 0;
        switch (round) {
        case 1: case 5: case 6:
            t->routine = step_0602D654;
            t->step = 0;
            break;
        case 4:
            if (difficulty == 0) {
                round = ram_06047FE4[round].next;
                t->routine = step_0602D4A6;
                t->step = 0;
                break;
            }
        case 2: case 3:
            round = ram_06047FE4[round].next;
            t->routine = play_round;
            t->step = 3;
            break;
        }
        break;
    }
    if (t->shine != 0) {
        text_x = 18;
        text_y = t->y;
        t->shine--;
        text_base = (ram_06047F4C[t->shine] & 15) << 12;
        print_high_line(ram_06047FEC);
        if (t->shine == 0) t->shine = 7;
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
        t->routine = show_rank;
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
            t->routine = ask_to_continue;
            t->step = 0;
            break;
        }
        fade_06028050(&ram_060825E0, NOW(ram_060825E0), 0x8000, 60);
        t->step++;
    case 6:
        if (!ram_060825E0.over) break;
        register_sets[0].shifted = register_sets[1].shifted = 0;
        t->routine = show_rank;
        t->step = 0;
        break;
    }
}

/* 0602DB16: "CONTINUE?", with ten seconds to say so */
void ask_to_continue(Results *t)
{
    Files *f = &files;

    switch (t->step) {
    case 0:
        (&files)->unknown_01 = 16;
        f->unknown_02 = 0;
        ram_06027ED0(ram_06048020);
        registers->shown = registers->shown & ~16;
        changed = 1;
        registers->shown_from = registers->shown_from & 0x7fffffff, changed = 1;
        *(unsigned short *)0x25e00000 = 0x8000;
        registers->shown_from = registers->shown_from & 0xfff80000;
        registers->sides = registers->sides & ~0x200;
        changed = 1;
        registers->sides = registers->sides & ~0x100;
        changed = 1;
        registers->kinds = registers->kinds & ~0x3000 | 0x3000, changed = 1;
        {
            Registers *r = registers;

            r->mix_a = 10;
            r->mix_b = 0;
            r->mix_c = 0;
            r->mix_d = 0;
        }
        changed = 1;
        registers->order_f0 = 0x707;
        registers->order_f2 = 0x707;
        registers->order_f4 = 0x707;
        registers->order_f6 = 0x707;
        changed = 1;
        ram_06081DA0 = 1;
        t->total = 0;
        t->time = 0;
        t->step++;
    case 1:
        plane = 3;
        set_plane_place(0, t->time += 2);
        plane = 4;
        if (t->time < 56) break;
        t->step++;
        break;
    case 2:
        plane = 3;
        set_plane_place(0, t->time);
        plane = 4;
        t->step++;
        break;
    case 3:
        ram_06081DA0 = 3;
        t->step++;
        break;
    case 4:
        register_sets[0].shifted = register_sets[1].shifted = 72;
        text_x = 17;
        text_y = 19;
        text_base = 0xf000;
        print_high_line(ram_0604802C);
        text_x = 17;
        text_y = 27;
        text_base = 0xe000;
        print_high_line(ram_06048038);
        PRINT_CREDITS(32)
        t->time = 10;
        t->step++;
    case 5:
        text_x = 20;
        text_y = 23;
        text_base = 0xa000;
        ram_0602788A(ram_06048044, t->time);
        play_sound(8);
        t->shine = 20;
        t->step++;
        break;
    case 6:
        if (ram_0608235C & 1) t->shine = 0;
        if (ram_0608235C & 14) {
            play_sound(0);
            if (t->total == 0) {
                ram_06084BC0++;
                ram_06084BEC = 1;
                ram_06084BF0 = 1;
                if (ram_06084BA8 > 0) ram_06084BA8--;
                PRINT_CREDITS(32)
            }
            fade_06028050(&ram_060825E0, NOW(ram_060825E0), 0x8000, 60);
            t->step++;
            break;
        }
        if (ram_0608235C & 64 && t->total == 1) {
            play_sound(9);
            t->total = 0;
        }
        if (ram_0608235C & 128 && t->total == 0) {
            play_sound(9);
            t->total = 1;
        }
        if (t->shine-- != 0) break;
        if (t->time-- == 0) {
            fade_06028050(&ram_060825E0, NOW(ram_060825E0), 0x8000, 60);
            t->total = 1;
            t->step++;
        } else {
            t->step--;
        }
        break;
    case 7:
        if (!ram_060825E0.over) break;
        register_sets[0].shifted = register_sets[1].shifted = 0;
        f->unknown_02 = 1;
        t->routine = ram_06047FF8[(char)t->total].next;
        t->step = 0;
        break;
    }
    {
        Drawn *d = &drawn;
        Command *c = d->command++;
        Choice *o = &ram_06047FF8[(char)t->total];

        c->control = 0x1004;
        c->mode = 0xeb;
        c->colour = 0x8000;
        c->xa = o->at[0];
        c->ya = -o->at[1];
        c->xb = o->at[2];
        c->yb = -o->at[3];
        c->xc = o->at[4];
        c->yc = -o->at[5];
        c->xd = o->at[6];
        c->yd = -o->at[7];
        d->last = ((long)c - COMMANDS) >> 3;
        d->commands++;
        add_entry(d, 0);
    }
}

/* 0602E160: how much was hit in each round and in all, and what that makes of who plays */
void show_rank(Results *t)
{
    long ratio;
    Rank *r;

    switch (t->step) {
    case 0:
        if (round <= 1) {
            t->routine = step_opening;
            return;
        }
        init_display_0602EA9C();
        {
        Counts *c = &ram_06082940[1];
        long y = 8;
        long n = round;

        while (--n) {
            text_x = 13;
            text_y = y;
            text_base = 0xd000;
            print_060274F4(ram_060480D8, round - n);
            text_x = 23;
            text_y = y;
            text_base = 0xe000;
            if (c->b == 0) {
                print_line(ram_060480EC);
            } else {
                long part;

                if ((part = c->c * 1000 / c->b) > 1000) part = 1000;
                print_060274F4(ram_06047F9C, part / 10, part % 10);
            }
            c++;
            y += 2;
        }
        }
        {
        long hits;
        Counts *c;
        long n;

        hits = 0; ratio = hits;
        c = &ram_06082940[1];
        n = round;
        while (--n) {
            if (c->b != 0) {
                ratio += c->b;
                hits += c->c;
            }
            c++;
        }
        text_x = 7;
        text_y = 4;
        text_base = 0x9000;
        print_high_line(ram_060480F4);
        text_x = 29;
        text_y = 4;
        text_base = 0xa000;
        if (ratio == 0) {
            print_high_line(ram_060480EC);
            ratio = 50;
        } else {
            if ((ratio = hits * 1000 / ratio) >= 1000) {
                ratio = 1000;
                if (invincible == 0 && difficulty == 0 && ram_06084BBC == 4) dragon_only_open = 1;
            }
            ram_0602788A(ram_06047F9C, ratio / 10, ratio % 10);
        }
        }
        r = ram_06048048;
        if (ram_06084BDC == 0) {
            if (ratio > 899) ratio = 899;
            if (ratio < 50) ratio = 50;
        }
        while (r->least > ratio) r++;
        text_x = r->x;
        text_y = 22;
        text_base = 0x9000;
        print_high_line(ram_06048114);
        text_x = r->x + 5;
        text_y = 22;
        text_base = 0xf000;
        print_high_line(r->name);
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0xc210, 60);
        t->step++;
    case 1:
        if (!ram_060825BC.over) break;
        t->time = 200;
        t->step++;
    case 2:
        if (!(ram_0608235C & 8) && t->time-- != 0) break;
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0x8000, 60);
        t->step++;
    case 3:
        if (!ram_060825BC.over) break;
        if (ram_06084BDC != 0 && difficulty == 2) t->routine = play_hard_ending;
        else t->routine = step_opening;
        t->step = 0;
        break;
    }
}

/* 0602E558: under the title: easy, normal or hard, or the options */
#define PRINT_ITEM(p) { \
    text_x = (p)->x; \
    text_y = (p)->y; \
    print_high_line((p)->name); \
}
#define SET_COLOUR(n) text_base = (ram_06048184[n] & 15) << 12

void choose_difficulty(Choosing *t)
{
    Item *p;
    long n;

    switch (t->step) {
    case 0:
        t->bright = 0;
        t->place = 0;
        t->difficulty = difficulty;
        t->step++;
        add_task(t, check_hidden_codes);
        SET_COLOUR(0);
        p = ram_06048148[t->difficulty];
        n = 2;
        do {
            PRINT_ITEM(p)
            p++;
        } while (--n);
    case 1:
        t->time = 1;
        t->step++;
    case 2:
        if (invincible != 0) {
            text_base = 0xe000;
            text_x = 14;
            text_y = 17;
            print_line(ram_06048188);
        }
        if (frames_per_picture == 2) {
            text_base = 0xa000;
            text_x = 16;
            text_y = 18;
            print_line(ram_06048198);
        }
        if (rolling_mode != 0) {
            text_base = 0xc000;
            text_x = 16;
            text_y = 19;
            print_line(ram_060481A4);
        }
        difficulty = t->difficulty;
        ram_06084BA8 = ram_06048178[t->difficulty];
        if (ram_0608235C & 14) {
            p = &ram_06048148[t->difficulty][t->place];
            play_sound(0);
            t->parent->chosen = t->place;
            SET_COLOUR(1);
            PRINT_ITEM(p)
            t->routine = 0;
            break;
        }
        if (ram_06082364 & 0x30) {
            p = &ram_06048148[t->difficulty][t->place];
            play_sound(9);
            SET_COLOUR(0);
            PRINT_ITEM(p)
            if (ram_06082364 & 16) {
                if (--t->place < 0) t->place = 1;
            }
            if (ram_06082364 & 32) {
                if (++t->place > 1) t->place = 0;
            }
            p = &ram_06048148[t->difficulty][t->place];
            SET_COLOUR(1);
            PRINT_ITEM(p)
            t->bright = 1;
            goto back;
        } else if (ram_06082364 & 0xc0 && t->place == 0) {
            p = ram_06048148[t->difficulty];
            play_sound(10);
            SET_COLOUR(0);
            PRINT_ITEM(p)
            if (ram_06082364 & 128) {
                if (++t->difficulty > 2) t->difficulty = 0;
            }
            if (ram_06082364 & 64) {
                if ((long)--t->difficulty < 0) t->difficulty = 2;
            }
            p = &ram_06048148[t->difficulty][t->place];
            SET_COLOUR(1);
            PRINT_ITEM(p)
            t->bright = 1;
back:
            t->step--;
        } else if (t->time-- == 0) {
            p = &ram_06048148[t->difficulty][t->place];
            t->bright ^= 1;
            SET_COLOUR(t->bright);
            PRINT_ITEM(p)
            t->step--;
        }
        break;
    }
}

/* 0602E93C: "PRESS START BUTTON", or so: it comes and goes */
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
