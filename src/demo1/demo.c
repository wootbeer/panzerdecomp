/* 06094BAC: what goes by in the first demonstration: the sea, and shapes that are drawn simpler when they are far */
#include "demo.h"
extern char ram_060966FC[], ram_060956FC[];
extern char ram_0609AF34[];
extern long ram_0609A788[], ram_0609A7B4[], ram_0609A7C0[], ram_0609A708[], ram_0609A748[];
extern void *ram_0609A6FC[];
typedef struct {
    void *near, *far;
    long *move;                         /* 08 */
    long count;                         /* 0C: its frames */
    long depth;                         /* 10: where it gets to be far */
    long *depths;                       /* 14: where it gets another colour */
} Model;
typedef struct { Model *model; Path *path; } Part;
typedef struct {
    TASK
    Demo *demo;
    long unknown_14, unknown_18;
    Part *part;                         /* 1C */
    char unknown_20[152];
    long now;                           /* B8 */
} Shown;
typedef struct { short c[20]; } Darker;
extern long ram_0609A7CC[];
extern Darker ram_0609AD7C[];
void turn_06094E80(long *at, short *angle);
Darker *shades_06095146(long *depths, long depth);

typedef struct {
    TASK
    Task *parent;
    Place place;                        /* 14 */
    long line;                          /* 34 */
    long at[3];                         /* 38 */
} Sea1;

void step_06094BAC(Sea1 *t)
{
    Place *p = &t->place;

    switch (t->step) {
    case 0:
        copy_later(ram_060966FC, (void *)0x25c78000, 8192);
        copy_later(ram_060956FC, (void *)0x25f00000, 2048);
        set_display_4(ram_0609A788);
        set_turning_options(ram_0609A7B4);
        set_second_turning_options(ram_0609A7C0);
        unpack_0601DEB4((long)ram_0609AF34, (void *)0x25e40000);
        unpack_small_pages(ram_0609A6FC, (char *)0x25e60000);
        registers->ramctl = registers->ramctl & 0xff00 | 0xb4, changed = 1;
        registers->cycle_a0 = 0x3fff7fff, changed = 1;
        set_turning_maps(0, ram_0609A708);
        set_turning_maps(1, ram_0609A748);
        set_factors(6, FACTORS->first, FACTORS->second, (void *)0x25e20000, 128);
        init_rotations(5, (char *)0x25e24000);
        *(short *)0x25e25000 = 0x500, registers->lines = registers->lines & 0xfff80000 | 0x12800;
        *(short *)0x25e25002 = 0x7231;
        registers->back = registers->back & 0xfff80000 | 0x12801;
        registers->ccctl = registers->ccctl & ~0x100 | (1 ? 0x100 : 0), changed = 1;
        registers->order_f0 = 0x404;
        registers->order_f2 = 0x404;
        registers->order_f4 = 0x404;
        registers->order_f6 = 0x404, changed = 1;
        registers->planes_f8 = 0;
        registers->planes_fa = 0x700;
        registers->planes_fc = 3, changed = 1;
        t->step++;
    case 1:
        if (ram_0607FB58[0] == 0) p->turn[0] = -11;
        else p->turn[0] = ram_0607FB58[0];
        p->turn[1] = ram_0607FB58[1];
        p->turn[2] = ram_0607FB58[2];
        t->at[0] = ram_0607FB4C[0];
        t->at[1] = ram_0607FB4C[1];
        t->at[2] += 0x180;
        start_turning(0);
        turn_06094E80(t->at, ram_0607FB58);
        add_frame_copy(6);
        update_rotation();
        t->line = copy_0602BC9C(0);
        p->at[0] = -(ram_0607FB58[1] << 13);
        p->at[1] = (239 - t->line) << 16;
        start_turning(1);
        turn_plane_z(-p->turn[2]);
        MOVE_PLANE(p)
        update_rotation();
        break;
    }
}

void turn_06094E80(long *at, short *angle)
{
    Rotation *r = &ram_060829A4[(short)(turning.which * 2 + which)];
    PlaneMatrix *m = &plane_matrix;
    struct { long x, y, z; } d;

    set_plane_angles(-1024 - angle[0], -angle[1]);
    scale_plane(0x4000, 0x4000);
    turn_rotation(-angle[2]);
    d.x = r->ex - r->px;
    d.y = r->ey - r->py;
    d.z = r->ez - r->pz;
    m->x = (at[0] << 9) - m->xx * d.x - m->xy * d.y - m->xz * d.z - (r->px << 16);
    m->y = (at[2] << 9) - m->yx * d.x - m->yy * d.y - m->yz * d.z - (r->py << 16);
    m->z = (at[1] << 8) - m->zx * d.x - m->zy * d.y - m->zz * d.z - (r->pz << 16);
}

void show_colours_06094FB4(Task *t)
{
    set_06011412(5, ram_0609A7CC, 0, 0);
    ram_0607FBBC = 15;
}

void draw_06094FCC(Shown *t)
{
    long at[3], *m;
    int now = t->demo->now;
    Path *path = t->part->path;
    Model *model = t->part->model;
    Darker *shades;

    if (!path) return;
    push_matrix();
    if (path->x) translate_top_x(path->x[now]);
    if (path->y) translate_top_y(path->y[now]);
    if (path->z) translate_top_z(path->z[now]);
    if (path->az) rotate_top_z(path->az[now]);
    if (path->ay) rotate_top_y(path->ay[now]);
    if (path->ax) rotate_top_x(path->ax[now]);
    m = (long *)top_matrix;
    at[0] = (*(Matrix *)m)[9];
    at[1] = (*(Matrix *)m)[10];
    at[2] = (*(Matrix *)m)[11];
    shades = shades_06095146(model->depths, at[2]);
    if (at[2] < model->depth) DRAW_MOVING(model->near, model->move, t->now, (long)shades)
    else DRAW_MOVING(model->far, 0, 0, (long)shades)
    pop_matrix();
    if (++t->now >= model->count) t->now = 0;
}

Darker *shades_06095146(long *depths, long depth)
{
    int n;

    for (n = 0; depth > depths[n]; n++) ;
    return &ram_0609AD7C[n];
}

void nothing_0609516C(Task *t)
{
}
