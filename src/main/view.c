/* 06029624: how the picture planes are shown, where they stand and how large they are drawn; planes in files; the matrix for turning a plane.
   Where a register has no better name, it is that in Sega's manual of the VDP2. */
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
    short map_high;             /* 3c: the high bits of the maps' addresses, 4 bits for each plane */
    short turning_map_high;     /* 3e: the same for the two turning planes */
    short maps_0ab, maps_0cd, maps_1ab, maps_1cd, maps_2ab, maps_2cd, maps_3ab, maps_3cd;       /* 40 */
    short turning_aab, turning_acd, turning_aef, turning_agh, turning_aij, turning_akl, turning_amn, turning_aop;       /* 50 */
    short turning_bab, turning_bcd, turning_bef, turning_bgh, turning_bij, turning_bkl, turning_bmn, turning_bop;       /* 60 */
    long x0, y0, zoom_x0, zoom_y0;                      /* 70 */
    long x1, y1, zoom_x1, zoom_y1;                      /* 80 */
    short x2, y2, x3, y3;                               /* 90 */
    short zmctl;           /* 98 */
    short scrctl;          /* 9A */
    char unknown_9c[20];
    short rpmd;            /* B0 */
    short table_b2, table_b4;
    char unknown_b6[26];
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
#include "machine.h"
extern char plane;              /* the one that is meant */
typedef struct { long xx, xy, xz, yx, yy, yz, zx, zy, zz, x, y, z; } PlaneMatrix;
extern PlaneMatrix plane_matrix;
typedef struct { char which, turns_x, turns_z; } Turning;
extern Turning turning;
extern long *ground_lines[2];
typedef struct { long sines[1024], cosines[4096]; } Sines;
#define SINES ((Sines *)0x200000)       /* 4096 to a turn, and a quarter more for the cosines */
typedef struct {
    long xst, yst, zst, dxst, dyst, dx, dy;             /* 00 */
    long xx, xy, xz, yx, yy, yz;        /* 1C */
    short ex, ey, ez, unknown_3a;                       /* 34: the eye */
    short px, py, pz, unknown_42;                       /* 3C: what it turns about */
    long x, y, unknown_4c[2], table, table_down, table_across, unknown_60[4];
} Rotation;       /* the table that the display turns a plane by */
extern Rotation ram_060829A4[4];
extern char which;
extern long ram_06076E20, ram_06076E24, ram_06076E28;
extern long *ram_06084B68[];
long fixed_mul(long a, long b);
long fixed_div(long a, long b);
extern long *tables_06082608[];
void init_plane_matrix(void);
void set_rotation(void);
void make_factors(int first, int last);
void start_fixed_div(long a, long b);
long end_div(void);
void set_plane_angles(short a, short b);
void turn_rotation(short a);
void add_frame_copy(int n);
void set_double_frame_copy(int n, void *from, void *other, void *to, short count);
void copy_words(void *from, void *to, int size);
void unpack_0601DEB4(void *from, void *to);
/* the four maps of a plane; how far apart they can begin depends on the size of the cells and of what tells them */
#define MAP_AT(a) ((long)(a) - 0x25e00000)
void init_rotation(Rotation *r);
void init_factors(long *a, long *b, int n);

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

void set_plane_place(long x, long y)
{
    if (plane == 0) {
        registers->x0 = x;
        registers->y0 = y;
    } else if (plane == 1) {
        registers->x1 = x;
        registers->y1 = y;
    } else if (plane == 2) {
        registers->x2 = x;
        registers->y2 = y;
    } else if (plane == 3) {
        registers->x3 = x;
        registers->y3 = y;
    }
}

void set_plane_zoom(long x, long y)
{
    if (plane == 0) {
        registers->zoom_x0 = x;
        registers->zoom_y0 = y;
    } else if (plane == 1) {
        registers->zoom_x1 = x;
        registers->zoom_y1 = y;
    }
}

void set_maps(int number, long a, long b, long c, long d)
{
    short big, one, shift, high;
    long at;

    if (number == 0) {
        big = registers->chctla & 1;
        one = registers->pncn0 & 0x8000;
    } else if (number == 1) {
        big = registers->chctla & 0x100;
        one = registers->pncn1 & 0x8000;
    } else if (number == 2) {
        big = registers->chctlb & 1;
        one = registers->pncn2 & 0x8000;
    } else if (number == 3) {
        big = registers->chctlb & 16;
        one = registers->pncn3 & 0x8000;
    }
    if (one) {
        if (!big) shift = 13;
        else shift = 11;
    } else {
        if (!big) shift = 14;
        else shift = 12;
    }
    at = MAP_AT(a);
    high = at >> shift + 6 & 7;
    if (number == 0) {
        registers->map_high = registers->map_high & 0xfff0 | high;
        registers->maps_0ab = (MAP_AT(b) >> shift & 63) << 8 | at >> shift & 63;
        registers->maps_0cd = (MAP_AT(d) >> shift & 63) << 8 | MAP_AT(c) >> shift & 63;
    } else if (number == 1) {
        registers->map_high = registers->map_high & 0xff0f | high << 4;
        registers->maps_1ab = (MAP_AT(b) >> shift & 63) << 8 | at >> shift & 63;
        registers->maps_1cd = (MAP_AT(d) >> shift & 63) << 8 | MAP_AT(c) >> shift & 63;
    } else if (number == 2) {
        registers->map_high = registers->map_high & 0xf0ff | high << 8;
        registers->maps_2ab = (MAP_AT(b) >> shift & 63) << 8 | at >> shift & 63;
        registers->maps_2cd = (MAP_AT(d) >> shift & 63) << 8 | MAP_AT(c) >> shift & 63;
    } else if (number == 3) {
        registers->map_high = registers->map_high & 0x0fff | high << 12;
        registers->maps_3ab = (MAP_AT(b) >> shift & 63) << 8 | at >> shift & 63;
        registers->maps_3cd = (MAP_AT(d) >> shift & 63) << 8 | MAP_AT(c) >> shift & 63;
    }
}

void set_plane_map(int number, long at)
{
    unsigned long n = (short)((at - 0x25e00000) >> 17 & 7);
    short high = n;

    if (!number) registers->map_high = registers->map_high & 0xfff0 | high;
    else if (number == 1) registers->map_high = registers->map_high & 0xff0f | high << 4;
}

/* 0602A71A: every line of a plane a bit further to the side, so that it leans by an angle */
void lean_plane(short a)
{
    long *to = tables_06082608[which];
    long step, n;
    int i = 45;

    if (a < 2048) a = -a;
    else a = 4096 - a;
    if (a > 170) a = 170;
    else if (a < -170) a = -170;
    step = fixed_div(SINES->sines[a & 4095], SINES->cosines[a & 4095]);
    n = -(step * 172);
    step *= 8;
    *to = n;
    to++;
    while (i--) {
        n += step;
        *to++ = n;
    }
}

/* 0602A7D6: for each line, how far away the ground is there, and how much of it goes by */
void make_ground_lines(short a)
{
    long *to = ground_lines[which];
    long r;
    int i = a & 4095;
    long far;
    long *sines;
    int n;

    sines = (long *)0x200000;
    far = sines[i + 1024] * 191;
    for (n = 112; n > -112; n--) {
        r = fixed_div(far, sines[i] * n + far);
        *to++ = (0x10000 - r) * 160;
        *to++ = r;
    }
}

void copy_large_pages(void **from, char *to)
{
    void *p;

    while (p = *from++) {
        copy_words(p, to, 4096);
        to = to + 8192;
    }
}

void copy_small_pages(void **from, char *to)
{
    void *p;

    while (p = *from++) {
        copy_words(p, to, 1024);
        to = to + 2048;
    }
}

void unpack_large_pages(void **from, char *to)
{
    void *p;

    while (p = *from++) {
        unpack_0601DEB4(p, to);
        to = to + 8192;
    }
}

void unpack_small_pages(void **from, char *to)
{
    void *p;

    while (p = *from++) {
        unpack_0601DEB4(p, to);
        to = to + 2048;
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

void show_turning_plane(void)
{
    Registers *r = registers;

    r->bgon = r->bgon & ~32 | 32;
    changed = 1;
}

/* 0602AD3C: how the display reads the first table of a turned plane; by number and value */
void set_turning_options(long *options)
{
    Registers *r = registers;
    long code, v;

    while ((code = *options++) != 0) {
        v = *options++;
        switch (code) {
        case 31:
            r->table_b4 = r->table_b4 & ~0x1 | v;
            changed = 1;
            break;
        case 29:
            r->table_b4 = r->table_b4 & ~0xc | v << 2;
            changed = 1;
            break;
        case 28:
            r->table_b4 = r->table_b4 & ~0x10 | v << 4;
            changed = 1;
            break;
        case 30:
            r->table_b4 = r->table_b4 & ~0x2 | v << 1;
            changed = 1;
            break;
        case 24:
            r->table_b2 = r->table_b2 & ~0x1 | v;
            changed = 1;
            break;
        case 25:
            r->table_b2 = r->table_b2 & ~0x2 | v << 1;
            changed = 1;
            break;
        case 26:
            r->table_b2 = r->table_b2 & ~0x4 | v << 2;
            changed = 1;
            break;
        }
    }
}

/* and the second */
void set_second_turning_options(long *options)
{
    Registers *r = registers;
    long code, v;

    while ((code = *options++) != 0) {
        v = *options++;
        switch (code) {
        case 31:
            r->table_b4 = r->table_b4 & ~0x100 | v << 8;
            changed = 1;
            break;
        case 29:
            r->table_b4 = r->table_b4 & ~0xc00 | v << 10;
            changed = 1;
            break;
        case 28:
            r->table_b4 = r->table_b4 & ~0x1000 | v << 12;
            changed = 1;
            break;
        case 30:
            r->table_b4 = r->table_b4 & ~0x200 | v << 9;
            changed = 1;
            break;
        case 24:
            r->table_b2 = r->table_b2 & ~0x100 | v << 8;
            changed = 1;
            break;
        case 25:
            r->table_b2 = r->table_b2 & ~0x200 | v << 9;
            changed = 1;
            break;
        case 26:
            r->table_b2 = r->table_b2 & ~0x400 | v << 10;
            changed = 1;
            break;
        }
    }
}

void init_plane_matrix(void)
{
    PlaneMatrix *m = &plane_matrix;

    m->xx = 65536;
    m->xy = 0;
    m->xz = 0;
    m->yx = 0;
    m->yy = 65536;
    m->yz = 0;
    m->zx = 0;
    m->zy = 0;
    m->zz = 65536;
    m->x = 0;
    m->y = 0;
    m->z = 0;
}

void turn_plane_x(short a)
{
    Turning *t = &turning;
    PlaneMatrix *m = &plane_matrix;
    Sines *table = SINES;
    long s = table->sines[a & 4095], c = table->cosines[a & 4095];

    m->xx = 65536;
    m->xy = 0;
    m->xz = 0;
    m->yx = 0;
    m->yy = c;
    m->yz = -s;
    m->zx = 0;
    m->zy = s;
    m->zz = c;
    t->turns_z = 1;
}

void turn_plane_y(short a)
{
    int i;
    Turning *t = &turning;
    PlaneMatrix *m = &plane_matrix;
    Sines *table = SINES;
    long s = table->sines[a & 4095], c = table->cosines[a & 4095];

    m->xx = c;
    i = 0;
    m->xy = i;
    m->xz = s;
    m->yx = i;
    m->yy = 65536;
    m->yz = i;
    m->zx = -s;
    m->zy = i;
    m->zz = c;
    i = 1;
    t->turns_x = i;
    t->turns_z = i;
}

void turn_plane_z(short a)
{
    Turning *t = &turning;
    PlaneMatrix *m = &plane_matrix;
    Sines *table = SINES;
    long s = table->sines[a & 4095], c = table->cosines[a & 4095];

    m->xx = c;
    m->xy = -s;
    m->xz = 0;
    m->yx = s;
    m->yy = c;
    m->yz = 0;
    m->zx = 0;
    m->zy = 0;
    m->zz = 65536;
    t->turns_z = 0;
}

/* 0602B010: a plane turned by two angles */
void set_plane_angles(short a, short b)
{
    Turning *t = &turning;
    PlaneMatrix *m = &plane_matrix;
    long sa, ca, sb, cb;

    sa = SINES->sines[a & 4095];
    ca = SINES->cosines[a & 4095];
    sb = SINES->sines[b & 4095];
    cb = SINES->cosines[b & 4095];
    m->xx = cb;
    m->xy = fixed_mul(-ca, sb);
    m->xz = fixed_mul(sa, sb);
    m->yx = sb;
    m->yy = fixed_mul(ca, cb);
    m->yz = fixed_mul(-sa, cb);
    m->zx = 0;
    m->zy = sa;
    m->zz = ca;
    t->turns_z = 1;
}

void set_plane_angles_0602B0B0(short a, short b)
{
    Turning *t = &turning;
    PlaneMatrix *m = &plane_matrix;
    long sa, ca, sb, cb;

    sa = SINES->sines[a & 4095];
    ca = SINES->cosines[a & 4095];
    sb = SINES->sines[b & 4095];
    cb = SINES->cosines[b & 4095];
    m->xx = fixed_mul(ca, cb);
    m->xy = -sb;
    m->xz = fixed_mul(sa, cb);
    m->yx = fixed_mul(ca, sb);
    m->yy = cb;
    m->yz = fixed_mul(sa, sb);
    m->zx = -sa;
    m->zy = 0;
    m->zz = ca;
    t->turns_x = 1;
    t->turns_z = 1;
}

/* 0602B158: turned about the middle */
void turn_rotation(short a)
{
    Turning *t = &turning;
    short i = t->which * 2 + which;
    Rotation *r = &ram_060829A4[i];
    long c, s;
    int n;

    n = a & 4095;
    c = SINES->cosines[n];
    s = SINES->sines[n];
    r->xst = -(c * r->px) + s * r->py + (r->px << 16);
    r->yst = -(s * r->px) - c * r->py + (r->py << 16);
    r->dxst = -s;
    r->dyst = c;
    r->dx = c;
    r->dy = s;
    if (t->turns_x) {
        r->table = r->xst + ram_06076E28 + 0x230000;
        r->table_down = -s;
        r->table_across = c;
    } else {
        r->table = r->yst + ram_06076E28 + 0x640000;
        r->table_down = c;
        r->table_across = s;
    }
    t->turns_z = 2;
}

void move_plane(long x, long y)
{
    PlaneMatrix *m = &plane_matrix;

    m->x = x;
    m->y = y;
}

void move_turning_plane(long x, long y, long z)
{
    Turning *t = &turning;
    PlaneMatrix *m = &plane_matrix;

    m->x = x;
    m->y = y;
    m->z = z;
    t->turns_z = 1;
}

void scale_plane(long x, long y)
{
    PlaneMatrix *m = &plane_matrix;

    m->xx = fixed_mul(m->xx, x);
    m->xy = fixed_mul(m->xy, x);
    m->xz = fixed_mul(m->xz, x);
    m->yx = fixed_mul(m->yx, y);
    m->yy = fixed_mul(m->yy, y);
    m->yz = fixed_mul(m->yz, y);
}

void scale_turning_plane(long x, long y, long z)
{
    Turning *t = &turning;
    PlaneMatrix *m = &plane_matrix;

    m->xx = fixed_mul(m->xx, x);
    m->xy = fixed_mul(m->xy, x);
    m->xz = fixed_mul(m->xz, x);
    m->yx = fixed_mul(m->yx, y);
    m->yy = fixed_mul(m->yy, y);
    m->yz = fixed_mul(m->yz, y);
    m->zx = fixed_mul(m->zx, z);
    m->zy = fixed_mul(m->zy, z);
    m->zz = fixed_mul(m->zz, z);
    t->turns_z = 1;
}

void start_turning(int how)
{
    turning.which = how;
    turning.turns_x = 0;
    turning.turns_z = 0;
    init_plane_matrix();
    if (turning.which == 0) ram_06076E28 = ram_06076E20 << 16;
    else if (turning.which == 1) ram_06076E28 = ram_06076E24 << 16;
}

/* 0602B388: what the display turns a plane by, for this picture */
void update_rotation(void)
{
    short i = turning.which * 2 + which;
    Rotation *r = &ram_060829A4[i];
    Turning *t = &turning;

    switch (t->turns_z) {
    case 0:
        r->xst = 0;
        r->yst = 0;
        r->zst = 0;
        r->dxst = 0;
        r->dyst = 0x10000;
        r->dx = 0x10000;
        r->dy = 0;
        break;
    case 1:
        r->xst = 0;
        r->yst = 0;
        r->zst = 0;
        r->dxst = 0;
        r->dyst = 0x10000;
        r->dx = 0x10000;
        r->dy = 0;
        if (t->turns_x) {
            r->table = r->xst + ram_06076E28;
            r->table_down = 0;
            r->table_across = 0x10000;
            make_factors(0, 322);
        } else {
            r->table = r->yst + ram_06076E28;
            r->table_down = 0x10000;
            r->table_across = 0;
            make_factors(0, 226);
        }
        break;
    case 2:
        if (t->turns_x) make_factors(-35, 389);
        else make_factors(-100, 324);
        break;
    }
    set_rotation();
    if (t->which == 0) add_frame_copy(4);
    else if (t->which == 1) add_frame_copy(5);
}

void set_rotation(void)
{
    Rotation *r = &ram_060829A4[(short)(turning.which * 2 + which)];
    PlaneMatrix *m = &plane_matrix;

    r->xx = m->xx;
    r->xy = m->xy;
    r->xz = m->xz;
    r->yx = m->yx;
    r->yy = m->yy;
    r->yz = m->yz;
    r->x = m->x;
    r->y = m->y;
}

/* 0602B4E8: which maps a turning plane is made of: sixteen, four across */
void set_turning_maps(int number, long *maps)
{
    Registers *r = registers;
    short big = r->chctlb & 0x100;
    short one = r->pncr & 0x8000;
    short shift, high;

    if (one) {
        if (!big) shift = 13;
        else shift = 11;
    } else {
        if (!big) shift = 14;
        else shift = 12;
    }
    high = MAP_AT(maps[0]) >> shift + 6 & 7;
    if (number == 0) {
        r->turning_map_high = r->turning_map_high & 0xfff0 | high;
        r->turning_aab = (MAP_AT(maps[1]) >> shift & 63) << 8 | MAP_AT(maps[0]) >> shift & 63;
        r->turning_acd = (MAP_AT(maps[3]) >> shift & 63) << 8 | MAP_AT(maps[2]) >> shift & 63;
        r->turning_aef = (MAP_AT(maps[5]) >> shift & 63) << 8 | MAP_AT(maps[4]) >> shift & 63;
        r->turning_agh = (MAP_AT(maps[7]) >> shift & 63) << 8 | MAP_AT(maps[6]) >> shift & 63;
        r->turning_aij = (MAP_AT(maps[9]) >> shift & 63) << 8 | MAP_AT(maps[8]) >> shift & 63;
        r->turning_akl = (MAP_AT(maps[11]) >> shift & 63) << 8 | MAP_AT(maps[10]) >> shift & 63;
        r->turning_amn = (MAP_AT(maps[13]) >> shift & 63) << 8 | MAP_AT(maps[12]) >> shift & 63;
        r->turning_aop = (MAP_AT(maps[15]) >> shift & 63) << 8 | MAP_AT(maps[14]) >> shift & 63;
    } else if (number == 1) {
        r->turning_map_high = r->turning_map_high & 0xff0f | high << 4;
        r->turning_bab = (MAP_AT(maps[1]) >> shift & 63) << 8 | MAP_AT(maps[0]) >> shift & 63;
        r->turning_bcd = (MAP_AT(maps[3]) >> shift & 63) << 8 | MAP_AT(maps[2]) >> shift & 63;
        r->turning_bef = (MAP_AT(maps[5]) >> shift & 63) << 8 | MAP_AT(maps[4]) >> shift & 63;
        r->turning_bgh = (MAP_AT(maps[7]) >> shift & 63) << 8 | MAP_AT(maps[6]) >> shift & 63;
        r->turning_bij = (MAP_AT(maps[9]) >> shift & 63) << 8 | MAP_AT(maps[8]) >> shift & 63;
        r->turning_bkl = (MAP_AT(maps[11]) >> shift & 63) << 8 | MAP_AT(maps[10]) >> shift & 63;
        r->turning_bmn = (MAP_AT(maps[13]) >> shift & 63) << 8 | MAP_AT(maps[12]) >> shift & 63;
        r->turning_bop = (MAP_AT(maps[15]) >> shift & 63) << 8 | MAP_AT(maps[14]) >> shift & 63;
    }
    changed = 1;
}

void init_rotations(int n, char *to)
{
    Rotation *r;

    switch (n) {
    case 5:
        r = &ram_060829A4[2];
        init_rotation(r);
        r++;
        init_rotation(r);
        set_double_frame_copy(5, &ram_060829A4[2], &ram_060829A4[3], to + 128, 6);
        /* and on into the next: as it was, or forgotten */
    case 4:
        r = ram_060829A4;
        init_rotation(r);
        r++;
        init_rotation(r);
        set_double_frame_copy(4, ram_060829A4, &ram_060829A4[1], to, 6);
        break;
    }
}

void init_rotation(Rotation *r)
{
    set_gbr(r);
    gbr_write_long(0, 0);
    gbr_write_long(4, 0);
    gbr_write_long(8, 0);
    gbr_write_long(12, 0);
    gbr_write_long(16, 65536);
    gbr_write_long(20, 65536);
    gbr_write_long(24, 0);
    gbr_write_long(28, 65536);
    gbr_write_long(32, 0);
    gbr_write_long(36, 0);
    gbr_write_long(40, 0);
    gbr_write_long(44, 65536);
    gbr_write_long(48, 0);
    gbr_write_long(52, 0xb00070);
    gbr_write_long(56, 0xaf0000);
    gbr_write_long(60, 0xb00070);
    gbr_write_long(64, 0);
    gbr_write_long(68, 0);
    gbr_write_long(72, 0);
    gbr_write_long(76, 65536);
    gbr_write_long(80, 65536);
    gbr_write_long(84, 0);
    gbr_write_long(88, 0);
    gbr_write_long(92, 0);
    gbr_write_long(96, 0);
    gbr_write_long(100, 0);
    gbr_write_long(104, 0);
    gbr_write_long(108, 65536);
}

void set_factors(int n, long *a, long *b, void *to, int count)
{
    set_double_frame_copy(n, a, b, to, count);
    init_factors(a, b, count * 4);
    if (n == 6) {
        ram_06084B68[0] = a;
        ram_06084B68[1] = b;
    } else if (n == 7) {
        ram_06084B68[2] = a;
        ram_06084B68[3] = b;
    }
}

void init_factors(long *a, long *b, int n)
{
    long *p, *q;

    p = a;
    q = b;
    while (n--) {
        *p++ = 65536;
        *q++ = 65536;
    }
}

/* 0602B928: how far away each line is, from the first to the last: what the display multiplies by there */
void make_factors(int first, int last)
{
    Turning *t = &turning;
    int n = t->which * 2 + which;
    Rotation *r = &ram_060829A4[(short)n];
    PlaneMatrix *m = &plane_matrix;
    long above, below;
    long *to;
    int count;

    above = (r->ex - r->px) * m->zx + (r->ey - r->py) * m->zy + (r->ez - r->pz) * m->zz + (r->pz << 16) + m->z;
    to = ram_06084B68[n];
    count = last - first;
    if (t->turns_x) {
        below = m->zx * (r->ex - first + 1) + m->zy * r->ey;
        below += fixed_mul(m->zz, (r->ez << 16) - r->zst);
        while (count--) {
            below -= m->zx;
            *to++ = fixed_div(above, below);
        }
    } else {
        below = m->zx * r->ex + m->zy * (r->ey - first + 1);
        below += fixed_mul(m->zz, (r->ez << 16) - r->zst);
        while (count--) {
            below -= m->zy;
            *to++ = fixed_div(above, below);
        }
    }
}

/* 0602BA7C: the same with the divider working meanwhile */
void make_factors_faster(int first, int count)
{
    int n = (short)(turning.which * 2 + which);
    Rotation *r = &ram_060829A4[n];
    PlaneMatrix *m = &plane_matrix;
    long above, below;
    long *to;
    long pz = r->pz;

    above = m->zx * (r->ex - r->px) + m->zy * (r->ey - r->py) + m->zz * (r->ez - pz) + (pz << 16) + m->z;
    to = ram_06084B68[n];
    below = m->zx * (r->ex - first) + m->zy * r->ey;
    below += fixed_mul(m->zz, (r->ez << 16) - r->zst);
    while (count--) {
        start_fixed_div(above, below);
        below -= m->zx;
        *to++ = end_div();
    }
}

/* 0602BB86: a plane as it's seen from a place, so turned */
void look_at_plane(long *at, short *angles)
{
    short i = turning.which * 2 + which;
    Rotation *r = &ram_060829A4[i];
    PlaneMatrix *m = &plane_matrix;
    struct { long x, y, z; } d, *s;

    set_plane_angles(-0x400 - angles[0], -angles[1]);
    turn_rotation(-angles[2]);
    s = &d;
    s->x = r->ex - r->px;
    s->y = r->ey - r->py;
    s->z = r->ez - r->pz;
    m->x = (at[0] << 8) - m->xx * s->x - m->xy * s->y - m->xz * s->z - (r->px << 16);
    m->y = (at[2] << 8) - m->yx * s->x - m->yy * s->y - m->yz * s->z - (r->py << 16);
    m->z = (at[1] << 8) - m->zx * s->x - m->zy * s->y - m->zz * s->z - (r->pz << 16);
}

/* the top byte of each: what shows how it went, up to 424 */
int copy_0602BC9C(short *from)
{
    int n = 424, rest;
    long *to = ram_06084B68[turning.which * 2 + which];

    while (*to < 0) {
        *to &= 0x80ffffff;
        to++;
        if (--n == 0) return 323;
    }
    rest = 323 - n;
    if (from) {
        while (n--) {
            *to = (*from & 127) << 24 | *to & 0x80ffffff;
            to++;
            from++;
        }
    }
    return rest;
}
