/* 06098498: the ground of the fifth episode, a plane that is turned with the view */
#include "task.h"
#include "drawing.h"
#include "plane.h"
#include "enemy.h"
extern char ram_060B7FE4[], ram_060B6FE4[], ram_060BCC6C[];
extern long ram_060BC070[], ram_060BC0AC[], ram_060BC0C0[], ram_060BBFF0[], ram_060BC030[];
extern void *ram_060BBFE4[];
extern short ram_060BC0C4[];
void look_at_plane(long *at, short *angle);

typedef struct { TASK Task *parent; long unknown_14[8], at[3]; } Puff;
void step_06092D78();

void splash_06098258(Task *t, long *at)
{
    Puff *p;

    p = (Puff *)add_task(t, step_06092D78);
    p->at[0] = at[0];
    p->at[1] = at[1];
    p->at[2] = at[2];
    PLAY(30, 127)
}

void step_06098498(Sea *t)
{
    Place *p = &t->place;

    switch (t->step) {
    case 0:
        copy_later(ram_060B7FE4, (void *)0x25c78000, 8192);
        copy_later(ram_060B6FE4, (void *)0x25f00000, 2048);
        set_display_4(ram_060BC070);
        set_turning_options(ram_060BC0AC);
        set_second_turning_options(ram_060BC0C0);
        unpack_0601DEB4(0x2aa22c, (void *)0x25e40000);
        unpack_small_pages(ram_060BBFE4, (char *)0x25e60000);
        registers->ramctl = registers->ramctl & 0xff00 | 0xb4, changed = 1;
        registers->cycle_a0 = 0x3fff7fff, changed = 1;
        set_turning_maps(0, ram_060BBFF0);
        set_turning_maps(1, ram_060BC030);
        set_factors(6, FACTORS->first, FACTORS->second, (void *)0x25e20000, 128);
        init_rotations(5, (char *)0x25e24000);
        *(short *)0x25e25000 = 0x500, registers->lines = registers->lines & 0xfff80000 | 0x12800;
        *(short *)0x25e25002 = 0x6673;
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
        start_turning(0);
        look_at_plane(ram_0607FB4C, p->turn);
        add_frame_copy(6);
        update_rotation();
        t->line = copy_0602BC9C(ram_060BC0C4);
        p->at[0] = -(ram_0607FB58[1] << 13);
        p->at[1] = (227 - t->line) << 16;
        start_turning(1);
        turn_plane_z(-p->turn[2]);
        MOVE_PLANE(p)
        update_rotation();
        break;
    }
}

void step_06098760(Task *t)
{
    set_06011412(5, ram_060BCC6C, 9, 0);
    t->routine = 0;
}
