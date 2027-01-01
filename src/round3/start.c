/* 06090000: what the third episode begins with, its files, and the ground: a plane that is turned with the view */
#include "task.h"
#include "drawing.h"
#include "plane.h"
extern TaskRoutine ram_060B7738[];
extern char ram_060AD64C[], ram_060AD658[], ram_060AD664[], ram_060B2464[], ram_060B2444[], ram_060B3664[], ram_060B2664[];
extern long ram_060B76F0[], ram_060B771C[], ram_060B7728[], ram_060B7670[], ram_060B76B0[], ram_060B772C[];
extern void *ram_060B7664[];
void look_at_plane(long *at, short *angle);
void set_sprite_options(long *options);

void start_06090000(Task *t)
{
    TaskRoutine ray;

    pictures = (Picture *)0x2d6dd0;
    ram_06082398 = (void *)0x2c4608;
    parts = (void *)0x29ab58;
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
    start_song(5, 7);
    init_collisions();
    add_task_list(t, ram_0603EF7C);
    add_task_list(t, ram_06046B30);
    add_task_list(t, ram_060B7738);
}

void step_06090134(Task *t)
{
    queue_file(ram_060AD64C, (void *)0x25a26e90);
    queue_file(ram_060AD658, (void *)0x25c4f220);
    start_song(6, 4);
    copy_later(ram_060AD664, (void *)0x25c78000, 272);
    copy_later(ram_060B2464, (void *)0x25f00e00, 256);
    copy_later(ram_060B2444, (void *)0x25f00de0, 16);
    t->routine = 0;
}

void step_060901BC(Sea *t)
{
    Place *p = &t->place;

    switch (t->step) {
    case 0:
        copy_later(ram_060B3664, (void *)0x25c78000, 8192);
        copy_later(ram_060B2664, (void *)0x25f00000, 2048);
        set_display_4(ram_060B76F0);
        set_turning_options(ram_060B771C);
        set_second_turning_options(ram_060B7728);
        unpack_0601DEB4(0x2caae0, (void *)0x25e40000);
        unpack_small_pages(ram_060B7664, (char *)0x25e60000);
        registers->ramctl = registers->ramctl & 0xff00 | 0xb4, changed = 1;
        registers->cycle_a0 = 0x3fff7fff, changed = 1;
        set_turning_maps(0, ram_060B7670);
        set_turning_maps(1, ram_060B76B0);
        set_factors(6, FACTORS->first, FACTORS->second, (void *)0x25e20000, 128);
        init_rotations(5, (char *)0x25e24000);
        *(short *)0x25e25000 = 0x500, registers->lines = registers->lines & 0xfff80000 | 0x12800;
        *(short *)0x25e25002 = 0x1884;
        registers->back = registers->back & 0xfff80000 | 0x12801;
        registers->order_f0 = 0x405;
        registers->order_f2 = 0x505;
        registers->order_f4 = 0x505;
        registers->order_f6 = 0x505, changed = 1;
        registers->planes_f8 = 0;
        registers->planes_fa = 0x700;
        registers->planes_fc = 3, changed = 1;
        set_sprite_options(ram_060B772C);
        registers->spctl = registers->spctl & ~0x3000 | 0x1000, changed = 1;
        registers->spctl = registers->spctl & ~0x700 | 0x400, changed = 1;
        {
            Registers *r = registers;

            r->ccrsa = 0x1000;
            r->ccrsb = 0;
            r->ccrsc = 0;
            r->ccrsd = 0, changed = 1;
        }
        registers->spctl = registers->spctl & ~15 | 5, changed = 1;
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
        t->line = copy_0602BC9C(0);
        p->at[0] = 0x660000 - (ram_0607FB58[1] << 13);
        p->at[1] = (243 - t->line) << 16;
        start_turning(1);
        turn_plane_z(-p->turn[2]);
        MOVE_PLANE(p)
        update_rotation();
        break;
    }
}
