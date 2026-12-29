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
typedef struct { char unknown_00, turns_x, turns_z; } Turning;
extern Turning turning;
#define SINES ((long *)0x200000)    /* 4096 to a turn, and a quarter more for the cosines */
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
