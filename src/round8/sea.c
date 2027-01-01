/* 06090468: the sea */
#include "task.h"
#include "drawing.h"
#include "plane.h"
extern char ram_0609B994[];
extern char ram_0609C994[];
extern long ram_060A09A0[];
extern long ram_060A09E0[];
extern long ram_060A0A20[];
extern long ram_060A0A5C[];
extern long ram_060A0A70[];
extern void *ram_060A0994[];
void look_at_plane(long *at, short *angle);
void wave_06090738(Sea *t);
extern short ram_060A0A74[];

void step_06090468(Sea *t)
{
    short *turn = (short *)&ram_0607FB58;
    Place *p = &t->place;

    switch (t->step) {
    case 0:
        copy_later(ram_0609C994, (void *)0x25c78000, 8192);
        copy_later(ram_0609B994, (void *)0x25f00000, 2048);
        set_display_4(ram_060A0A20);
        set_turning_options(ram_060A0A5C);
        set_second_turning_options(ram_060A0A70);
        unpack_0601DEB4(0x2ac70c, (void *)0x25e40000);
        unpack_small_pages(ram_060A0994, (char *)0x25e60000);
        registers->ramctl = registers->ramctl & 0xff00 | 0xb4, changed = 1;
        registers->cycle_a0 = 0x3fff7fff, changed = 1;
        set_turning_maps(0, ram_060A09A0);
        set_turning_maps(1, ram_060A09E0);
        set_factors(6, FACTORS->first, FACTORS->second, (void *)0x25e20000, 128);
        init_rotations(5, (char *)0x25e24000);
        *(short *)0x25e25000 = 0x500, registers->lines = registers->lines & 0xfff80000 | 0x12800;
        *(short *)0x25e25002 = 0x18e7;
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
        wave_06090738(t);
        t->line = copy_0602BC9C(ram_060A0A74);
        p->at[0] = 0x660000 - (turn[1] << 13);
        p->at[1] = (227 - t->line) << 16;
        start_turning(1);
        turn_plane_z(-p->turn[2]);
        MOVE_PLANE(p)
        update_rotation();
        break;
    }
}

/* the lines grow with a wave that runs through them */
void wave_06090738(Sea *t)
{
    long *f = ram_06084B68[turning.which * 2 + which];
    int n = 424;
    short wave = t->wave;

    while (n--) {
        if (*f > 0 && *f < 65536) {
            *f = fixed_mul(*f, (2621 * ((Sines *)0x200000)->sines[wave & 4095] >> 16) + 65536);
        }
        f++;
        wave += 113;
    }
    t->wave += t->wave_speed;
}
