/* 06090000: what the fourth episode begins with */
#include "task.h"
#include "drawing.h"
#include "plane.h"
extern TaskRoutine ram_060B2408[];
extern char ram_060A7F78[], ram_060A7F84[], ram_060A8D90[], ram_060A8F90[];
extern char ram_060B63E4[], ram_060ACF90[], ram_060ADFA8[], ram_060ACFA8[];
extern long ram_060B2034[], ram_060B2070[], ram_060B2084[], ram_060B1FB4[], ram_060B1FF4[];
extern void *ram_060B1FA8[];
extern short ram_060B2088[];
typedef struct { short number; } Passed;
extern Passed ram_0607CF48;             /* how far the dragon is */
typedef struct { char unknown_00[32], is_over; } Fade;
extern Fade ram_060825E0;
extern Registers register_sets[2];
extern short ram_0607FBBC;
void fade_06028050(Fade *f, unsigned short from, unsigned short to, int time);
void look_at_plane(long *at, short *angle);

void start_06090000(Task *t)
{
    TaskRoutine ray;

    pictures = (Picture *)0x2fa750;
    ram_06082398 = (void *)0x2e0210;
    parts = ram_060B63E4;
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
    start_song(7, 8);
    init_collisions();
    add_task_list(t, ram_0603EF7C);
    add_task_list(t, ram_06046B30);
    add_task_list(t, ram_060B2408);
}

/* its files, and what is drawn over the picture */
void step_06090134(Task *t)
{
    queue_file(ram_060A7F78, (void *)0x25a26e90);
    queue_file(ram_060A7F84, (void *)0x25c40b60);
    start_song(8, 0);
    copy_later(ram_060A8F90, (void *)0x25c78000, 512);
    copy_later(ram_060A8F90 + 0x20c0, (void *)0x25c7a0c0, 96);
    copy_later(ram_060A8F90 + 0x5c0, (void *)0x25c785c0, 16);
    copy_later(ram_060A8D90, (void *)0x25f00e00, 256);
    copy_later(ram_060A8F90 + 0x2200, (void *)0x25c7a200, 576);
    copy_later(ram_060A8F90 + 0xe40, (void *)0x25c78e40, 288);
    t->routine = 0;
}

/* the ground is there from the start; behind 833 the picture fades to white, and the sea comes out of that */
void step_0609022C(Sea *t)
{
    Place *p = &t->place;

    switch (t->step) {
    case 0:
        copy_later(ram_060ADFA8, (void *)0x25c78000, 8192);
        copy_later(ram_060ACFA8, (void *)0x25f00000, 2048);
        set_display_4(ram_060B2034);
        set_turning_options(ram_060B2070);
        set_second_turning_options(ram_060B2084);
        unpack_0601DEB4(0x2e5270, (void *)0x25e40000);
        unpack_small_pages(ram_060B1FA8, (char *)0x25e60000);
        registers->ramctl = registers->ramctl & 0xff00 | 0xb4, changed = 1;
        registers->cycle_a0 = 0x3fff7fff, changed = 1;
        set_turning_maps(0, ram_060B1FB4);
        set_turning_maps(1, ram_060B1FF4);
        *(unsigned short *)0x25e25002 = 0, registers->back = registers->back & 0xfff80000 | 0x12801;
        registers->order_f0 = 0x404;
        registers->order_f2 = 0x404;
        registers->order_f4 = 0x404;
        registers->order_f6 = 0x404, changed = 1;
        registers->planes_f8 = 0;
        registers->planes_fa = 0x700;
        registers->planes_fc = 0, changed = 1;
        t->step++;
    case 1:
        if (ram_0607CF48.number >= 833) {
        register_sets[0].clofsl = register_sets[1].clofsl = 0x77;
        fade_06028050(&ram_060825E0, 0xc210, 0xffff, 70);
        t->step++;
        }
        break;
    case 2:
        if (ram_060825E0.is_over != 1) break;
        ram_0607FBBC = 7;
        t->step++;
        break;
    case 3:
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
        fade_06028050(&ram_060825E0, 0xffff, 0xc210, 70);
        t->step++;
    case 4:
        if (ram_060825E0.is_over == 1) {
            register_sets[0].clofsl = register_sets[1].clofsl = 0;
            t->step++;
        }
    case 5:
        if (ram_0607FB58[0] == 0) p->turn[0] = -11;
        else p->turn[0] = ram_0607FB58[0];
        p->turn[1] = ram_0607FB58[1];
        p->turn[2] = ram_0607FB58[2];
        start_turning(0);
        look_at_plane(ram_0607FB4C, p->turn);
        add_frame_copy(6);
        update_rotation();
        t->line = copy_0602BC9C(ram_060B2088);
        p->at[0] = -(ram_0607FB58[1] << 13);
        p->at[1] = (227 - t->line) << 16;
        start_turning(1);
        turn_plane_z(-p->turn[2]);
        MOVE_PLANE(p)
        update_rotation();
        break;
    }
}

void step_06090200(Task *t)
{
    set_06011412(5, ram_060ACF90, 7, 0);
    t->routine = 0;
}

typedef struct { char unknown_00, step; } Files;
extern Files files;

/* the next episode is loaded */
void step_060901F4(Task *t)
{
    Files *f = &files;

    f->step = 9;
    t->routine = 0;
}
