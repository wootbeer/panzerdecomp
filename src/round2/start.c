/* 06090000: what the second episode begins with, its files, and the sand: a plane that is turned, and the sky */
#include "task.h"
#include "drawing.h"
#include "plane.h"
extern TaskRoutine ram_060A8AB4[];
extern char ram_0609E578[], ram_0609E584[], ram_0609F390[], ram_060A1790[], ram_060A1FF0[], ram_060A3590[], ram_060A45A8[], ram_060A35A8[], ram_060A8A74[];
extern long ram_060A8634[], ram_060A8678[], ram_060A868C[], ram_060A8A1C[], ram_060A8A50[], ram_060A85B4[], ram_060A85F4[];
extern void *ram_060A85A8[], *ram_060A8A10[];
extern short ram_060A8690[];
void set_display(long *options);
void set_display_1(long *options);
void set_maps(int plane, char *a, char *b, char *c, char *d);
void look_at_plane(long *at, short *angle);
Task *add_task(void *parent, void *routine);
void step_0609DF30(Task *t);
void step_0609E046(Task *t);
void step_0609E094(Task *t);

void start_06090000(Task *t)
{
    TaskRoutine ray;

    pictures = (Picture *)0x2e9c00;
    ram_06082398 = (void *)0x2ce294;
    parts = (void *)0x283584;
    ram_0607FD40 = step_060117D4;
    if (!dragon_only) {
        TaskRoutine usual = DragonShot;

        if (extra_weapons_xyz) {
            switch (pick_held_extra_xyz()) {
            case 2:
                ram_0608681C.shot = DragonShot2;
                break;
            case 3:
                ram_0608681C.shot = DragonShot3;
                break;
            default:
            case 1:
                ram_0608681C.shot = usual;
                break;
            }
        } else {
            ram_0608681C.shot = usual;
        }
    } else {
        ram_0608681C.shot = 0;
    }
    ray = DragonRay2;
    if (extra_weapons_abc) {
        switch (pick_held_extra_abc()) {
        case 2:
            ram_0608681C.ray = DragonRay3;
            break;
        case 3:
            ram_0608681C.ray = DragonRay;
            break;
        default:
        case 1:
            ram_0608681C.ray = ray;
            break;
        }
    } else {
        ram_0608681C.ray = ray;
    }
    start_song(3, 5);
    init_collisions();
    add_task_list(t, ram_0603EF7C);
    add_task_list(t, ram_06046B30);
    add_task_list(t, ram_060A8AB4);
}

void step_06090134(Task *t)
{
    queue_file(ram_0609E578, (void *)0x25a37ee0);
    queue_file(ram_0609E584, (void *)0x25c43120);
    start_song(4, 6);
    copy_later(ram_0609F390, (void *)0x25f00e00, 256);
    copy_later(ram_060A1790, (void *)0x25c7a200, 576);
    copy_later(ram_060A1FF0, (void *)0x25c7aa60, 160);
    t->routine = 0;
}

void step_06090186(Task *t)
{
    set_06011412(5, ram_060A3590, 3, 0);
    t->routine = 0;
}

void step_060901E8(Sea *t)
{
    volatile Turn *turn = &ram_0607FB58;
    Place *p = &t->place;
    long *f;
    short n;

    switch (t->step) {
    case 0:
        copy_later(ram_060A45A8, (void *)0x25c78000, 8192);
        copy_later(ram_060A35A8, (void *)0x25f00000, 2048);
        copy_later(ram_060A8A74, (void *)0x25f00da0, 32);
        set_display_4(ram_060A8634);
        set_turning_options(ram_060A8678);
        set_second_turning_options(ram_060A868C);
        set_display(ram_060A8A1C);
        set_display_1(ram_060A8A50);
        unpack_0601DEB4(0x2d32f4, (void *)0x25e40000);
        unpack_small_pages(ram_060A85A8, (char *)0x25e60000);
        unpack_0601DEB4(0x2dfb7e, (void *)0x25e0a000);
        unpack_small_pages(ram_060A8A10, (char *)0x25e08000);
        registers->ramctl = registers->ramctl & 0xff00 | 0xb4, changed = 1;
        registers->cycle_a0 = 0x301f745f, changed = 1;
        set_turning_maps(0, ram_060A85B4);
        set_turning_maps(1, ram_060A85F4);
        set_maps(0, (char *)0x25e08000, (char *)0x25e08000, (char *)0x25e08000, (char *)0x25e08000);
        set_maps(1, (char *)0x25e08800, (char *)0x25e08800, (char *)0x25e08800, (char *)0x25e08800);
        set_factors(6, (f = ram_06082B64), f + 512, (void *)0x25e20000, 128);
        init_rotations(5, (char *)0x25e24000);
        *(short *)0x25e25000 = 0x500;
        registers->lines = registers->lines & 0xfff80000 | 0x12800;
        *(short *)0x25e25002 = 0x39ef;
        registers->back = registers->back & 0xfff80000 | 0x12801;
        registers->ccctl = registers->ccctl & ~0x100 | (1 ? 0x100 : 0), changed = 1;
        registers->order_f0 = 0x404;
        registers->order_f2 = 0x404;
        registers->order_f4 = 0x404;
        registers->order_f6 = 0x404, changed = 1;
        registers->planes_f8 = 0x506;
        registers->planes_fa = 0x700;
        registers->planes_fc = 3, changed = 1;
        add_task(t, step_0609DF30);
        add_task(t, step_0609E046);
        add_task(t, step_0609E094);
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
        t->line = copy_0602BC9C(ram_060A8690);
        p->x = -(turn->y << 13);
        p->y = (239 - t->line) << 16;
        start_turning(1);
        turn_plane_z(-p->turn[2]);
        move_plane(p->x, p->y);
        update_rotation();
        break;
    }
}
