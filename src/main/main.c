/* 0600424A: small parts of the start of the program, and playing sound straight from the disc */
typedef struct {
    long busy, loading;
    long unknown_08[6];
    long unknown_20;
} Loader;
typedef struct {
    void *file;                 /* of Sega's file system */
    void *pcm;                  /* of Sega's sound library */
    long samples;
} Stream;
typedef struct {
    short tvmd, unknown_02[6], ramctl;
    long cycle_a0, cycle_a1, cycle_b0, cycle_b1;        /* 10 */
    short shown;                /* 20: a bit for each plane */
    char unknown_22[0x52];
    long scroll_y0;             /* 74 */
    char unknown_78[0x34];
    long back;                  /* AC */
    char unknown_b0[0x40];
    short order_f0, order_f2, order_f4, order_f6;
    short planes_f8, planes_fa, planes_fc;
    char unknown_fe[10];
    short mix_01;               /* 108: how much shows through two planes */
    char unknown_10a[0x16];
} Registers;
/* what the sound library wants to know */
typedef struct {
    void *work;
    long work_size;
    void *ring;
    long ring_size;
    void *sound;
    long sound_size;
} Creation;
extern Loader ram_06081D84;
typedef struct {
    long over;                  /* a picture is there */
    long *from;
    char *to;
    long w, h;                  /* in fours, in lines */
    long unknown_14[2];
    long unknown_1c;
} Movie;
extern Movie ram_0604CF20;
extern char ram_06090000[];
extern long ram_06081DA0;
extern char ram_06081D18;
extern long ram_0603E620[72], ram_0603E600[8];
extern char ram_06046EC0[], ram_06047E4B[];
void sub_0601DF50(void);
void sub_0601DEB4(void *from, void *to);
int PCM_GetPlayStatus(void *pcm);
void PCM_Task(void *pcm);
long sub_06034D18(void *pcm);
int sub_06035014(void *pcm);
void sub_06035074(void *pcm);
void sub_060353D6(void *pcm);
void GFS_Close(void *file);
long GFS_NameToId(char *name);
void *GFS_Open(long id);
void to_cd_player(int what);
void *PCM_CreateGfsHandle(Creation *c, void *file);
void PCM_NotifyWriteSize(void *pcm, long size);
void PCM_SetTrModeCd(void *pcm, int mode);
void sub_06034F0A(void *pcm, void *at, long size);
void sub_06035224(void *pcm, long n);
void PCM_SetVolume(void *pcm, int volume);
void PCM_Start(void *pcm);
void DMA_ScuMemCopy(void *to, void *from, long n);
int DMA_ScuResult(void);
void init_registers(void);
void init_text(int plane);
void stop_text(void);
void set_plane_map(int number, long at);
void set_display(long *options);
extern Registers register_sets[2], *registers;
extern char changed;
extern char files;
extern long ram_0603E7BC[], ram_0603E7D0[], ram_0603E7E4[];
void *open_file(char *name);
/* who may read the picture memory, and when: of both sets and of the chip */
#define SET_CYCLES(a, b) { \
    register_sets[0].cycle_a0 = a; \
    register_sets[1].cycle_a0 = a; \
    *(long *)0x25f80010 = a; \
    (&register_sets[0].cycle_a0)[2] = b; \
    (&register_sets[1].cycle_a0)[2] = b; \
    *(long *)0x25f80018 = b; \
}
void wait_for_loader(void);
/* 06004000: the whole game */
typedef struct { void (*routine)(); long a, b, c, d; } Job;
typedef struct { short what; char side, volume; } Sound;
typedef struct { char c[8]; long unknown_08[2]; } Order;
typedef struct {
    long paused, hidden, pressed, can_pause, may_pause, again;
} Pause;
extern Job job;
extern Sound sounds[32];
extern short last_sound;
extern Pause ram_0608239C;
extern char ram_06081D1A;
extern long text_x, text_y;
extern unsigned short text_base;
extern char ram_0603E5F4[], ram_0603E5FA[];
extern char second_drawn[];
extern long ram_06048504[], ram_06084BD0;
extern void (*ram_0600026C)(void);
void init_all(void);
void init_game(void);
void add_first_tasks(long *list);
void read_input(void);
void gather_input(void);
void set_volume(int volume);
int print_high_line(char *s);
void run_tasks(void);
void sort_drawn(void);
void test_collisions(void);
void init_sound_lists(void);
void end_if_open(void);
void purge_cache(unsigned long at, int n);
void add_command(Order *o);
#define TIMER_STATUS (*(volatile unsigned char *)0xfffffe11)    /* 128: the second processor waits */
#define TAKE_SECOND() ((TIMER_STATUS & 128) == 128 ? (TIMER_STATUS = 0, 1) : 0)
#define CALL_SECOND (*(volatile unsigned short *)0x21000000)
#define SECOND(what, w, x, y, z) { \
    Job *j; \
    while (!TAKE_SECOND()) ; \
    j = (Job *)((long)&job | 0x20000000); \
    j->routine = what; \
    j->a = w; \
    j->b = x; \
    j->c = y; \
    j->d = z; \
    CALL_SECOND = 0xffff; \
}
#pragma inline(play_sound)
/* 06004778: a picture over another: the first shows ever more through, then the second */
typedef struct {
    char unknown_00[13], step, unknown_0e[6];
    long wait;                          /* 14 */
    short first, second;                /* 18 */
} Mixing;
extern long ram_0603E740, ram_0603E784[], ram_0603E794[];
extern char ram_060825BC;
void set_display_1(long *options);
void set_display_2(long *options);
int copy_later(void *from, void *to, int n);
void unpack_0601DEB4(void *from, void *to);
void unpack_small_pages(void *from, void *to);
void set_maps(int number, long a, long b, long c, long d);
void fade_06028050(void *to, unsigned short from, unsigned short colour, int n);
#define SHOW(n) registers->shown |= (n), changed = 1
#define HIDE(n) registers->shown = registers->shown & ~(n), changed = 1
void init_display_06004AA0(void);
#include "task.h"

static void play_sound(int what)
{
    Sound *s = &sounds[last_sound++];

    s->what = what;
    s->side = 0;
    s->volume = 127;
    sounds[last_sound].what = -1;
}

void start(void)
{
    Order o;
    long drawn;
    long colour;

    colour = 0;
    init_all();
    drawn = (long)second_drawn;
    for (;;) {
        init_game();
        add_first_tasks(ram_06048504);
        wait_for_loader();
        read_input();
        gather_input();
        read_input();
        gather_input();
        for (;;) {
            wait_for_loader();
            gather_input();
            if (ram_0608239C.again) {
                ram_0608239C.again = 0;
                break;
            }
            if (ram_0608239C.pressed) {
                ram_0608239C.pressed = 0;
                if (ram_0608239C.paused == 1) {
                    ram_0608239C.paused = 0;
                    set_volume(4);
                    ram_06081D1A = 0;
                    text_x = 19;
                    text_y = 14;
                    print_high_line(ram_0603E5FA);
                } else if (ram_0608239C.can_pause && ram_0608239C.may_pause) {
                    ram_0608239C.paused = 1;
                    if (1) play_sound(6);
                    set_volume(3);
                    ram_06081D1A = 1;
                }
            }
            if (ram_0608239C.paused == 1) {
                text_x = 19;
                text_y = 14;
                if (ram_0608239C.hidden) {
                    print_high_line(ram_0603E5FA);
                } else {
                    text_base = ((++colour < 7 ? colour : (colour = 0)) + 9 & 15) << 12;
                    print_high_line(ram_0603E5F4);
                }
            } else {
                run_tasks();
                SECOND(sort_drawn, 0, 0, 0, 0)
                test_collisions();
            }
            init_sound_lists();
            end_if_open();
            SECOND(purge_cache, drawn, 0x3024, 0, 0)
        }
        o.c[0] = 13;
        o.c[2] = 0;
        o.c[3] = 0;
        o.c[4] = 0;
        o.c[5] = 0;
        o.c[6] = 0;
        o.c[7] = 0;
        add_command(&o);
        ram_06081D1A = 1;
        if (ram_06084BD0 == 0) ram_0600026C();
    }
}

void wait_for_loader(void)
{
    ram_06081D84.busy = 1;
    while (ram_06081D84.busy) sub_0601DF50();
    while (ram_06081D84.loading) sub_0601DF50();
    ram_06081D84.unknown_20 = 0;
}

/* the display as it is before the title */
void init_display(void)
{
    long *to, *from;
    int n;

    n = 72;
    from = ram_0603E620;
    to = (long *)0x25f80000;
    do {
        *to++ = *from++;
    } while (--n);
    n = 8;
    from = ram_0603E600;
    to = (long *)0x25f00000;
    do {
        *to++ = *from++;
    } while (--n);
    sub_0601DEB4(ram_06046EC0, (void *)0x25e40000);
    sub_0601DEB4(ram_06047E4B, (void *)0x25e60000);
    *(long *)0x25f80018 = 0x04ffffff;
    *(long *)0x25f80000 = 0x80010000;
}

/* Routines that do nothing: likely what is left of help for finding mistakes. */

void nothing_06004770(void)
{
}

void step_06004778(Mixing *t)
{
    long a, b, c;

    switch (t->step) {
    case 0:
        init_registers();
        copy_later(ram_0603E794, (void *)0x25f00800, 16);
        set_display(&ram_0603E740);
        set_display_1(&ram_0603E740);
        set_display_2(&ram_0603E740);
        init_text(3);
        unpack_0601DEB4((void *)0x26a3be, (void *)0x25e20000);
        a = 0x25e60000;
        c = 0x25e61000;
        b = 0x25e60800;
        unpack_small_pages(ram_0603E784, (void *)a);
        set_maps(0, a, a, a, a);
        set_maps(1, b, b, b, b);
        set_maps(2, c, c, c, c);
        registers->cycle_a0 = 0x37ffffff, changed = 1;
        (&registers->cycle_a0)[1] = 0x456f456f, changed = 1;
        (&registers->cycle_a0)[3] = 0x012fffff, changed = 1;
        registers->planes_f8 = 0x304;
        registers->planes_fa = 0x702;
        registers->planes_fc = 0, changed = 1;
        t->first = 0;
        t->second = 0;
        fade_06028050(&ram_060825BC, 0xc210, 0xc210, 1);
        HIDE(2);
        HIDE(4);
        t->wait = 10;
        t->step++;
    case 1:
        if (t->wait-- == 0) {
            SHOW(2);
            t->step++;
        }
        break;
    case 2:
        if (++t->first >= 31) {
            HIDE(1);
            t->wait = 80;
            t->step++;
        }
        register_sets[0].mix_01 = register_sets[1].mix_01 = t->first;
        break;
    case 3:
        if (t->wait-- == 0) {
            SHOW(4);
            t->step++;
        }
        break;
    case 4:
        if (++t->second >= 31) {
            HIDE(2);
            t->step++;
        }
        register_sets[0].mix_01 = register_sets[1].mix_01 = t->second << 8;
        break;
    case 5:
        break;
    }
}

/* 06004A06: a sign of three by five letters */
void draw_sign_06004A06(int x, int y, short n)
{
    unsigned short *from = (unsigned short *)(0x207218 + (short)(n * 30)), *to = (unsigned short *)0x25e06000 + (x + y * 64);

    *to = *from++; to++; *to = *from++; to++; *to = *from++; to += 62;
    *to = *from++; to++; *to = *from++; to++; *to = *from++; to += 62;
    *to = *from++; to++; *to = *from++; to++; *to = *from++; to += 62;
    *to = *from++; to++; *to = *from++; to++; *to = *from++; to += 62;
    *to = *from++; to++; *to = *from++; to++; *to = *from;
}

void step_06004A8C(long *t)
{
    init_display_06004AA0();
    *t = 0;
}

void init_display_06004AA0(void)
{
    ((void (*)(void))init_registers)();
    registers->ramctl = registers->ramctl & ~0x300, changed = 1;
    SET_CYCLES(0xeeeeeeee, 0xeeeeeeee)
    set_display(ram_0603E7BC);
    init_text(3);
    sub_0601DEB4((void *)0x23bb89, (void *)0x25e40000);
    registers->cycle_a0 = 0x37ffffff, changed = 1;
    (&registers->cycle_a0)[2] = 0x4444ffff, changed = 1;
    set_plane_map(0, 0x25e40000);
    registers->planes_f8 = 4;
    registers->planes_fa = 0x700;
    registers->planes_fc = 0, changed = 1;
}

void init_display_06004B8C(void)
{
    stop_text();
    init_registers();
    *(unsigned short *)0x25e7fffe = 0;
    register_sets[0].back = register_sets[1].back = registers->back & 0xfff80000 | 0xffff;
    *(long *)0x25f800ac = register_sets[0].back;
    registers->ramctl = registers->ramctl & ~0x300, changed = 1;
    SET_CYCLES(0xeeeeeeee, 0xeeeeeeee)
    set_display(ram_0603E7D0);
    sub_0601DEB4((void *)0x24f021, (void *)0x25e00000);
    set_plane_map(0, 0x25e00000);
    registers->planes_f8 = 4;
    registers->planes_fa = 0;
    registers->planes_fc = 0, changed = 1;
    registers->cycle_a0 = 0x44444444, changed = 1;
    (&registers->cycle_a0)[2] = 0x44444444, changed = 1;
}

void reset_06004CA4(void)
{
    long *p = &ram_0604CF20.over;

    p[0] = 0;
    p[5] = 0;
}

void open_stream(Stream *s, char *name)
{
    Creation c;
    void *file, *pcm;
    Movie *m = &ram_0604CF20;

    s->file = file = open_file(name);
    (&c)->work = ram_06090000;
    (&c)->ring = (char *)((long)ram_06090000 + ((&c)->work_size = 0x5190));
    (&c)->ring_size = 0x32000;
    (&c)->sound = (void *)0x25a26940;
    (&c)->sound_size = 0x10000;
    if ((s->pcm = pcm = PCM_CreateGfsHandle(&c, file)) == 0) to_cd_player(5);
    PCM_NotifyWriteSize(pcm, 0);
    PCM_SetTrModeCd(pcm, 2);
    sub_06034F0A(pcm, (char *)((long)ram_06090000 + 0x37190), 0x4a0);
    sub_06035224(pcm, 24);
    PCM_SetVolume(pcm, 6);
    PCM_Start(pcm);
    files = 5;
    ram_06081DA0 = 1;
    m->from = (long *)((char *)((long)ram_06090000 + 0x37190));
    m->to = (char *)0x25e1e070;
    m->w = 296;
    m->h = 136;
    m->unknown_1c = 0;
}

int play_stream(Stream *s)
{
    void *pcm = s->pcm;

    if (PCM_GetPlayStatus(pcm) != 5) {
        PCM_Task(pcm);
        s->samples = sub_06034D18(pcm);
        if (sub_06035014(pcm) == 1) {
            ram_0604CF20.over = 1;
            sub_06035074(pcm);
        }
        return 1;
    }
    return 0;
}

void close_stream(Stream *s)
{
    ram_06081DA0 = 3;
    ram_06081D18 = 0;
    sub_060353D6(s->pcm);
    GFS_Close(s->file);
    s->file = 0;
}

void init_movie_display(void)
{
    init_registers();
    registers->ramctl = registers->ramctl & ~0x300, changed = 1;
    registers->cycle_a0 = 0x44444444, changed = 1;
    (&registers->cycle_a0)[2] = 0x44444444, changed = 1;
    set_display(ram_0603E7E4);
    set_plane_map(0, 0x25e00000);
    register_sets[0].scroll_y0 = register_sets[1].scroll_y0 = 0x100000;
    registers->order_f0 = 0x707;
    registers->order_f2 = 0x707;
    registers->order_f4 = 0x707;
    registers->order_f6 = 0x707, changed = 1;
    registers->planes_f8 = 4;
    registers->planes_fa = 0;
    registers->planes_fc = 0, changed = 1;
}

/* a picture of the movie goes to the screen, half of it at a time */
void show_movie(void)
{
    long *from;
    char *to;
    long w, h, n, size;
    Movie *m = &ram_0604CF20;

    if (m->over) {
    m->over = 0;
    from = m->from;
    to = m->to;
    w = m->w;
    h = m->h;
    size = w * 4;
    register_sets[0].cycle_a0 = 0xeeeeeeee;
    register_sets[1].cycle_a0 = 0xeeeeeeee;
    *(long *)0x25f80010 = 0xeeeeeeee;
    n = h / 2;
    do {
        DMA_ScuMemCopy(to, from, size);
        while (DMA_ScuResult() == 2) ;
        from += w;
        to += 2048;
    } while (--n);
    SET_CYCLES(0x44444444, 0xeeeeeeee)
    n = h / 2;
    do {
        DMA_ScuMemCopy(to, from, size);
        while (DMA_ScuResult() == 2) ;
        from += w;
        to += 2048;
    } while (--n);
    (&register_sets[0].cycle_a0)[2] = 0x44444444;
    (&register_sets[1].cycle_a0)[2] = 0x44444444;
    *(long *)0x25f80018 = 0x44444444;
    }
}

void *open_file(char *name)
{
    long id;
    void *file;

    if ((id = GFS_NameToId(name)) < 0) to_cd_player(0);
    if ((file = GFS_Open(id)) == 0) to_cd_player(1);
    return file;
}
