/* 06028050: the shifts of the colours, by which the screen fades. */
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
    char e0[0x30];
    short colour_shift[8];                       /* 110: which planes, which of the two; red, green, blue of each */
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
    Registers *s;
    Fade *f;
    short high;

    f = &ram_060825BC;
    if (f->over == 0) {
        if (f->left-- != 0) {
            f->red += f->red_step;
            f->green += f->green_step;
            f->blue += f->blue_step;
            *(Word *)0x25f80114 = high = (unsigned long)f->red >> 16;
            *(Word *)0x25f80116 = high = (unsigned long)f->green >> 16;
            *(Word *)0x25f80118 = high = (unsigned long)f->blue >> 16;
        } else {
            *(Word *)0x25f80114 = f->to_red;
            *(Word *)0x25f80116 = f->to_green;
            *(Word *)0x25f80118 = f->to_blue;
            s = r;
            s->colour_shift[2] = f->to_red;
            s->colour_shift[3] = f->to_green;
            s->colour_shift[4] = f->to_blue;
            s = r + 1;
            s->colour_shift[2] = f->to_red;
            s->colour_shift[3] = f->to_green;
            s->colour_shift[4] = f->to_blue;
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
            *(Word *)0x25f8011a = high = (unsigned long)f->red >> 16;
            *(Word *)0x25f8011c = high = (unsigned long)f->green >> 16;
            *(Word *)0x25f8011e = high = (unsigned long)f->blue >> 16;
        } else {
            *(Word *)0x25f8011a = f->to_red;
            *(Word *)0x25f8011c = f->to_green;
            *(Word *)0x25f8011e = f->to_blue;
            s = r;
            s->colour_shift[5] = f->to_red;
            s->colour_shift[6] = f->to_green;
            s->colour_shift[7] = f->to_blue;
            s = r + 1;
            s->colour_shift[5] = f->to_red;
            s->colour_shift[6] = f->to_green;
            s->colour_shift[7] = f->to_blue;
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
    r[0].colour_shift[0] = s->colour_shift[0] = 0x7f;
    s->colour_shift[1] = 0;
    r[0].colour_shift[1] = 0;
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
    r[0].colour_shift[2] = 0;
    r[0].colour_shift[3] = 0;
    r[0].colour_shift[4] = 0;
    r[0].colour_shift[5] = 0;
    r[0].colour_shift[6] = 0;
    r[0].colour_shift[7] = 0;
    s->colour_shift[2] = 0;
    s->colour_shift[3] = 0;
    s->colour_shift[4] = 0;
    s->colour_shift[5] = 0;
    s->colour_shift[6] = 0;
    s->colour_shift[7] = 0;
}
