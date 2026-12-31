/* 06090000: what the training course begins with, and the sea: a plane that is turned */
#include "task.h"
#include "drawing.h"
#include "plane.h"
extern char ram_06096928[], ram_06095928[];
extern long ram_0609A9B4[], ram_0609A9E0[], ram_0609A9EC[], ram_0609A934[], ram_0609A974[];
extern void *ram_0609A928[];
extern TaskRoutine ram_0609A9F0[];
extern Task *ram_06049F20[];
void look_at_plane(long *at, short *angle);
Task *add_task(void *parent, void *routine);

void start_06090000(Task *t)
{
    pictures = (Picture *)0x29a224;
    ram_06082398 = (void *)0x288f84;
    parts = (void *)0x280010;
    ram_0607FD40 = step_060117D4;
    ram_0608681C.shot = DragonShot;
    ram_0608681C.ray = DragonRay2;
    start_song(1, 14);
    init_collisions();
    ram_06049F20[0] = add_task(t, ram_0603EF7C[0]);
    add_task_list(t, ram_06046B30);
    add_task_list(t, ram_0609A9F0);
}

void step_060900A8(Sea *t)
{
    volatile Turn *turn = &ram_0607FB58;
    Place *p = &t->place;
    long *f;
    short n;

    switch (t->step) {
    case 0:
        copy_later(ram_06096928, (void *)0x25c78000, 8192);
        copy_later(ram_06095928, (void *)0x25f00000, 2048);
        set_display_4(ram_0609A9B4);
        set_turning_options(ram_0609A9E0);
        set_second_turning_options(ram_0609A9EC);
        unpack_0601DEB4(0x28dfe4, (void *)0x25e40000);
        unpack_small_pages(ram_0609A928, (char *)0x25e60000);
        registers->ramctl = registers->ramctl & 0xff00 | 0xb4, changed = 1;
        registers->cycle_a0 = 0x3fff7fff, changed = 1;
        set_turning_maps(0, ram_0609A934);
        set_turning_maps(1, ram_0609A974);
        set_factors(6, (f = ram_06082B64), f + 512, (void *)0x25e20000, 128);
        init_rotations(5, (char *)0x25e24000);
        *(short *)0x25e25000 = 0x500;
        registers->lines = registers->lines & 0xfff80000 | 0x12800;
        *(short *)0x25e25002 = 0x0c21;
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
        if (turn->x == 0) n = -11;
        else n = turn->x;
        p->turn[0] = n;
        p->turn[1] = turn->y;
        p->turn[2] = turn->z;
        start_turning(0);
        look_at_plane(ram_0607FB4C, p->turn);
        add_frame_copy(6);
        update_rotation();
        t->line = copy_0602BC9C(0);
        p->x = -(turn->y << 13);
        p->y = (239 - t->line) << 16;
        start_turning(1);
        turn_plane_z(-p->turn[2]);
        move_plane(p->x, p->y);
        update_rotation();
        break;
    }
}
