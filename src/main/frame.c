
#include "machine.h"
typedef struct { void *now, *sets[2]; long unknown_0c; void *now_10, *sets_14[2]; } Lists;
#define COMMAND (*(volatile unsigned char *)0x2010001f)
#define BUSY (*(volatile unsigned char *)0x20100063)
#define TO_SMPC ((ToSmpc *)0x20100000)
typedef struct {
    unsigned char gap_0, status, gap_2, pads, gap_4, end;
} ToSmpc;
extern Lists drawn;
extern long unpacking, ram_0608239C, ram_06086D7C, text_x, text_y;
extern short ram_06086D78;
extern char ram_06086D7A;
void update_screen(void);
void do_copies(void);
void read_input(void);
void send_commands(void);
void step_fades(void);
void step_files(void);
void show_movie(void);
extern char ram_06045C44[];
typedef struct { unsigned short size, address; } Picture;
extern Picture *pictures;
void load_file(char *name, void *to);
int copy_later(void *from, void *to, int n);

/* 0601E708: when the picture has been shown; the next one, if it's ready and the last was shown for long enough */
typedef struct {
    long busy, loading, unknown_08, unknown_0c, unknown_10, unknown_14;
    unsigned long unknown_18, unknown_1c, unknown_20;
} Loader;
extern Loader ram_06081D84;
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
        read_input();
        send_commands();
        step_fades();
        step_files();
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

void load_pictures(void)
{
    load_file(ram_06045C44, (void *)0x25c28740);
    pictures = (Picture *)0x26c66c;
    copy_later((void *)0x234188, (void *)0x25f00000, 16);
}
