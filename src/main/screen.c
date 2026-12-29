/* 06032208: the registers of VDP2 are written to a copy in memory, and that goes to the chip once a frame together
   with a list of other things to copy. There are two copies: one is shown while the other is written. */
#include "machine.h"

typedef unsigned short Word;

typedef struct {
    Word tvmd, exten, tvstat, vrsize, hcnt, vcnt, unused_0c, ramctl;    /* 00 */
    long cyca0, cyca1, cycb0, cycb1;            /* 10 */
    Word bgon, mzctl, sfsel, sfcode, chctla, chctlb, bmpna, bmpnb;      /* 20 */
    Word pncn0, pncn1, pncn2, pncn3, pncr, plsz, mpofn, mpofr;          /* 30 */
    char maps[0x30];                            /* 40 */
    char scroll[0x28];                          /* 70 */
    long zoom_98, table_9c, table_a0, table_a4; /* 98 */
    long back_a8, back_ac;                      /* A8 */
    Word prisa_b0, b2, b4;
    short table_b6;
    long b8, table_bc;                          /* BC */
    char c0[0x16];
    short priority_d6;                          /* D6 */
    long table_d8, table_dc;                    /* D8 */
    char e0[0x40];
} Registers;                                    /* 288 bytes */

typedef struct Transfer Transfer;
struct Transfer {
    void *from[2];              /* the second is for the second copy, if there are two */
    void *to;                   /* 08 */
    short count;                /* 0C: in eights */
    char two;                   /* 0E */
    char waiting;               /* 0F */
    Transfer *next;             /* 10 */
};

extern Registers copies[2];
extern Registers *copy;
extern Transfer transfers[14], *first_transfer, *last_transfer;
extern char which, changed;
void ram_06028310(void);
void copy_words(void *from, void *to, int count);
void init_registers(void);
void clear_colours(void);
void clear_screen_memory(void);
void init_copies(void);
void init_copy(Registers *r);
void clear_transfers(void);
void empty_transfers(void);
void send_registers(void);
void update_copy(void);
void do_transfers(void);

void init_screen(void)
{
    init_registers();
    ram_06028310();
}

void init_registers(void)
{
    which = 0;
    copy = copies;
    init_copies();
    clear_screen_memory();
    clear_colours();
    clear_transfers();
    do {
        empty_transfers();
    } while (0);
}

void clear_screen_memory(void)
{
    long *p = (long *)0x25e00000;
    int n;

    for (n = 0; n < 0x20000; n++) *p++ = 0;
}

void clear_colours(void)
{
    long *p = (long *)0x25f00000;
    int n;

    for (n = 0; n < 0x400; n++) *p++ = 0;
}

void init_copies(void)
{
    init_copy(&copies[0]);
    init_copy(&copies[1]);
    send_registers();
}

void init_copy(Registers *r)
{
    set_gbr(r);
    gbr_write_long(0, (*(volatile Word *)0x25f80000 & 0x8000 | 1) << 16);
    gbr_write_long(4, 0);
    gbr_write_long(8, 0);
    gbr_write_long(12, 0x1300);
    gbr_write_long(16, -1);
    gbr_write_long(20, -1);
    gbr_write_long(24, -1);
    gbr_write_long(28, -1);
    gbr_write_long(32, 0);
    gbr_write_long(36, 0);
    gbr_write_long(40, 0);
    gbr_write_long(44, 0);
    gbr_write_long(48, 0);
    gbr_write_long(52, 0);
    gbr_write_long(56, 0);
    gbr_write_long(60, 0);
    gbr_write_long(64, 0);
    gbr_write_long(68, 0);
    gbr_write_long(72, 0);
    gbr_write_long(76, 0);
    gbr_write_long(80, 0);
    gbr_write_long(84, 0);
    gbr_write_long(88, 0);
    gbr_write_long(92, 0);
    gbr_write_long(96, 0);
    gbr_write_long(100, 0);
    gbr_write_long(104, 0);
    gbr_write_long(108, 0);
    gbr_write_long(112, 0);
    gbr_write_long(116, 0);
    gbr_write_long(120, 0x10000);
    gbr_write_long(124, 0x10000);
    gbr_write_long(128, 0);
    gbr_write_long(132, 0);
    gbr_write_long(136, 0x10000);
    gbr_write_long(140, 0x10000);
    gbr_write_long(144, 0);
    gbr_write_long(148, 0);
    gbr_write_long(152, 0);
    gbr_write_long(156, 0);
    gbr_write_long(160, 0);
    gbr_write_long(164, 0);
    gbr_write_long(168, 0);
    gbr_write_long(172, 0);
    gbr_write_long(176, 0);
    gbr_write_long(180, 0);
    gbr_write_long(184, 0);
    gbr_write_long(188, 0);
    gbr_write_long(192, 0);
    gbr_write_long(196, 0);
    gbr_write_long(200, 0);
    gbr_write_long(204, 0);
    gbr_write_long(208, 0);
    gbr_write_long(212, 0);
    gbr_write_long(216, 0);
    gbr_write_long(220, 0);
    gbr_write_long(224, 0x200000);
    gbr_write_long(228, 0);
    gbr_write_long(232, 0);
    gbr_write_long(236, 0);
    gbr_write_long(240, 0);
    gbr_write_long(244, 0);
    gbr_write_long(248, 0);
    gbr_write_long(252, 0);
    gbr_write_long(256, 0);
    gbr_write_long(260, 0);
    gbr_write_long(264, 0);
    gbr_write_long(268, 0);
}

void reset_transfers(void)
{
    clear_transfers();
    {
        Transfer *t = transfers;

        first_transfer = t;
        last_transfer = t;
        t->next = 0;
    }
}

void clear_transfers(void)
{
    Transfer *t = transfers;
    int n = 14;

    while (n--) {
        t->waiting = 0;
        t++;
    }
}

void empty_transfers(void)
{
    Transfer *t = transfers;

    first_transfer = t;
    last_transfer = t;
    t->next = 0;
}

void add_transfer(short n)
{
    int k = n;
    Transfer *t = &transfers[k], *last = last_transfer;

    if (t->waiting == 0) {
        last->next = t;
        last = last->next;
        last->waiting = 1;
        last->next = 0;
        last_transfer = last;
    }
}

void update_screen(void)
{
    Transfer *t;

    copy = &copies[which ^= 1];
    send_registers();
    if (changed) {
        update_copy();
        changed = 0;
    }
    do_transfers();
    t = transfers;
    first_transfer = t;
    last_transfer = t;
    t->next = 0;
}

/* not all of them: those that are only read, or not used, are passed over */
void send_registers(void)
{
    Word *from = (Word *)copy, *to = (Word *)0x25f80000;

    *to++ = *from++;
    *to = *from++;
    to += 2;
    from++;
    *to = *from++;
    to += 4;
    from += 3;
    *to++ = *from++;
    copy_words(from, to, 136);
}

void update_copy(void)
{
    Registers *from = &copies[which], *to = &copies[which ^ 1];

    copy_words(from, to, 56);
    copy_words(&from->zoom_98, &to->zoom_98, 68);
}

void do_transfers(void)
{
    Transfer *t = first_transfer, *next;
    int w = which;

    while ((next = t->next) != 0) {
        next->waiting = 0;
        if (next->two) copy_words(next->from[w], next->to, next->count * 8);
        else copy_words(next->from[0], next->to, next->count * 8);
        t = next;
    }
}

void wait_for_interrupt(void)
{
    set_imask(15);
    sleep();
}
