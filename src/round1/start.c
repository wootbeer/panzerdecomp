/* 06090000: what the first episode begins with, its files, and the sea: a plane that is turned, with waves in it */
#include "task.h"
#include "drawing.h"
#include "plane.h"
extern TaskRoutine ram_060B347C[];
extern char ram_060BFADC[], ram_060A7FB8[], ram_060A7FC4[], ram_060A8FC4[], ram_060AE004[];
extern short ram_060AF01C[], ram_060AE01C[];
extern long ram_060B30A8[], ram_060B30E4[], ram_060B30F8[], ram_060B3028[], ram_060B3068[];
extern short ram_060B30FC[];
extern void *ram_060B301C[];
void wave_06090508(Sea *t);
void turn_060905BC(long *at, short *angle);

void start_06090000(Task *t)
{
    TaskRoutine ray;

    pictures = (Picture *)0x2fd198;
    ram_06082398 = (void *)0x2da7ac;
    parts = ram_060BFADC;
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
    start_song(1, 3);
    init_collisions();
    add_task_list(t, ram_0603EF7C);
    add_task_list(t, ram_06046B30);
    add_task_list(t, ram_060B347C);
}

void step_06090134(Task *t)
{
    queue_file(ram_060A7FB8, (void *)0x25c2e500);
    copy_later(ram_060A7FC4, (void *)0x25f00000, 768);
    copy_later(ram_060A8FC4, (void *)0x25c78000, 144);
    copy_later(ram_060A8FC4 + 512, (void *)0x25c78200, 176);
    copy_later(ram_060A8FC4 + 1024, (void *)0x25c78400, 48);
    copy_later(ram_060A8FC4 + 1216, (void *)0x25c784c0, 16);
    copy_later(ram_060A8FC4 + 3072, (void *)0x25c78c00, 224);
    copy_later(ram_060A8FC4 + 3584, (void *)0x25c78e00, 96);
    copy_later(ram_060A8FC4 + 7712, (void *)0x25c79e20, 48);
    t->routine = 0;
}

void step_060901F8(Task *t)
{
    set_06011412(5, ram_060AE004, 1, 0);
    t->routine = 0;
}

void step_06090220(Sea *t)
{
    volatile Turn *turn = &ram_0607FB58;
    Place *p = &t->place;
    long *f;
    short n;

    switch (t->step) {
    case 0:
        copy_later(ram_060AF01C, (void *)0x25c78000, 8192);
        copy_later(ram_060AE01C, (void *)0x25f00000, 2048);
        set_display_4(ram_060B30A8);
        set_turning_options(ram_060B30E4);
        set_second_turning_options(ram_060B30F8);
        unpack_0601DEB4(0x2df80c, (void *)0x25e40000);
        unpack_small_pages(ram_060B301C, (char *)0x25e60000);
        registers->ramctl = registers->ramctl & 0xff00 | 0xb4, changed = 1;
        registers->cycle_a0 = 0x3fff7fff, changed = 1;
        set_turning_maps(0, ram_060B3028);
        set_turning_maps(1, ram_060B3068);
        set_factors(6, (f = ram_06082B64), f + 512, (void *)0x25e20000, 128);
        init_rotations(5, (char *)0x25e24000);
        *(short *)0x25e25000 = 0x500;
        registers->lines = registers->lines & 0xfff80000 | 0x12800;
        *(short *)0x25e25002 = 0x5e92;
        registers->back = registers->back & 0xfff80000 | 0x12801;
        registers->ccctl = registers->ccctl & ~0x100 | (1 ? 0x100 : 0), changed = 1;
        registers->order_f0 = 0x404;
        registers->order_f2 = 0x404;
        registers->order_f4 = 0x404;
        registers->order_f6 = 0x404, changed = 1;
        registers->planes_f8 = 0;
        registers->planes_fa = 0x700;
        registers->planes_fc = 3, changed = 1;
        ram_06049F2C[0] = 1;
        t->wave = 0;
        t->wave_speed = 2;
        t->step++;
    case 1:
        if (turn->x == 0) n = -11;
        else n = turn->x;
        p->turn[0] = n;
        p->turn[1] = 0;
        p->turn[2] = turn->z;
        start_turning(0);
        turn_060905BC(ram_0607FB4C, p->turn);
        add_frame_copy(6);
        update_rotation();
        if (ram_06049F2C[0]) wave_06090508(t);
        t->line = copy_0602BC9C(ram_060B30FC);
        p->x = 0x660000 - (turn->y << 13);
        p->y = (227 - t->line) << 16;
        start_turning(1);
        turn_plane_z(-p->turn[2]);
        move_plane(p->x, p->y);
        update_rotation();
        break;
    }
}

/* the lines grow with a wave that runs through them */
void wave_06090508(Sea *t)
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

void turn_060905BC(long *at, short *angle)
{
    Rotation *r = &ram_060829A4[(short)(turning.which * 2 + which)];
    PlaneMatrix *m = &plane_matrix;
    struct { long x, y, z; } d;

    set_plane_angles(-1024 - angle[0], -angle[1]);
    scale_plane(0x40000, 0x40000);
    turn_rotation(-angle[2]);
    d.x = r->ex - r->px;
    d.y = r->ey - r->py;
    d.z = r->ez - r->pz;
    m->x = (at[0] << 8) - m->xx * d.x - m->xy * d.y - m->xz * d.z - (r->px << 16);
    m->y = (at[2] << 8) - m->yx * d.x - m->yy * d.y - m->yz * d.z - (r->py << 16);
    m->z = (at[1] << 8) - m->zx * d.x - m->zy * d.y - m->zz * d.z - (r->pz << 16);
}
