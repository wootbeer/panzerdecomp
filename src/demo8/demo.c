/* 06094BAC: what goes by in the third demonstration */
#define DRAWN_NOW long          /* draw_0602374C is given the frame as it is, not as a short */
#include "demo.h"
extern char ram_060965E0[], ram_060955E0[];
extern long ram_0609A66C[], ram_0609A6A8[], ram_0609A6BC[], ram_0609A5EC[], ram_0609A62C[];
extern void *ram_0609A5E0[];
extern long ram_0609A6C0[];
extern long ram_0609AA48[], ram_0609AA60[];
#define LONGS(a) ((long *)(a))
#define SHORTS(a) ((short *)(a))

void step_06094BAC(Sea *t)
{
    short *turn = (short *)&ram_0607FB58;
    Place *p = &t->place;

    switch (t->step) {
    case 0:
        copy_later(ram_060965E0, (void *)0x25c78000, 8192);
        copy_later(ram_060955E0, (void *)0x25f00000, 2048);
        set_display_4(ram_0609A66C);
        set_turning_options(ram_0609A6A8);
        set_second_turning_options(ram_0609A6BC);
        unpack_0601DEB4(0x29edd0, (void *)0x25e40000);
        unpack_small_pages(ram_0609A5E0, (char *)0x25e60000);
        registers->ramctl = registers->ramctl & 0xff00 | 0xb4, changed = 1;
        registers->cycle_a0 = 0x3fff7fff, changed = 1;
        set_turning_maps(0, ram_0609A5EC);
        set_turning_maps(1, ram_0609A62C);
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
        t->line = copy_0602BC9C(ram_0609A6C0);
        p->x = -(turn[1] << 13);
        p->y = (239 - t->line) << 16;
        start_turning(1);
        turn_plane_z(-p->turn[2]);
        move_plane(p->x, p->y);
        update_rotation();
        break;
    }
}

/* how high the way is, 700 times: each time a little lower than it is written */
void lower_06094E74(Task *t)
{
    int n;
    long *to, *from;
    long down;

    set_06011412(5, ram_0609AA48, 0, (char *)ram_0609AA60);
    n = 700;
    to = (long *)0x6049f20;
    from = LONGS(0x289118);
    down = 0;
    do {
        *to = *from + down;
        from++;
        to++;
        down -= 402;
    } while (--n);
}

void draw_06094EBC(Flying *t)
{
    int now = t->demo->now;
    int n;

    push_matrix();
    translate_top_z(((long *)0x6049f20)[now]);
    push_matrix();
    translate_top_x(LONGS(0x2847d8)[now]);
    translate_top_y(LONGS(0x2852c8)[now]);
    translate_top_z(LONGS(0x285db8)[now]);
    rotate_top_z(SHORTS(0x287398)[now]);
    rotate_top_y(SHORTS(0x286e20)[now]);
    rotate_top_x(SHORTS(0x2868a8)[now]);
    share_06023208((void *)0x29e86c);
    n = now % 60;
    DRAW_MOVING((void *)0x29ea08, LONGS(0x298fc8), n, 0)
    if (n == 20 && now <= 540) PLAY(13, 127)
    pop_matrix();
    push_matrix();
    translate_top_x(LONGS(0x291470)[now]);
    translate_top_y(LONGS(0x291f60)[now]);
    translate_top_z(LONGS(0x292a50)[now]);
    scale_top_x(0x20000);
    scale_top_y(0x20000);
    scale_top_z(0x20000);
    DRAW_MOVING((void *)0x29bd6c, LONGS(0x2981e8), now, 0)
    pop_matrix();
    pop_matrix();
}

void nothing_0609506E(Task *t)
{
}
