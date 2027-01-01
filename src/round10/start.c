/* 06090000: what the last episode begins with */
#include "task.h"
#include "drawing.h"
#include "plane.h"
extern TaskRoutine ram_060A5838[];
extern char ram_0609A738[], ram_0609A750[], ram_0609AD74[];
void set_06011412(short how, void *a, long b, char *from);

void start_06090000(Task *t)
{
    TaskRoutine ray;

    pictures = (Picture *)0x2c8cec;
    ram_06082398 = (void *)0x2b89ac;
    parts = ram_0609AD74;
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
    start_song(12, 14);
    init_collisions();
    add_task_list(t, ram_0603EF7C);
    add_task_list(t, ram_06046B30);
    add_task_list(t, ram_060A5838);
}

void step_0609011A(Task *t)
{
    set_06011412(5, ram_0609A738, 13, ram_0609A750);
    t->routine = 0;
}
