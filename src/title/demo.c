/* 06094B9C: what goes by in the demonstration before the title, and the title's picture, in front of everything */
#include "task.h"
#include "drawing.h"
#include "plane.h"
#include "enemy.h"
typedef struct {
    char unknown_00[4];
    short picture;                      /* 04 */
    unsigned short control, mode;       /* 06 */
    short unknown_0a;
    unsigned short colour, how;         /* 0C */
    char unknown_10[10];
    short at[2], speed[2], more[4];     /* 1A */
    long place[3], second[3];           /* 2C */
} Sprite;
typedef struct {
    TASK
    Task *parent;
    char unknown_14[20];
    long now;                           /* 28: the frame */
} Demo;
typedef struct {
    TASK
    Demo *demo;
    char unknown_14[168];
    long at[3];                         /* BC */
} Flying;
typedef struct { TASK Task *parent; char unknown_14[164]; long left; } Fading;
typedef struct { TASK Task *parent; char unknown_14[24]; Sprite sprite; char unknown_70[72]; long left; } Showing;
typedef struct { long at[3]; } Spot;
typedef struct {
    char busy, unknown_01;
    char in, out;
} Unpacking;
extern Unpacking unpacking;
extern Registers register_sets[2];
extern long ram_06084BD8;
extern short ram_0607FBBC;
extern long ram_060959F4[], ram_06095A28[], ram_06095A34[], ram_06095974[], ram_060959B4[], ram_06095BB4[], ram_06095C00[], ram_06095C0C[];
extern void *ram_06095968[];
extern char ram_06095BE8[];
extern char ram_06095AE8[];            /* three shapes for each step, 12 bytes: seen from nearer and nearer */
void look_at_plane(long *at, short *angle);
int unpack_later(long from, void *to);
void set_sprite_options(long *options);
void set_display(long *options);
void set_plane_map(int number, long at);
int how_far_060950C4(Flying *t);
void set_up_title_picture(Task *t);
void fade_title_picture(Fading *t);

void step_06094B9C(Sea *t)
{
    short *turn = (short *)&ram_0607FB58;
    Place *p = &t->place;

    switch (t->step) {
    case 0:
        copy_later((void *)0x28448c, (void *)0x25c78000, 8192);
        copy_later((void *)0x28348c, (void *)0x25f00000, 2048);
        set_display_4(ram_060959F4);
        set_turning_options(ram_06095A28);
        set_second_turning_options(ram_06095A34);
        unpack_0601DEB4(0x2a1700, (void *)0x25e40000);
        unpack_small_pages(ram_06095968, (char *)0x25e60000);
        registers->ramctl = registers->ramctl & 0xff00 | 0xb4, changed = 1;
        registers->cycle_a0 = 0x3fff7fff, changed = 1;
        set_turning_maps(0, ram_06095974);
        set_turning_maps(1, ram_060959B4);
        set_factors(6, FACTORS->first, FACTORS->second, (void *)0x25e20000, 128);
        init_rotations(5, (char *)0x25e24000);
        *(short *)0x25e25000 = 0x500, registers->lines = registers->lines & 0xfff80000 | 0x12800;
        *(short *)0x25e25002 = 0x77ff;
        registers->back = registers->back & 0xfff80000 | 0x12801;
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
        t->line = copy_0602BC9C(0);
        p->x = -(turn[1] << 13);
        p->y = (239 - t->line) << 16;
        start_turning(1);
        turn_plane_z(-p->turn[2]);
        move_plane(p->x, p->y);
        update_rotation();
        break;
    }
}

#define DRAW(shape) { \
    long *move; \
    long parts, places, shades; \
 \
    push_matrix(); \
    move = 0; \
    parts = 0; \
    places = 0; \
    shades = 0; \
    draw_0602374C(shape, &move, 0, &parts, &places, &shades); \
    pop_matrix(); \
}
void draw_06094E40(Flying *t)
{
    int n = how_far_060950C4(t);

    switch (t->step) {
    case 0:
        t->at[0] = -24320;
        t->at[1] = 32000;
        t->at[2] = -13824;
        t->step++;
        break;
    case 1:
        break;
    }
    push_matrix();
    translate_top(t->at);
    DRAW(((void **)(ram_06095AE8 + (unsigned char)((unsigned char)n * 12)))[0])
    DRAW(((void **)(ram_06095AE8 + (unsigned char)((unsigned char)n * 12)))[1])
    DRAW(((void **)(ram_06095AE8 + (unsigned char)((unsigned char)n * 12)))[2])
    DRAW(((void **)(ram_06095AE8 + (short)((short)n * 12)))[3])
    DRAW(((void **)(ram_06095AE8 + (short)((short)n * 12)))[4])
    DRAW(((void **)(ram_06095AE8 + (short)((short)n * 12)))[5])
    DRAW(((void **)(ram_06095AE8 + (short)((short)n * 12)))[6])
    DRAW(((void **)(ram_06095AE8 + (short)((short)n * 12)))[7])
    DRAW(((void **)(ram_06095AE8 + (short)((short)n * 12)))[8])
    pop_matrix();
}

/* how far on the way is, in steps */
int how_far_060950C4(Flying *t)
{
    int n;

    for (n = 0; ((Spot *)0x2800c0)[t->demo->now].at[2] < ram_06095BB4[n]; n++) ;
    return n;
}

void show_colours_060950EE(Task *t)
{
    set_06011412(5, ram_06095BE8, 0, 0);
    ram_0607FBBC = 15;
}

#define CYCLE(n) ((long *)&registers->cycle_a0)[n]
#pragma inline(is_unpacked)
static int is_unpacked(void)
{
    return *(short *)&unpacking == 0;
}

void step_title_picture(Flying *t)
{
    long now = t->demo->now;

    switch (t->step) {
    case 0:
        registers->planes_f8 = 0;
        registers->planes_fa = 0x700;
        registers->planes_fc = 0;
        changed = 1;
        registers->ramctl = registers->ramctl & 0xff00, changed = 1;
        registers->cycle_a0 = 0x37ffffff, changed = 1;
        CYCLE(2) = 0xfeeeeeee, changed = 1;
        CYCLE(3) = 0xfeeeeeee, changed = 1;
        unpack_later(0x23bb89, (void *)0x25e40000);
        t->step++;
        break;
    case 1:
        if ((*(short *)&unpacking == 0) == 1) t->step++;
        else break;
    case 2:
        if (now >= 509) t->step++;
        else break;
    case 3:
        set_up_title_picture((Task *)t);
        add_task(t, fade_title_picture);
        t->step++;
        break;
    case 4:
        break;
    }
}

void set_up_title_picture(Task *t)
{
    registers->ramctl = registers->ramctl & ~0x300, changed = 1;
    set_sprite_options(ram_06095C00);
    set_display(ram_06095C0C);
    registers->cycle_a0 = 0x37ffffff, changed = 1;
    CYCLE(2) = 0x4444ffff, changed = 1;
    set_plane_map(0, 0x25e40000);
    registers->planes_f8 = 5;
    registers->planes_fa = 0x700;
    registers->planes_fc = 0, changed = 1;
}

/* it is seen through at first */
void fade_title_picture(Fading *t)
{
    switch (t->step) {
    case 0:
        registers->spctl = registers->spctl & ~0x700 | 0x700, changed = 1;
        t->left = 31;
        t->step++;
        break;
    case 1:
        if (--t->left == 0) {
            registers->order_f0 = 0;
            registers->order_f2 = 0;
            registers->order_f4 = 0;
            registers->order_f6 = 0, changed = 1;
            ram_06084BD8 = 1;
            t->routine = 0;
        }
        break;
    }
    register_sets[0].ccrna = register_sets[1].ccrna = t->left;
}

#pragma inline(draw_picture)
#pragma inline(add_entry)
static void add_entry(Drawn *d, int depth)
{
    Entry *n = d->next;

    n->depth = depth;
    n->first = d->last;
    n->last = d->last;
    d->next++;
    d->count++;
}

void step_06095342(Showing *t)
{
    Sprite *s = &t->sprite;
    short *at;
    Drawn *d;
    Command *c;
    Picture *p;

    switch (t->step) {
    case 0:
        s->control = 0x1000;
        s->mode = 128;
        s->colour = 768;
        s->picture = 553;
        t->left = 16;
        s->at[0] = 195;
        s->at[1] = -110;
        s->speed[0] = -26;
        s->speed[1] = 14;
        t->step++;
        break;
    case 1:
        at = s->at;
        at[0] += at[2];
        at = s->at;
        at[1] += at[3];
        if ((t->left = t->left - 1) <= 0) t->routine = 0;
        break;
    }
    d = &drawn;
    c = d->command++;
    c->control = s->control;
    c->mode = s->mode;
    c->colour = s->colour;
    p = &pictures[s->picture];
    c->address = p->address;
    c->size = p->size;
    c->xa = s->at[0];
    c->ya = -s->at[1];
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    add_entry(d, 1);
}

void nothing_0609544A(Task *t)
{
}
