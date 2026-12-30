/* 06029624: how a picture plane is shown. The names of the registers are those in Sega's manual of the VDP2. */
typedef struct {
    char unknown_00[32];
    short bgon;            /* 20 */
    short mzctl;           /* 22 */
    short sfsel;           /* 24 */
    char unknown_26[2];
    short chctla;          /* 28 */
    short chctlb;          /* 2A */
    short bmpna;           /* 2C */
    short bmpnb;           /* 2E */
    short pncn0;           /* 30 */
    short pncn1;           /* 32 */
    short pncn2;           /* 34 */
    short pncn3;           /* 36 */
    short pncr;            /* 38 */
    short plsz;            /* 3A */
    char unknown_3c[92];
    short zmctl;           /* 98 */
    short scrctl;          /* 9A */
    char unknown_9c[20];
    short rpmd;            /* B0 */
    char unknown_b2[30];
    short wctla;           /* D0 */
    short wctlb;           /* D2 */
    short wctlc;           /* D4 */
    char unknown_d6[12];
    short sdctl;           /* E2 */
    short craofa;          /* E4 */
    short craofb;          /* E6 */
    short lnclen;          /* E8 */
    short sfprmd;          /* EA */
    short ccctl;           /* EC */
    short sfccmd;          /* EE */
    char unknown_f0[24];
    short ccrna;           /* 108 */
    short ccrnb;           /* 10A */
    short ccrr;            /* 10C */
    char unknown_10e[2];
    short clofen;          /* 110 */
    short clofsl;          /* 112 */
} Registers;

extern Registers *registers;
extern char changed;

/* plane 0: options, each a number and a value; 0: the end */
void set_display(long *options)
{
    long kind, value;
    Registers *r = registers;

    r->bgon = r->bgon & ~1 | 1;
    changed = 1;
    while (kind = *options++) {
        value = *options++;
        switch (kind) {
        case 1:                 /* colour 0 is shown */
            r->bgon = r->bgon & ~0x100 | value << 8;
            changed = 1;
            break;
        case 2:                 /* how many colours */
            r->chctla = r->chctla & ~0x70 | value << 4;
            changed = 1;
            break;
        case 3:                 /* the bitmap's size */
            r->chctla = r->chctla & ~0xc | value << 2;
            changed = 1;
            break;
        case 4:                 /* a bitmap, no cells */
            r->chctla = r->chctla & ~2 | value << 1;
            changed = 1;
            break;
        case 5:                 /* cells of 2 by 2 */
            r->chctla = r->chctla & ~1 | value;
            changed = 1;
            break;
        case 6:                 /* one word for a cell */
            r->pncn0 = r->pncn0 & ~0x8000 | value << 15;
            changed = 1;
            break;
        case 7:                 /* more numbers, no flipping */
            r->pncn0 = r->pncn0 & ~0x4000 | value << 14;
            changed = 1;
            break;
        case 8:                 /* priority of single cells */
            r->pncn0 = r->pncn0 & ~0x200 | value << 9;
            changed = 1;
            break;
        case 9:                 /* calculation of single cells */
            r->pncn0 = r->pncn0 & ~0x100 | value << 8;
            changed = 1;
            break;
        case 10:                 /* palette */
            r->pncn0 = r->pncn0 & ~0xe0 | value << 5;
            changed = 1;
            break;
        case 11:                 /* higher bits of the cell numbers */
            r->pncn0 = r->pncn0 & ~0x1f | value;
            changed = 1;
            break;
        case 12:                 /* size of a page */
            r->plsz = r->plsz & ~3 | value;
            changed = 1;
            break;
        case 16:                 /* bitmap: palette */
            r->bmpna = r->bmpna & ~7 | value;
            changed = 1;
            break;
        case 14:                 /* bitmap: priority */
            r->bmpna = r->bmpna & ~0x20 | value << 5;
            changed = 1;
            break;
        case 15:                 /* bitmap: calculation */
            r->bmpna = r->bmpna & ~0x10 | value << 4;
            changed = 1;
            break;
        case 17:                 /* mosaic */
            r->mzctl = r->mzctl & ~1 | value;
            changed = 1;
            break;
        case 18:                 /* may be made smaller */
            r->zmctl = r->zmctl & ~3 | value;
            changed = 1;
            break;
        case 19:                 /* lines between two of the table */
            r->scrctl = r->scrctl & ~0x30 | value << 4;
            changed = 1;
            break;
        case 20:                 /* zoom of lines */
            r->scrctl = r->scrctl & ~8 | value << 3;
            changed = 1;
            break;
        case 21:                 /* lines up and down */
            r->scrctl = r->scrctl & ~4 | value << 2;
            changed = 1;
            break;
        case 22:                 /* lines to the side */
            r->scrctl = r->scrctl & ~2 | value << 1;
            changed = 1;
            break;
        case 23:                 /* columns up and down */
            r->scrctl = r->scrctl & ~1 | value;
            changed = 1;
            break;
        case 33:                 /* windows: both or one of them */
            r->wctla = r->wctla & ~0x80 | value << 7;
            changed = 1;
            break;
        case 34:                 /* window 0 */
            r->wctla = r->wctla & ~2 | value << 1;
            changed = 1;
            break;
        case 35:                 /* window 1 */
            r->wctla = r->wctla & ~8 | value << 3;
            changed = 1;
            break;
        case 36:                 /* the sprites' window */
            r->wctla = r->wctla & ~0x20 | value << 5;
            changed = 1;
            break;
        case 37:                 /* window 0: outside */
            r->wctla = r->wctla & ~1 | value;
            changed = 1;
            break;
        case 38:                 /* window 1: outside */
            r->wctla = r->wctla & ~4 | value << 2;
            changed = 1;
            break;
        case 39:                 /* the sprites' window: outside */
            r->wctla = r->wctla & ~0x10 | value << 4;
            changed = 1;
            break;
        case 40:                 /* where the colours begin */
            r->craofa = r->craofa & ~7 | value;
            changed = 1;
            break;
        case 41:                 /* which special code */
            r->sfsel = r->sfsel & ~1 | value;
            changed = 1;
            break;
        case 42:                 /* how priority is chosen */
            r->sfprmd = r->sfprmd & ~3 | value;
            changed = 1;
            break;
        case 43:                 /* the line colour */
            r->lnclen = r->lnclen & ~1 | value;
            changed = 1;
            break;
        case 44:                 /* colour calculation */
            r->ccctl = r->ccctl & ~1 | value;
            changed = 1;
            break;
        case 45:                 /* its ratio */
            r->ccrna = r->ccrna & ~0x1f | value;
            changed = 1;
            break;
        case 46:                 /* how calculation is chosen */
            r->sfccmd = r->sfccmd & ~3 | value;
            changed = 1;
            break;
        case 47:                 /* colour change */
            r->clofen = r->clofen & ~1 | value;
            changed = 1;
            break;
        case 48:                 /* which of the two */
            r->clofsl = r->clofsl & ~1 | value;
            changed = 1;
            break;
        case 49:                 /* shadow */
            r->sdctl = r->sdctl & ~1 | value;
            changed = 1;
            break;
        default:
            break;
        }
    }
}

/* plane 1 */
void set_display_1(long *options)
{
    long kind, value;
    Registers *r = registers;

    r->bgon = r->bgon & ~2 | 2;
    changed = 1;
    while (kind = *options++) {
        value = *options++;
        switch (kind) {
        case 1:
            r->bgon = r->bgon & ~0x200 | value << 9;
            changed = 1;
            break;
        case 2:
            r->chctla = r->chctla & ~0x3000 | value << 12;
            changed = 1;
            break;
        case 3:
            r->chctla = r->chctla & ~0xc00 | value << 10;
            changed = 1;
            break;
        case 4:
            r->chctla = r->chctla & ~0x200 | value << 9;
            changed = 1;
            break;
        case 5:
            r->chctla = r->chctla & ~0x100 | value << 8;
            changed = 1;
            break;
        case 6:
            r->pncn1 = r->pncn1 & ~0x8000 | value << 15;
            changed = 1;
            break;
        case 7:
            r->pncn1 = r->pncn1 & ~0x4000 | value << 14;
            changed = 1;
            break;
        case 8:
            r->pncn1 = r->pncn1 & ~0x200 | value << 9;
            changed = 1;
            break;
        case 9:
            r->pncn1 = r->pncn1 & ~0x100 | value << 8;
            changed = 1;
            break;
        case 10:
            r->pncn1 = r->pncn1 & ~0xe0 | value << 5;
            changed = 1;
            break;
        case 11:
            r->pncn1 = r->pncn1 & ~0x1f | value;
            changed = 1;
            break;
        case 12:
            r->plsz = r->plsz & ~0xc | value << 2;
            changed = 1;
            break;
        case 16:
            r->bmpna = r->bmpna & ~0x700 | value << 8;
            changed = 1;
            break;
        case 14:
            r->bmpna = r->bmpna & ~0x2000 | value << 13;
            changed = 1;
            break;
        case 15:
            r->bmpna = r->bmpna & ~0x1000 | value << 12;
            changed = 1;
            break;
        case 17:
            r->mzctl = r->mzctl & ~2 | value << 1;
            changed = 1;
            break;
        case 18:
            r->zmctl = r->zmctl & ~0x300 | value << 8;
            changed = 1;
            break;
        case 19:
            r->scrctl = r->scrctl & ~0x3000 | value << 12;
            changed = 1;
            break;
        case 20:
            r->scrctl = r->scrctl & ~0x800 | value << 11;
            changed = 1;
            break;
        case 21:
            r->scrctl = r->scrctl & ~0x400 | value << 10;
            changed = 1;
            break;
        case 22:
            r->scrctl = r->scrctl & ~0x200 | value << 9;
            changed = 1;
            break;
        case 23:
            r->scrctl = r->scrctl & ~0x100 | value << 8;
            changed = 1;
            break;
        case 33:
            r->wctla = r->wctla & ~0x8000 | value << 15;
            changed = 1;
            break;
        case 34:
            r->wctla = r->wctla & ~0x200 | value << 9;
            changed = 1;
            break;
        case 35:
            r->wctla = r->wctla & ~0x800 | value << 11;
            changed = 1;
            break;
        case 36:
            r->wctla = r->wctla & ~0x2000 | value << 13;
            changed = 1;
            break;
        case 37:
            r->wctla = r->wctla & ~0x100 | value << 8;
            changed = 1;
            break;
        case 38:
            r->wctla = r->wctla & ~0x400 | value << 10;
            changed = 1;
            break;
        case 39:
            r->wctla = r->wctla & ~0x1000 | value << 12;
            changed = 1;
            break;
        case 40:
            r->craofa = r->craofa & ~0x70 | value << 4;
            changed = 1;
            break;
        case 41:
            r->sfsel = r->sfsel & ~2 | value << 1;
            changed = 1;
            break;
        case 42:
            r->sfprmd = r->sfprmd & ~0xc | value << 2;
            changed = 1;
            break;
        case 43:
            r->lnclen = r->lnclen & ~2 | value << 1;
            changed = 1;
            break;
        case 44:
            r->ccctl = r->ccctl & ~2 | value << 1;
            changed = 1;
            break;
        case 45:
            r->ccrna = r->ccrna & ~0x1f00 | value << 8;
            changed = 1;
            break;
        case 46:
            r->sfccmd = r->sfccmd & ~0xc | value << 2;
            changed = 1;
            break;
        case 47:
            r->clofen = r->clofen & ~2 | value << 1;
            changed = 1;
            break;
        case 48:
            r->clofsl = r->clofsl & ~2 | value << 1;
            changed = 1;
            break;
        case 49:
            r->sdctl = r->sdctl & ~2 | value << 1;
            changed = 1;
            break;
        default:
            break;
        }
    }
}

/* plane 2 */
void set_display_2(long *options)
{
    long kind, value;
    Registers *r = registers;

    r->bgon = r->bgon & ~4 | 4;
    changed = 1;
    while (kind = *options++) {
        value = *options++;
        switch (kind) {
        case 1:
            r->bgon = r->bgon & ~0x400 | value << 10;
            changed = 1;
            break;
        case 2:
            r->chctlb = r->chctlb & ~2 | value << 1;
            changed = 1;
            break;
        case 5:
            r->chctlb = r->chctlb & ~1 | value;
            changed = 1;
            break;
        case 6:
            r->pncn2 = r->pncn2 & ~0x8000 | value << 15;
            changed = 1;
            break;
        case 7:
            r->pncn2 = r->pncn2 & ~0x4000 | value << 14;
            changed = 1;
            break;
        case 8:
            r->pncn2 = r->pncn2 & ~0x200 | value << 9;
            changed = 1;
            break;
        case 9:
            r->pncn2 = r->pncn2 & ~0x100 | value << 8;
            changed = 1;
            break;
        case 10:
            r->pncn2 = r->pncn2 & ~0xe0 | value << 5;
            changed = 1;
            break;
        case 11:
            r->pncn2 = r->pncn2 & ~0x1f | value;
            changed = 1;
            break;
        case 12:
            r->plsz = r->plsz & ~0x30 | value << 4;
            changed = 1;
            break;
        case 17:
            r->mzctl = r->mzctl & ~4 | value << 2;
            changed = 1;
            break;
        case 33:
            r->wctlb = r->wctlb & ~0x80 | value << 7;
            changed = 1;
            break;
        case 34:
            r->wctlb = r->wctlb & ~2 | value << 1;
            changed = 1;
            break;
        case 35:
            r->wctlb = r->wctlb & ~8 | value << 3;
            changed = 1;
            break;
        case 36:
            r->wctlb = r->wctlb & ~0x20 | value << 5;
            changed = 1;
            break;
        case 37:
            r->wctlb = r->wctlb & ~1 | value;
            changed = 1;
            break;
        case 38:
            r->wctlb = r->wctlb & ~4 | value << 2;
            changed = 1;
            break;
        case 39:
            r->wctlb = r->wctlb & ~0x10 | value << 4;
            changed = 1;
            break;
        case 40:
            r->craofa = r->craofa & ~0x700 | value << 8;
            changed = 1;
            break;
        case 41:
            r->sfsel = r->sfsel & ~4 | value << 2;
            changed = 1;
            break;
        case 42:
            r->sfprmd = r->sfprmd & ~0x30 | value << 4;
            changed = 1;
            break;
        case 43:
            r->lnclen = r->lnclen & ~4 | value << 2;
            changed = 1;
            break;
        case 44:
            r->ccctl = r->ccctl & ~4 | value << 2;
            changed = 1;
            break;
        case 45:
            r->ccrnb = r->ccrnb & ~0x1f | value;
            changed = 1;
            break;
        case 46:
            r->sfccmd = r->sfccmd & ~0x30 | value << 4;
            changed = 1;
            break;
        case 47:
            r->clofen = r->clofen & ~4 | value << 2;
            changed = 1;
            break;
        case 48:
            r->clofsl = r->clofsl & ~4 | value << 2;
            changed = 1;
            break;
        case 49:
            r->sdctl = r->sdctl & ~4 | value << 2;
            changed = 1;
            break;
        default:
            break;
        }
    }
}

/* plane 3 */
void set_display_3(long *options)
{
    long kind, value;
    Registers *r = registers;

    r->bgon = r->bgon & ~8 | 8;
    changed = 1;
    while (kind = *options++) {
        value = *options++;
        switch (kind) {
        case 1:
            r->bgon = r->bgon & ~0x800 | value << 11;
            changed = 1;
            break;
        case 2:
            r->chctlb = r->chctlb & ~0x20 | value << 5;
            changed = 1;
            break;
        case 5:
            r->chctlb = r->chctlb & ~0x10 | value << 4;
            changed = 1;
            break;
        case 6:
            r->pncn3 = r->pncn3 & ~0x8000 | value << 15;
            changed = 1;
            break;
        case 7:
            r->pncn3 = r->pncn3 & ~0x4000 | value << 14;
            changed = 1;
            break;
        case 8:
            r->pncn3 = r->pncn3 & ~0x200 | value << 9;
            changed = 1;
            break;
        case 9:
            r->pncn3 = r->pncn3 & ~0x100 | value << 8;
            changed = 1;
            break;
        case 10:
            r->pncn3 = r->pncn3 & ~0xe0 | value << 5;
            changed = 1;
            break;
        case 11:
            r->pncn3 = r->pncn3 & ~0x1f | value;
            changed = 1;
            break;
        case 12:
            r->plsz = r->plsz & ~0xc0 | value << 6;
            changed = 1;
            break;
        case 17:
            r->mzctl = r->mzctl & ~8 | value << 3;
            changed = 1;
            break;
        case 33:
            r->wctlb = r->wctlb & ~0x8000 | value << 15;
            changed = 1;
            break;
        case 34:
            r->wctlb = r->wctlb & ~0x200 | value << 9;
            changed = 1;
            break;
        case 35:
            r->wctlb = r->wctlb & ~0x800 | value << 11;
            changed = 1;
            break;
        case 36:
            r->wctlb = r->wctlb & ~0x2000 | value << 13;
            changed = 1;
            break;
        case 37:
            r->wctlb = r->wctlb & ~0x100 | value << 8;
            changed = 1;
            break;
        case 38:
            r->wctlb = r->wctlb & ~0x400 | value << 10;
            changed = 1;
            break;
        case 39:
            r->wctlb = r->wctlb & ~0x1000 | value << 12;
            changed = 1;
            break;
        case 40:
            r->craofa = r->craofa & ~0x7000 | value << 12;
            changed = 1;
            break;
        case 41:
            r->sfsel = r->sfsel & ~8 | value << 3;
            changed = 1;
            break;
        case 42:
            r->sfprmd = r->sfprmd & ~0xc0 | value << 6;
            changed = 1;
            break;
        case 43:
            r->lnclen = r->lnclen & ~8 | value << 3;
            changed = 1;
            break;
        case 44:
            r->ccctl = r->ccctl & ~8 | value << 3;
            changed = 1;
            break;
        case 45:
            r->ccrnb = r->ccrnb & ~0x1f00 | value << 8;
            changed = 1;
            break;
        case 46:
            r->sfccmd = r->sfccmd & ~0xc0 | value << 6;
            changed = 1;
            break;
        case 47:
            r->clofen = r->clofen & ~8 | value << 3;
            changed = 1;
            break;
        case 48:
            r->clofsl = r->clofsl & ~8 | value << 3;
            changed = 1;
            break;
        case 49:
            r->sdctl = r->sdctl & ~8 | value << 3;
            changed = 1;
            break;
        default:
            break;
        }
    }
}

/* 0602A9AC: the plane that turns */
void set_display_4(long *options)
{
    long kind, value;
    Registers *r = registers;

    r->bgon = r->bgon & ~0x10 | 0x10;
    changed = 1;
    while (kind = *options++) {
        value = *options++;
        switch (kind) {
        case 1:                 /* colour 0 is shown */
            r->bgon = r->bgon & ~0x1000 | value << 12;
            changed = 1;
            break;
        case 2:                 /* how many colours */
            r->chctlb = r->chctlb & ~0x7000 | value << 12;
            changed = 1;
            break;
        case 3:                 /* the bitmap's size */
            r->chctlb = r->chctlb & ~0x400 | value << 10;
            changed = 1;
            break;
        case 4:                 /* a bitmap, no cells */
            r->chctlb = r->chctlb & ~0x200 | value << 9;
            changed = 1;
            break;
        case 5:                 /* cells of 2 by 2 */
            r->chctlb = r->chctlb & ~0x100 | value << 8;
            changed = 1;
            break;
        case 6:                 /* one word for a cell */
            r->pncr = r->pncr & ~0x8000 | value << 15;
            changed = 1;
            break;
        case 7:
            r->pncr = r->pncr & ~0x4000 | value << 14;
            changed = 1;
            break;
        case 8:
            r->pncr = r->pncr & ~0x200 | value << 9;
            changed = 1;
            break;
        case 9:
            r->pncr = r->pncr & ~0x100 | value << 8;
            changed = 1;
            break;
        case 10:
            r->pncr = r->pncr & ~0xe0 | value << 5;
            changed = 1;
            break;
        case 11:
            r->pncr = r->pncr & ~0x1f | value;
            changed = 1;
            break;
        case 12:                /* the planes' size */
            r->plsz = r->plsz & ~0x300 | value << 8;
            changed = 1;
            break;
        case 13:                /* what is beyond them */
            r->plsz = r->plsz & ~0xc00 | value << 10;
            changed = 1;
            break;
        case 16:
            r->bmpnb = r->bmpnb & ~0x7 | value;
            changed = 1;
            break;
        case 14:
            r->bmpnb = r->bmpnb & ~0x20 | value << 5;
            changed = 1;
            break;
        case 15:
            r->bmpnb = r->bmpnb & ~0x10 | value << 4;
            changed = 1;
            break;
        case 17:                /* mosaic */
            r->mzctl = r->mzctl & ~0x10 | value << 4;
            changed = 1;
            break;
        case 27:                /* which of the two tables turns it */
            r->rpmd = r->rpmd & ~0x3 | value;
            changed = 1;
            break;
        case 33:                /* windows */
            r->wctlc = r->wctlc & ~0x80 | value << 7;
            changed = 1;
            break;
        case 34:
            r->wctlc = r->wctlc & ~0x2 | value << 1;
            changed = 1;
            break;
        case 35:
            r->wctlc = r->wctlc & ~0x8 | value << 3;
            changed = 1;
            break;
        case 36:
            r->wctlc = r->wctlc & ~0x20 | value << 5;
            changed = 1;
            break;
        case 37:
            r->wctlc = r->wctlc & ~0x1 | value;
            changed = 1;
            break;
        case 38:
            r->wctlc = r->wctlc & ~0x4 | value << 2;
            changed = 1;
            break;
        case 39:
            r->wctlc = r->wctlc & ~0x10 | value << 4;
            changed = 1;
            break;
        case 40:                /* where its colours begin */
            r->craofb = r->craofb & ~0x7 | value;
            changed = 1;
            break;
        case 41:
            r->sfsel = r->sfsel & ~0x10 | value << 4;
            changed = 1;
            break;
        case 42:
            r->sfprmd = r->sfprmd & ~0x300 | value << 8;
            changed = 1;
            break;
        case 43:
            r->lnclen = r->lnclen & ~0x10 | value << 4;
            changed = 1;
            break;
        case 44:                /* how it is mixed */
            r->ccctl = r->ccctl & ~0x10 | value << 4;
            changed = 1;
            break;
        case 45:
            r->ccrr = value;
            changed = 1;
            break;
        case 46:
            r->sfccmd = r->sfccmd & ~0x300 | value << 8;
            changed = 1;
            break;
        case 47:                /* the shift of the colours */
            r->clofen = r->clofen & ~0x10 | value << 4;
            changed = 1;
            break;
        case 48:
            r->clofsl = r->clofsl & ~0x10 | value << 4;
            changed = 1;
            break;
        case 49:                /* shadows */
            r->sdctl = r->sdctl & ~0x10 | value << 4;
            changed = 1;
            break;
        default:
            break;
        }
    }
}
