/* 06094BAC: what goes by in the second demonstration: the sea, ships and flyers, some of them on fire */
#include "demo.h"
extern char ram_06097700[], ram_06096700[];
extern char ram_0609E264[];
extern long ram_0609B78C[], ram_0609B7C8[], ram_0609B7DC[], ram_0609B70C[], ram_0609B74C[];
extern void *ram_0609B700[];
extern long ram_0609B7E0[];
typedef struct { short xa, ya, width, height; unsigned short picture; } Shape;
typedef struct { long *x, *y, *z, unknown_0c; } Part;   /* where one part is, picture by picture */
typedef struct { long by[3]; short wait, kind; } NextBurst;
typedef struct {
    TASK
    Task *parent;
    long wait;                          /* 14: until the next */
    long left;                          /* 18: how many */
    NextBurst *next_one;                /* 1C */
    long *from;                         /* 20 */
} Bursts;
typedef struct {
    TASK
    Task *parent;
    long at[3];                         /* 14 */
    char unknown_20[84];
    signed char now, wait;              /* 74 */
    short time, colour;                 /* 76 */
    char is_near;                       /* 7A */
} Fire;
extern long ram_0609BB68[], ram_0609BCB4[];
extern NextBurst ram_0609BB80[];
extern char ram_0609BC60[], ram_0609BEE0[];
extern short ram_0609BCB0[], ram_0609BCB2[], ram_0609BF80[], ram_0609BF82[];
extern Moment ram_0609BD88[], ram_0609BE68[], ram_0609DA6C[];
extern Shape ram_0609D8D4[7];
extern Part ram_0609D91C[9];
extern short ram_0609D9AC[];
int is_in_view(long width, long depth);
void draw_0601D4E8(Shape *s, unsigned short control, unsigned short mode, unsigned short colour, void *shades);
void draw_0601D788(void *s, unsigned short control, unsigned short mode, unsigned short colour, void *shades);
void step_0601B340(Bursts *t);
void step_06095D0E(Puff *t);
void step_06095DA8(Puff *t);
void step_06095E6C(Puff *t);
void step_06095EC4(Fire *t);
void step_06096122(Puff *t);
void splash_06095C64(Flying *t, long *at, int n);
void add_trail_06096108(Task *t, long *at);
#pragma inline(add_trail_06096108)

void step_06094BAC(Sea *t)
{
    short *turn = (short *)&ram_0607FB58;
    Place *p = &t->place;

    switch (t->step) {
    case 0:
        copy_later(ram_06097700, (void *)0x25c78000, 8192);
        copy_later(ram_06096700, (void *)0x25f00000, 2048);
        set_display_4(ram_0609B78C);
        set_turning_options(ram_0609B7C8);
        set_second_turning_options(ram_0609B7DC);
        unpack_0601DEB4((long)ram_0609E264, (void *)0x25e40000);
        unpack_small_pages(ram_0609B700, (char *)0x25e60000);
        registers->ramctl = registers->ramctl & 0xff00 | 0xb4, changed = 1;
        registers->cycle_a0 = 0x3fff7fff, changed = 1;
        set_turning_maps(0, ram_0609B70C);
        set_turning_maps(1, ram_0609B74C);
        set_factors(6, FACTORS->first, FACTORS->second, (void *)0x25e20000, 128);
        init_rotations(5, (char *)0x25e24000);
        *(short *)0x25e25000 = 0x500, registers->lines = registers->lines & 0xfff80000 | 0x12800;
        *(short *)0x25e25002 = 0xc21;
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
        if (turn[0] == 0) p->turn[0] = -11;
        else p->turn[0] = turn[0];
        p->turn[1] = turn[1];
        p->turn[2] = turn[2];
        start_turning(0);
        look_at_plane(ram_0607FB4C, p->turn);
        add_frame_copy(6);
        update_rotation();
        t->line = copy_0602BC9C(ram_0609B7E0);
        p->x = -(turn[1] << 13);
        p->y = (239 - t->line) << 16;
        start_turning(1);
        turn_plane_z(-p->turn[2]);
        move_plane(p->x, p->y);
        update_rotation();
        break;
    }
}

void show_colours_06094E74(Task *t)
{
    set_06011412(5, ram_0609BB68, 0, 0);
    ram_0607FBBC = 15;
}

void add_06094E8C(Flying *t)
{
    int now = t->demo->now;
    Path *path = t->path;
    Puff *p = (Puff *)add_task(t, step_06095DA8);

    p->at[0] = path->x[now];
    p->at[1] = path->y[now];
    p->at[2] = path->z[now];
    PLAY(22, 127)
}

void add_06094F0C(Flying *t)
{
    int now = t->demo->now;
    Path *path = t->path;
    Puff *p = (Puff *)add_task(t, step_06095E6C);

    p->at[0] = path->x[now];
    p->at[1] = path->y[now];
    p->at[2] = path->z[now];
    PLAY(19, 127)
}

void add_06094F80(Flying *t)
{
    int now = t->demo->now;
    Path *path = t->path;
    Bursts *b;

    t->at[0] = path->x[now];
    t->at[1] = path->y[now];
    t->at[2] = path->z[now];
    b = (Bursts *)add_task(t, step_0601B340);
    b->next_one = ram_0609BB80;
    b->left = 14;
    b->from = t->at;
    PLAY(20, 127)
}

void step_06094FF4(Flying *t)
{
    int now = t->demo->now;
    Path *path = t->path;

    switch (t->step) {
    case 0:
        PLAY(17, 127)
        t->step++;
        break;
    case 1:
        break;
    }
    push_matrix();
    translate_top_x(path->x[now]);
    translate_top_y(path->y[now]);
    translate_top_z(path->z[now]);
    draw_0601D788(&ram_0609BC60[(char)((char)(now & 7) * 10)], 4096, ram_0609BCB0[0], ram_0609BCB2[0], 0);
    pop_matrix();
}

void step_060950DC(Flying *t)
{
    int now = t->demo->now;
    Path *path = t->path;

    push_matrix();
    translate_top_x(path->x[now]);
    translate_top_y(path->y[now]);
    translate_top_z(path->z[now]);
    rotate_top_z(path->az[now]);
    rotate_top_y(path->ay[now]);
    rotate_top_x(path->ax[now]);
    DRAW_MOVING((void *)0x2f37c8, (long *)0x2e9768, t->now, 0)
    pop_matrix();
    if (++t->now >= 36) t->now = 0;
}

void step_0609518A(Flying *t)
{
    int now = t->demo->now;
    Path *path = t->path;

    switch (t->step) {
    case 0:
        t->now = 0;
        t->wait = 0;
        t->step++;
        break;
    }
    t->at[0] = path->x[now];
    t->at[1] = path->y[now];
    t->at[2] = path->z[now];
    push_matrix();
    translate_top(t->at);
    rotate_top_z(path->az[now]);
    rotate_top_y(path->ay[now]);
    rotate_top_x(path->ax[now]);
    DRAW_MOVING((void *)0x2f37c8, (long *)0x2ed2d8, t->now, 0)
    pop_matrix();
    if (++t->now >= 100) t->now = 0;
    if (++t->wait >= 6) {
        Puff *p = (Puff *)add_task(t, step_06095EC4);

        p->at[0] = t->at[0];
        p->at[1] = t->at[1];
        p->at[2] = t->at[2];
        t->wait = 0;
    }
}

void step_060952F4(Flying *t)
{
    int now = t->demo->now;
    Path *path = t->path;

    switch (t->step) {
    case 0:
        add_trail_06096108((Task *)t, t->at);
        t->step++;
        break;
    case 1:
        break;
    }
    t->at[0] = path->x[now];
    t->at[1] = path->y[now];
    t->at[2] = path->z[now];
    push_matrix();
    translate_top(t->at);
    rotate_top_z(path->az[now]);
    rotate_top_y(path->ay[now]);
    rotate_top_x(path->ax[now]);
    DRAW_MOVING((void *)0x2f37c8, (long *)0x2ed2d8, t->now, 0)
    pop_matrix();
    if (++t->now >= 100) t->now = 0;
    if (++t->wait >= 6) {
        Puff *p = (Puff *)add_task(t, step_06095EC4);

        p->at[0] = t->at[0];
        p->at[1] = t->at[1];
        p->at[2] = t->at[2];
        t->wait = 0;
    }
}

void step_06095448(Flying *t)
{
    int now = t->demo->now;
    Path *path = t->path;

    switch (t->step) {
    case 0:
        PLAY(21, 127)
        t->step++;
        break;
    case 1:
        break;
    }
    if (++t->wait >= 6) {
        Puff *p = (Puff *)add_task(t, step_06095EC4);

        p->at[0] = path->x[now];
        p->at[1] = path->y[now];
        p->at[2] = path->z[now];
        t->wait = 0;
    }
}

void step_060954F0(Flying *t)
{
    int now = t->demo->now;
    Path *path = t->path;

    push_matrix();
    translate_top_x(path->x[now]);
    translate_top_y(path->y[now]);
    translate_top_z(path->z[now]);
    rotate_top_z(path->az[now]);
    rotate_top_y(path->ay[now]);
    rotate_top_x(path->ax[now]);
    DRAW_MOVING((void *)0x2f56a0, (long *)0x2ee2d4, t->now, 0)
    pop_matrix();
    if (++t->now >= 30) t->now = 0;
}

void step_0609559E(Flying *t)
{
    int now = t->demo->now;
    Path *path = t->path;

    switch (t->step) {
    case 0:
        t->now = 0;
        t->wait = 0;
        t->step++;
        break;
    }
    t->at[0] = path->x[now];
    t->at[1] = path->y[now];
    t->at[2] = path->z[now];
    push_matrix();
    translate_top(t->at);
    rotate_top_z(path->az[now]);
    rotate_top_y(path->ay[now]);
    rotate_top_x(path->ax[now]);
    DRAW_MOVING((void *)0x2f56a0, (long *)0x2f221c, t->now, 0)
    pop_matrix();
    if (++t->now >= 80) t->now = 0;
    if (++t->wait >= 6) {
        Puff *p = (Puff *)add_task(t, step_06095EC4);

        p->at[0] = t->at[0];
        p->at[1] = t->at[1];
        p->at[2] = t->at[2];
        t->wait = 0;
    }
}

void step_06095708(Flying *t)
{
    int now = t->demo->now;
    Path *path = t->path;

    switch (t->step) {
    case 0:
        add_trail_06096108((Task *)t, t->at);
        t->step++;
        break;
    case 1:
        break;
    }
    t->at[0] = path->x[now];
    t->at[1] = path->y[now];
    t->at[2] = path->z[now];
    push_matrix();
    translate_top(t->at);
    rotate_top_z(path->az[now]);
    rotate_top_y(path->ay[now]);
    rotate_top_x(path->ax[now]);
    DRAW_MOVING((void *)0x2f56a0, (long *)0x2f221c, t->now, 0)
    pop_matrix();
    if (++t->now >= 80) t->now = 0;
    if (++t->wait >= 6) {
        Puff *p = (Puff *)add_task(t, step_06095EC4);

        p->at[0] = t->at[0];
        p->at[1] = t->at[1];
        p->at[2] = t->at[2];
        t->wait = 0;
    }
}

void step_0609585C(Flying *t)
{
    int now = t->demo->now;
    Path *path = t->path;

    switch (t->step) {
    case 0:
        PLAY(21, 127)
        t->step++;
        break;
    case 1:
        break;
    }
    if (++t->wait >= 6) {
        Puff *p = (Puff *)add_task(t, step_06095EC4);

        p->at[0] = path->x[now];
        p->at[1] = path->y[now];
        p->at[2] = path->z[now];
        t->wait = 0;
    }
}

void add_06095904(Flying *t)
{
    int now = t->demo->now;
    Path *path = t->path;
    Puff *p = (Puff *)add_task(t, step_06095DA8);

    p->at[0] = path->x[now];
    p->at[1] = path->y[now];
    p->at[2] = path->z[now];
}

void step_06095948(Flying *t)
{
    int now = t->demo->now;
    Path *path = t->path;
    long at[3], *m;

    push_matrix();
    translate_top_x(path->x[now]);
    translate_top_y(path->y[now]);
    translate_top_z(path->z[now]);
    m = (long *)top_matrix;
    at[0] = (*(Matrix *)m)[9];
    at[1] = (*(Matrix *)m)[10];
    at[2] = (*(Matrix *)m)[11];
    if (at[2] <= 0x4600) DRAW_MOVING((void *)0x2f468c, (long *)0x2ee04c, t->now, 0)
    else DRAW_MOVING((void *)0x2f4b2c, (long *)0x2ee04c, t->now, 0)
    pop_matrix();
    if (++t->now >= 30) t->now = 0;
}

void step_06095A54(Flying *t)
{
    int now = t->demo->now;
    Path *path = t->path;

    t->at[0] = path->x[now];
    t->at[1] = path->y[now];
    t->at[2] = path->z[now];
    push_matrix();
    translate_top(t->at);
    rotate_top_y(path->ay[now]);
    DRAW_MOVING((void *)0x2f401c, (long *)0x2edc98, t->now, 0)
    pop_matrix();
    splash_06095C64(t, t->at, t->now);
    if (++t->now >= 30) t->now = 0;
}

void step_06095B20(Flying *t)
{
    int now = t->demo->now;
    Path *path = t->path;

    push_matrix();
    translate_top_x(path->x[now]);
    translate_top_y(path->y[now]);
    translate_top_z(path->z[now]);
    DRAW_MOVING((void *)0x2f2d24, (long *)0x2e9498, t->now, 0)
    pop_matrix();
    if (++t->now >= 40) t->now = 0;
}

/* it stays where it is */
void draw_06095BCC(Flying *t)
{
    Path *path = t->path;

    push_matrix();
    translate_top_x(path->x[0]);
    translate_top_y(path->y[0]);
    translate_top_z(path->z[0]);
    scale_top_x(0x20000);
    scale_top_y(0x20000);
    scale_top_z(0x20000);
    DRAW_MOVING((void *)0x2f6214, 0, 0, 0)
    pop_matrix();
}

/* the water around it: five at a time */
#define SPLASH(x_, z_) { \
    Puff *p = (Puff *)add_task(t, step_06095D0E); \
    p->at[0] = x_; \
    p->at[1] = 0; \
    p->at[2] = z_; \
}
void splash_06095C64(Flying *t, long *at, int n)
{
    SPLASH(at[0], at[2])
    SPLASH(at[0] + 1280, at[2])
    SPLASH(at[0] - 1280, at[2])
    SPLASH(at[0] + 640, at[2] + ram_0609BCB4[n])
    SPLASH(at[0] - 640, at[2] - ram_0609BCB4[n])
}

void step_06095D0E(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_0609BD88;
        START_MOVING(m, 9, 136, 0xf0bc)
        t->step++;
    case 1:
        push_matrix();
        translate_top(at);
        draw_moving(m);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}

void step_06095DA8(Puff *t)
{
    long *at = t->at;
    Moving *m = &t->moving;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_0609BE68;
        START_MOVING(m, 15, 136, 0xf0bc)
        t->step++;
    case 1:
        push_matrix();
        translate_top(at);
        draw_moving(m);
        if (next_picture(m) & 1) t->routine = 0;
        pop_matrix();
    }
}

void step_06095E6C(Puff *t)
{
    push_matrix();
    translate_top(t->at);
    draw_0601D788(&ram_0609BEE0[(unsigned char)((unsigned char)t->now * 10)], 4096, ram_0609BF80[0], ram_0609BF82[0], 0);
    pop_matrix();
    if (++t->now >= 16) t->routine = 0;
}

/* nine parts that fly apart */
void step_06095EC4(Fire *t)
{
    short i;
    unsigned short mode;
    short control = 4096;
    short depth = -5120;

    switch (t->step) {
    case 0:
        t->wait = 2;
        t->step++;
    case 1:
        if (t->time >= 59) t->routine = 0;
        t->colour = ram_0609D9AC[t->time >> 2];
        mode = 136;
        if (t->time >= 56) mode = 392;
        push_matrix();
        translate_top(t->at);
        translate_top_x(ram_0609D91C[0].x[t->time]);
        translate_top_y(ram_0609D91C[0].y[t->time]);
        translate_top_z(ram_0609D91C[0].z[t->time]);
        t->is_near = (*top_matrix)[11] > 76800 ? 0 : 1;
        if (is_in_view(0, depth)) draw_0601D4E8(&ram_0609D8D4[t->now], control, mode, t->colour, 0);
        pop_matrix();
        if (t->is_near) {
            i = 1;
            do {
                push_matrix();
                translate_top(t->at);
                translate_top_x(ram_0609D91C[i].x[t->time]);
                translate_top_y(ram_0609D91C[i].y[t->time]);
                translate_top_z(ram_0609D91C[i].z[t->time]);
                if (is_in_view(0, depth)) draw_0601D4E8(&ram_0609D8D4[t->now], control, mode, t->colour, 0);
                pop_matrix();
                i++;
            } while (i < 9);
        }
        if (--t->wait <= 0) {
            if (++t->now >= 7) t->now = 0;
            t->wait = 2;
        }
        t->time++;
        break;
    }
}

void add_trail_06096108(Task *t, long *at)
{
    Puff *p = (Puff *)add_task(t, step_06096122);

    p->from = at;
}

void step_06096122(Puff *t)
{
    Moving *m = (Moving *)t->at;
    Moment *p;

    switch (t->step) {
    case 0:
        p = ram_0609DA6C;
        START_MOVING(m, 16, 136, 0xf0b8)
        t->step++;
    case 1:
        push_matrix();
        translate_top(t->from);
        draw_moving_nearer(m, -1280);
        pop_matrix();
        if (next_picture(m) & 1) t->routine = 0;
    }
}

void nothing_060961C0(Task *t)
{
}
