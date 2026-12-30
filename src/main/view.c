/* 0602A396: where the four scroll planes stand and how large they are drawn; planes in files; the matrix for turning a plane */

#include "machine.h"

typedef struct {
    short unknown_00[16];
    short shown;                /* 20: a bit for each plane */
    short unknown_22[3];
    short cells_01, cells_23;                           /* 28: how the planes' cells are */
    short unknown_2c[2];
    short names_0, names_1, names_2, names_3;           /* 30: how a cell is told */
    short names_turning, unknown_3a;
    short map_high;             /* 3c: the high bits of the maps' addresses, 4 bits for each plane */
    short turning_map_high;     /* 3e: the same for the two turning planes */
    short maps_0ab, maps_0cd, maps_1ab, maps_1cd, maps_2ab, maps_2cd, maps_3ab, maps_3cd;       /* 40 */
    short turning_aab, turning_acd, turning_aef, turning_agh, turning_aij, turning_akl, turning_amn, turning_aop;       /* 50 */
    short turning_bab, turning_bcd, turning_bef, turning_bgh, turning_bij, turning_bkl, turning_bmn, turning_bop;       /* 60 */
    long x0, y0, zoom_x0, zoom_y0;                      /* 70 */
    long x1, y1, zoom_x1, zoom_y1;                      /* 80 */
    short x2, y2, x3, y3;                               /* 90 */
    short unknown_98[13], table_b2, table_b4;           /* B2 */
} View;

extern View *registers;
extern char changed;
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
void make_factors(int first, int last);
void start_fixed_div(long a, long b);
long end_div(void);
void set_plane_angles(short a, short b);
void turn_rotation(short a);
void add_frame_copy(int n);
void set_double_frame_copy(int n, void *from, void *other, void *to, short count);
void copy_words(void *from, void *to, int size);
void unpack_0601DEB4(void *from, void *to);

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

/* the four maps of a plane; how far apart they can begin depends on the size of the cells and of what tells them */
#define MAP_AT(a) ((long)(a) - 0x25e00000)
void set_maps(int number, long a, long b, long c, long d)
{
    short big, one, shift, high;
    long at;

    if (number == 0) {
        big = registers->cells_01 & 1;
        one = registers->names_0 & 0x8000;
    } else if (number == 1) {
        big = registers->cells_01 & 0x100;
        one = registers->names_1 & 0x8000;
    } else if (number == 2) {
        big = registers->cells_23 & 1;
        one = registers->names_2 & 0x8000;
    } else if (number == 3) {
        big = registers->cells_23 & 16;
        one = registers->names_3 & 0x8000;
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

void show_turning_plane(void)
{
    View *r = registers;

    r->shown = r->shown & ~32 | 32;
    changed = 1;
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

void init_rotation(Rotation *r);
/* 0602B4E8: which maps a turning plane is made of: sixteen, four across */
void set_turning_maps(int number, long *maps)
{
    View *r = registers;
    short big = r->cells_23 & 0x100;
    short one = r->names_turning & 0x8000;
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

/* 0602AD3C: how the display reads the first table of a turned plane; by number and value */
void set_turning_options(long *options)
{
    View *r = registers;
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
    View *r = registers;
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

void init_factors(long *a, long *b, int n);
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
