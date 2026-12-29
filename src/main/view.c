/* 0602A396: where the four scroll planes stand and how large they are drawn; planes in files; the matrix for turning a plane */

typedef struct {
    short unknown_00[16];
    short shown;                /* 20: a bit for each plane */
    short unknown_22[13];
    short map_high;             /* 3c: the high bits of the maps' addresses, 4 bits for each plane */
    short unknown_3e[25];
    long x0, y0, zoom_x0, zoom_y0;                      /* 70 */
    long x1, y1, zoom_x1, zoom_y1;                      /* 80 */
    short x2, y2, x3, y3;                               /* 90 */
} View;

extern View *registers;
extern char changed;
extern char plane;              /* the one that is meant */
extern long plane_matrix[12];
typedef struct { char which, turns_x, turns_z; } Turning;
extern Turning turning;
#define SINES ((long *)0x200000)    /* 4096 to a turn, and a quarter more for the cosines */
typedef struct { char unknown_00[28]; long matrix[21]; } Rotation;       /* the table that the display turns a plane by */
extern Rotation ram_060829A4[4];
extern char which;
extern long ram_06076E20, ram_06076E24, ram_06076E28;
extern long *ram_06084B68[];
long fixed_mul(long a, long b);
void init_plane_matrix(void);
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

void set_plane_map(int number, long at)
{
    short high = (at - 0x25e00000) >> 17 & 7;

    if (number == 0) registers->map_high = registers->map_high & 0xfff0 | high;
    else if (number == 1) registers->map_high = registers->map_high & 0xff0f | high << 4;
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
    long *m = plane_matrix;

    m[0] = 65536;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    m[4] = 65536;
    m[5] = 0;
    m[6] = 0;
    m[7] = 0;
    m[8] = 65536;
    m[9] = 0;
    m[10] = 0;
    m[11] = 0;
}

void turn_plane_x(short a)
{
    Turning *t = &turning;
    long *m = plane_matrix;
    long *table = SINES;
    long c = (table + 1024)[a & 4095], s = table[a & 4095];

    m[0] = 65536;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    m[4] = c;
    m[5] = -s;
    m[6] = 0;
    m[7] = s;
    m[8] = c;
    t->turns_z = 1;
}

void turn_plane_y(short a)
{
    Turning *t = &turning;
    long *m = plane_matrix;
    long *table = SINES;
    long c = (table + 1024)[a & 4095], s = table[a & 4095];

    m[0] = c;
    m[1] = 0;
    m[2] = s;
    m[3] = 0;
    m[4] = 65536;
    m[5] = 0;
    m[6] = -s;
    m[7] = 0;
    m[8] = c;
    t->turns_x = 1;
    t->turns_z = 1;
}

void turn_plane_z(short a)
{
    Turning *t = &turning;
    long *m = plane_matrix;
    long *table = SINES;
    long c = (table + 1024)[a & 4095], s = table[a & 4095];

    m[0] = c;
    m[1] = -s;
    m[2] = 0;
    m[3] = s;
    m[4] = c;
    m[5] = 0;
    m[6] = 0;
    m[7] = 0;
    m[8] = 65536;
    t->turns_z = 0;
}

void move_plane(long x, long y)
{
    long *m = plane_matrix;

    m[9] = x;
    m[10] = y;
}

void move_turning_plane(long x, long y, long z)
{
    Turning *t = &turning;
    long *m = plane_matrix;

    m[9] = x;
    m[10] = y;
    m[11] = z;
    t->turns_z = 1;
}

void scale_plane(long x, long y)
{
    long *m = plane_matrix;

    m[0] = fixed_mul(m[0], x);
    m[1] = fixed_mul(m[1], x);
    m[2] = fixed_mul(m[2], x);
    m[3] = fixed_mul(m[3], y);
    m[4] = fixed_mul(m[4], y);
    m[5] = fixed_mul(m[5], y);
}

void scale_turning_plane(long x, long y, long z)
{
    Turning *t = &turning;
    long *m = plane_matrix;

    m[0] = fixed_mul(m[0], x);
    m[1] = fixed_mul(m[1], x);
    m[2] = fixed_mul(m[2], x);
    m[3] = fixed_mul(m[3], y);
    m[4] = fixed_mul(m[4], y);
    m[5] = fixed_mul(m[5], y);
    m[6] = fixed_mul(m[6], z);
    m[7] = fixed_mul(m[7], z);
    m[8] = fixed_mul(m[8], z);
    t->turns_z = 1;
}

void start_turning(char how)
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
    short i = turning.which * 2 + which;
    Rotation *r = &ram_060829A4[i];
    long *m = plane_matrix;

    r->matrix[0] = m[0];
    r->matrix[1] = m[1];
    r->matrix[2] = m[2];
    r->matrix[3] = m[3];
    r->matrix[4] = m[4];
    r->matrix[5] = m[5];
    r->matrix[10] = m[9];
    r->matrix[11] = m[10];
}

void init_rotation(Rotation *r);

void init_rotations(int n, char *to)
{
    switch (n) {
    case 5:
        init_rotation(&ram_060829A4[2]);
        init_rotation(&ram_060829A4[3]);
        set_double_frame_copy(5, &ram_060829A4[2], &ram_060829A4[3], to + 128, 6);
        break;
    case 4:
        init_rotation(&ram_060829A4[0]);
        init_rotation(&ram_060829A4[1]);
        set_double_frame_copy(4, &ram_060829A4[0], &ram_060829A4[1], to, 6);
        break;
    }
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
