/* 06090000: the demonstration before the title */
#include "film.h"
extern TaskRoutine ram_06095A38[], ram_0609545C[];
extern Picture ram_06095C28[];

void start_06090000(Task *t)
{
    pictures = ram_06095C28;
    parts = (void *)0x280000;
    ram_0607FD40 = step_060117D4;
    ram_0608681C.shot = DragonShot;
    ram_0608681C.ray = DragonRay2;
    start_song(0, 2);
    ram_06081D1A = 0;
    init_collisions();
    add_task_list(t, ram_0603EF7C);
    add_task_list(t, ram_06095A38);
    add_task_list(t, ram_0609545C);
}

#include "film.inc"
