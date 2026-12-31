/* 06027ED0: windows for the sprites; and the shifts of the colours, by which the screen fades. */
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

typedef struct {
    long red, green, blue;              /* 00: now, 16.16 */
    long red_step, green_step, blue_step;       /* 0C */
    short to_red, to_green, to_blue;    /* 18 */
    short left;                         /* 1E */
    char over;                          /* 20 */
} Fade;
extern Fade ram_060825BC, ram_060825E0;

extern Registers register_sets[2];
void start_div(long a, long b);
long end_div(void);

extern Registers *registers;
extern char changed;

/* 06027ED0: which windows cut the sprites, and how colours are mixed with them; pairs of a number and a value, 0 ends */
void set_sprite_options(long *options)
{
    Registers *r = registers;
    long code, v;

    while ((code = *options++) != 0) {
        v = *options++;
        switch (code) {
        case 33:
            r->windows_d4 = r->windows_d4 & ~0x8000 | v << 15;
            changed = 1;
            break;
        case 34:
            r->windows_d4 = r->windows_d4 & ~0x200 | v << 9;
            changed = 1;
            break;
        case 35:
            r->windows_d4 = r->windows_d4 & ~0x800 | v << 11;
            changed = 1;
            break;
        case 36:
            r->windows_d4 = r->windows_d4 & ~0x2000 | v << 13;
            changed = 1;
            break;
        case 37:
            r->windows_d4 = r->windows_d4 & ~0x100 | v << 8;
            changed = 1;
            break;
        case 38:
            r->windows_d4 = r->windows_d4 & ~0x400 | v << 10;
            changed = 1;
            break;
        case 39:
            r->windows_d4 = r->windows_d4 & ~0x1000 | v << 12;
            changed = 1;
            break;
        case 43:
            r->line_colour = r->line_colour & ~0x20 | v << 5;
            changed = 1;
            break;
        case 44:
            r->mixing = r->mixing & ~0x40 | v << 6;
            changed = 1;
            break;
        case 47:
            r->shift_planes = r->shift_planes & ~0x40 | v << 6;
            changed = 1;
            break;
        case 48:
            r->shift_choice = r->shift_choice & ~0x40 | v << 6;
            changed = 1;
            break;
        default:
            break;
        }
    }
}

/* 06028050: from one colour to another in so many pictures; the divider works meanwhile */
void fade_06028050(Fade *f, unsigned short from, unsigned short colour, int n)
{
    f->red = ((from & 31) - 16) << 20;
    f->to_red = ((colour & 31) - 16) << 4;
    start_div((f->to_red << 16) - f->red, n);
    f->green = ((from >> 5 & 31) - 16) << 20;
    f->to_green = ((colour >> 5 & 31) - 16) << 4;
    f->red_step = end_div();
    start_div((f->to_green << 16) - f->green, n);
    f->blue = ((from >> 10 & 31) - 16) << 20;
    f->to_blue = ((colour >> 10 & 31) - 16) << 4;
    f->green_step = end_div();
    start_div((f->to_blue << 16) - f->blue, n);
    f->left = n;
    f->over = 0;
    f->blue_step = end_div();
}

/* 06028154: the next step of both */
void step_fades(void)
{
    Registers *r = register_sets;
    Fade *f;
    short n;

    f = &ram_060825BC;
    if (f->over == 0) {
        if (f->left-- != 0) {
            f->red += f->red_step;
            f->green += f->green_step;
            f->blue += f->blue_step;
            *(Word *)0x25f80114 = (short)(f->red >> 16);
            *(Word *)0x25f80116 = (short)(f->green >> 16);
            *(Word *)0x25f80118 = (short)(f->blue >> 16);
        } else {
            *(Word *)0x25f80114 = n = f->to_red;
            *(Word *)0x25f80116 = f->to_green;
            *(Word *)0x25f80118 = f->to_blue;
            r[0].shifts[0] = n;
            r[0].shifts[1] = f->to_green;
            r[0].shifts[2] = f->to_blue;
            r[1].shifts[0] = f->to_red;
            r[1].shifts[1] = f->to_green;
            r[1].shifts[2] = f->to_blue;
            f->red = f->to_red << 16;
            f->green = f->to_green << 16;
            f->blue = f->to_blue << 16;
            f->over = 1;
        }
    }
    f = &ram_060825E0;
    if (f->over == 0) {
        if (f->left-- != 0) {
            f->red += f->red_step;
            f->green += f->green_step;
            f->blue += f->blue_step;
            *(Word *)0x25f8011a = (short)(f->red >> 16);
            *(Word *)0x25f8011c = (short)(f->green >> 16);
            *(Word *)0x25f8011e = (short)(f->blue >> 16);
        } else {
            *(Word *)0x25f8011a = n = f->to_red;
            *(Word *)0x25f8011c = f->to_green;
            *(Word *)0x25f8011e = f->to_blue;
            r[0].shifts[3] = n;
            r[0].shifts[4] = f->to_green;
            r[0].shifts[5] = f->to_blue;
            r[1].shifts[3] = f->to_red;
            r[1].shifts[4] = f->to_green;
            r[1].shifts[5] = f->to_blue;
            f->red = f->to_red << 16;
            f->green = f->to_green << 16;
            f->blue = f->to_blue << 16;
            f->over = 1;
        }
    }
}

/* no fading */
void clear_fades(void)
{
    Registers *r = register_sets, *s = &register_sets[1];
    r[0].shifts[-2] = s->shifts[-2] = 0x7f;
    s->shifts[-1] = 0;
    r[0].shifts[-1] = 0;
    ram_060825BC.over = 1;
    ram_060825E0.over = 1;
    ram_060825BC.red = 0;
    ram_060825BC.green = 0;
    ram_060825BC.blue = 0;
    ram_060825E0.red = 0;
    ram_060825E0.green = 0;
    ram_060825E0.blue = 0;
    ((volatile Word *)0x25f80114)[0] = 0;
    ((volatile Word *)0x25f80114)[1] = 0;
    ((volatile Word *)0x25f80114)[2] = 0;
    ((volatile Word *)0x25f80114)[3] = 0;
    ((volatile Word *)0x25f80114)[4] = 0;
    ((volatile Word *)0x25f80114)[5] = 0;
    r[0].shifts[0] = 0;
    r[0].shifts[1] = 0;
    r[0].shifts[2] = 0;
    r[0].shifts[3] = 0;
    r[0].shifts[4] = 0;
    r[0].shifts[5] = 0;
    s->shifts[0] = 0;
    s->shifts[1] = 0;
    s->shifts[2] = 0;
    s->shifts[3] = 0;
    s->shifts[4] = 0;
    s->shifts[5] = 0;
}
