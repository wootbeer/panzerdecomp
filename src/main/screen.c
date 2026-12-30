/* 06032208: the registers of VDP2 are written to a copy in memory, and that goes to the chip once a frame together
   with a list of other things to copy. There are two sets: one is shown while the other is written. */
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
    char c0[0x14];
    short windows_d4, priority_d6;              /* D4 */
    long table_d8, table_dc;                    /* D8 */
    char e0[8];
    short line_colour, unknown_ea, mixing;      /* E8 */
    char ee[0x22];
    short shift_planes, shift_choice;           /* 110: which planes change colour, which of the two shifts */
    short shifts[6];                            /* 114: red, green, blue of each */
} Registers;                                    /* 288 bytes */

typedef struct Transfer Transfer;
struct Transfer {
    void *from[2];              /* the second is for the second set, if there are two */
    void *to;                   /* 08 */
    short count;                /* 0C: in eights */
    char two;                   /* 0E */
    char waiting;               /* 0F */
    Transfer *next;             /* 10 */
};

extern Registers register_sets[2];
extern Registers *registers;
extern Transfer transfers[14], *first_transfer, *last_transfer;
extern char which, changed;
extern long ram_06076E20, ram_06076E24;
void clear_fades(void);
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
    clear_fades();
}

void init_registers(void)
{
    which = 0;
    registers = register_sets;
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
    init_copy(&register_sets[0]);
    init_copy(&register_sets[1]);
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

/* where in VDP2's memory a table is: the registers have it in halves */
void set_table(int what, long at)
{
    Registers *r = registers;

    at = at - 0x25e00000 >> 1;
    switch (what) {
    case 1:
        r->table_a0 = at;
        break;
    case 2:
        r->table_a4 = at;
        break;
    case 3:
        r->table_9c = at;
        break;
    case 4:
    case 5:
        r->table_bc = at;
        break;
    case 6:
        r->table_b6 = r->table_b6 & ~7 | at / 0x20000;
        changed = 1;
        ram_06076E20 = at * 2 % 0x40000 >> 2;
        break;
    case 7:
        r->table_b6 = r->table_b6 & ~0x700 | at / 0x20000 << 8;
        changed = 1;
        ram_06076E24 = at * 2 % 0x40000 >> 2;
        break;
    case 8:
        r->back_a8 = r->back_a8 & 0xfff80000 | at;
        break;
    case 9:
        r->back_ac = r->back_ac & 0xfff80000 | at;
        break;
    case 10:
        r->table_d8 = at;
        break;
    case 11:
        r->table_dc = at;
        break;
    default:
        break;
    }
    changed = 1;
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

void set_frame_copy(int n, void *from, void *to, short count)
{
    Transfer *t = &transfers[(short)n];

    t->two = 0;
    t->from[0] = from;
    t->to = to;
    t->count = count;
    t->next = 0;
    set_table(n, (long)to);
}

void set_double_frame_copy(int n, void *from, void *other, void *to, short count)
{
    Transfer *t = &transfers[(short)n];

    t->two = 1;
    t->from[0] = from;
    t->from[1] = other;
    t->to = to;
    t->count = count;
    t->next = 0;
    set_table(n, (long)to);
}

void add_frame_copy(short n)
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

void update_screen(void)
{
    Transfer *t;

    registers = &register_sets[which ^= 1];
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
    Word *from = (Word *)registers, *to = (Word *)0x25f80000;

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
    Registers *from = &register_sets[which ^ 1], *to = &register_sets[which];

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

/* a list of pairs (what, value), 0 at its end */
void set_priorities(long *p)
{
    Registers *r = registers;
    long what, value;

    while ((what = *p++) != 0) {
        value = *p++;
        switch (what) {
        case 0x21:
            r->priority_d6 = r->priority_d6 & ~0x80 | value << 7;
            changed = 1;
            break;
        case 0x22:
            r->priority_d6 = r->priority_d6 & ~2 | value << 1;
            changed = 1;
            break;
        case 0x23:
            r->priority_d6 = r->priority_d6 & ~8 | value << 3;
            changed = 1;
            break;
        case 0x25:
            r->priority_d6 = r->priority_d6 & ~1 | value;
            changed = 1;
            break;
        case 0x26:
            r->priority_d6 = r->priority_d6 & ~4 | value << 2;
            changed = 1;
            break;
        }
    }
}

/* 060327B8: which planes are mixed with what's below them, by number and value */
void set_mixing_options(long *options)
{
    Registers *r = registers;
    long code, v;

    while ((code = *options++) != 0) {
        v = *options++;
        switch (code) {
        case 33:
            r->priority_d6 = r->priority_d6 & ~0x8000 | v << 15;
            changed = 1;
            break;
        case 34:
            r->priority_d6 = r->priority_d6 & ~0x200 | v << 9;
            changed = 1;
            break;
        case 35:
            r->priority_d6 = r->priority_d6 & ~0x800 | v << 11;
            changed = 1;
            break;
        case 36:
            r->priority_d6 = r->priority_d6 & ~0x2000 | v << 13;
            changed = 1;
            break;
        case 37:
            r->priority_d6 = r->priority_d6 & ~0x100 | v << 8;
            changed = 1;
            break;
        case 38:
            r->priority_d6 = r->priority_d6 & ~0x400 | v << 10;
            changed = 1;
            break;
        case 39:
            r->priority_d6 = r->priority_d6 & ~0x1000 | v << 12;
            changed = 1;
            break;
        }
    }
}
