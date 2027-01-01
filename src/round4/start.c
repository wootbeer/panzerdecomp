/* 06090000: what the fourth episode begins with */
#include "task.h"
#include "drawing.h"
#include "plane.h"
extern TaskRoutine ram_060B2408[];
extern char ram_060B63E4[], ram_060ACF90[];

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
