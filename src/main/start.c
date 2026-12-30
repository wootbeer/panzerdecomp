/* 0601E4B6: starting the machine: what interrupts call, the display, the files, the controllers. */

#include "machine.h"

typedef void (*Routine)();

/* the machine's own routines, called through its table */
#define SYSTEM(n) (*(Routine *)(0x06000000 + (n)))
#define SET_SCU_ROUTINE SYSTEM(0x300)
#define SET_ROUTINE SYSTEM(0x310)
#define SET_CLOCK SYSTEM(0x320)
#define SET_SCU_MASK SYSTEM(0x340)
#define SET_SCU_ORDER SYSTEM(0x280)
#define TO_CD_PLAYER SYSTEM(0x26c)

typedef struct {
    long busy, loading, unknown_08, unknown_0c, unknown_10, unknown_14;
    unsigned long unknown_18, unknown_1c, unknown_20;
} Loader;

extern Routine ram_06048B08[];
extern long ram_06045BC4[];
extern struct { long a, b, c; } ram_06082940;
extern Loader ram_06081D84;
extern char ram_06045C44[];
typedef struct { unsigned short size, address; } Picture;
extern Picture *pictures;

/* memory.c's */
typedef struct FreePiece { struct FreePiece *next; long size; } FreePiece;
extern FreePiece free_pieces;
#pragma inline(init_memory)
static void init_memory(void)
{
    FreePiece *p = &free_pieces, *q = (FreePiece *)0x060d0000;

    p->next = q;
    p->size = 0;
    q->next = 0;
    q->size = 0x30000;
}

typedef struct { short tvmd, unknown_02[143]; } Registers;
typedef struct { void *now, *sets[2]; long unknown_0c; void *now_10, *sets_14[2]; } Lists;

#define COMMAND (*(volatile unsigned char *)0x2010001f)
#define BUSY (*(volatile unsigned char *)0x20100063)
#define TO_SMPC ((ToSmpc *)0x20100000)
typedef struct {
    unsigned char gap_0, status, gap_2, pads, gap_4, end;
} ToSmpc;

extern Registers register_sets[2], *registers;
extern Lists drawn;
extern long unpacking, ram_0608239C, ram_06086D7C, text_x, text_y;
extern short ram_06086D78;
extern char ram_06086D7A;
extern char ram_060825BC[];
void init_loader(void);
void init_screen(void);
void ram_0602FF8C(void);
void clear_input_06025E24(void);
void init_files(void);
void reset_06004CA4(void);
void init_tasks(void);
void set_usual_light(void);
void clear_copies(void);
void stop_0602BDF4(void);
void init_collisions(void);
void start_second_processor(void);
void ram_060348D4(void);
void fade_06028050(void *to, long from, long colour, int n);
void update_screen(void);
void do_copies(void);
void ram_06025EE4(void);
void send_commands(void);
void ram_06028154(void);
void ram_0601E1E0(void);
void show_movie(void);

void ram_06032E9A(unsigned char *status);
void clear_divider(void);
void init_interrupts(void);
void init_display(void);
void init_files_too(void);
void init_input(void);
void load_sound_driver(void);
void init_game_settings(void);
void load_file(char *name, void *to);
int copy_later(void *from, void *to, int n);

/* 0601E4B6 */
void end_if_open(void)
{
    struct { unsigned char state, rest[11]; } status;

    ram_06032E9A(&status);
    if ((&status)->state == 38) TO_CD_PLAYER();
}

void to_cd_player(void)
{
    TO_CD_PLAYER();
}

void init_all(void)
{
    clear_divider();
    init_interrupts();
    init_display();
    init_files_too();
    init_input();
    load_sound_driver();
    init_game_settings();
    {
        long *p = (long *)&ram_06082940;

        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
    }
}

/* 0601E54C: everything as at the start, without starting the machine */
void init_game(void)
{
    set_imask(15);
    init_loader();
    init_screen();
    ram_0602FF8C();
    clear_input_06025E24();
    init_files();
    reset_06004CA4();
    init_tasks();
    set_usual_light();
    init_memory();
    unpacking = 0;
    clear_copies();
    stop_0602BDF4();
    init_collisions();
    start_second_processor();
    ram_060348D4();
    fade_06028050(ram_060825BC, 0, 0, 1);
    *(unsigned short *)0x25f80000 = register_sets[1].tvmd = register_sets[0].tvmd = registers->tvmd | 0x8000;
    set_imask(0);
}

/* 0601E708: when the picture has been shown; the next one, if it's ready and the last was shown for long enough */
void end_frame(void)
{
    Loader *l = &ram_06081D84;

    if (l->unknown_08 == 0) {
        l->unknown_08 = 1;
        l->unknown_0c = 0;
        l->unknown_10++;
        l->unknown_20++;
        if (++l->unknown_18 >= l->unknown_1c && l->busy == 1) {
            if (ram_06086D7C == 0 || *(volatile unsigned short *)0x25d00010 & 2 || l->unknown_20 > 4) {
                l->busy = 0;
                l->loading = 1;
                l->unknown_18 = 0;
                l->unknown_14++;
                if (ram_0608239C == 0) {
                    *(volatile unsigned short *)0x25d00000 = ram_06086D78 | 8;
                    update_screen();
                    do_copies();
                    text_x = 0;
                    text_y = 0;
                }
            }
        }
        ram_06025EE4();
        send_commands();
        ram_06028154();
        ram_0601E1E0();
        show_movie();
    }
}

/* 0601E7EC: when the next picture starts: the controllers are asked, and VDP1 gets the other list */
void start_frame(void)
{
    Loader *l = &ram_06081D84;

    if (l->unknown_0c == 0) {
        l->unknown_0c = 1;
        l->unknown_08 = 0;
        while (BUSY & 1) ;
        BUSY = 1;
        TO_SMPC->status = 0;
        TO_SMPC->pads = 8;
        TO_SMPC->end = 0xf0;
        COMMAND = 0x10;
        if (l->loading == 1) {
            l->loading = 0;
            if (ram_0608239C == 0) {
                Lists *a, *b;
                long now;

                *(unsigned short *)0x25d00000 = ram_06086D78;
                b = (Lists *)((char *)(a = &drawn) + 0x3024);
                now = ram_06086D7A ^ 1;
                ram_06086D7A = now;
                *(unsigned short *)0x25d00002 = 3;
                a->now = a->sets[now];
                b->now = b->sets[now];
                a->now_10 = a->sets_14[now];
                b->now_10 = b->sets_14[now];
            }
        }
    }
}
