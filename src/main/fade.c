/* 06028310: the shifts of the colours, by which the screen fades. */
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
    long unknown_00, unknown_04, unknown_08;
    char unknown_0c[20], unknown_20, unknown_21[3];
} Fade;
extern Fade ram_060825BC, ram_060825E0;

extern Registers register_sets[2];

/* no fading */
void clear_fades(void)
{
    Registers *r = register_sets, *s = &register_sets[1];
    r[0].colour_shift[0] = s->colour_shift[0] = 0x7f;
    s->colour_shift[1] = 0;
    r[0].colour_shift[1] = 0;
    ram_060825BC.unknown_20 = 1;
    ram_060825E0.unknown_20 = 1;
    ram_060825BC.unknown_00 = 0;
    ram_060825BC.unknown_04 = 0;
    ram_060825BC.unknown_08 = 0;
    ram_060825E0.unknown_00 = 0;
    ram_060825E0.unknown_04 = 0;
    ram_060825E0.unknown_08 = 0;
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
