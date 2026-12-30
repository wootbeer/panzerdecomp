/* 0601E4B6: starting the machine: what interrupts call, the display, the files, the controllers. */

#include "machine.h"
extern struct { long a, b, c; } ram_06082940;
/* memory.c's */
typedef struct FreePiece { struct FreePiece *next; long size; } FreePiece;
extern FreePiece free_pieces;
#pragma inline(init_memory)
typedef struct { short tvmd, unknown_02[143]; } Registers;
extern Registers register_sets[2], *registers;
extern long unpacking, ram_0608239C, ram_06086D7C, text_x, text_y;
extern char ram_060825BC[];
void init_loader(void);
void init_screen(void);
void init_drawing(void);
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
void clear_divider(void);
void init_interrupts(void);
void init_display(void);
void init_files_too(void);
void init_input(void);
void load_sound_driver(void);
void init_game_settings(void);

static void init_memory(void)
{
    FreePiece *p = &free_pieces, *q = (FreePiece *)0x060d0000;

    p->next = q;
    p->size = 0;
    q->next = 0;
    q->size = 0x30000;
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
    init_drawing();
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
