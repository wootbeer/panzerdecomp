/* 06090000: the start of a demonstration */
#include "film.h"
extern TaskRoutine ram_0609A7C4[], ram_060951F0[];
extern Scene ram_06095180[];
Task *add_task(void *parent, void *routine);
void step_0601E8CA(Task *t);

void start_06090000(Task *t)
{
    pictures = (Picture *)0x2f3ac0;
    parts = (void *)0x280000;
    ram_0607FD40 = step_060117D4;
    ram_0608681C.shot = DragonShot;
    ram_0608681C.ray = DragonRay2;
    start_song(13, 0);
    init_collisions();
    ((Reel *)add_task(t, step_0601E8CA))->scenes = ram_06095180;
    add_task_list(t, ram_0603EF7C);
    add_task_list(t, ram_0609A7C4);
    add_task_list(t, ram_060951F0);
}

#include "film.inc"
