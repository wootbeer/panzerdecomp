/* 06090000: what the fifth episode begins with, its files, and six puffs one after the other */
#include "task.h"
#include "drawing.h"
#include "plane.h"
extern TaskRoutine ram_060BC444[];
extern char ram_060B178C[], ram_060B1798[], ram_060B17A4[];
typedef struct { long at[3]; } Spot;
extern char ram_060B57A4[];             /* Spots */
#define SPOT(n) ((Spot *)(ram_060B57A4 + (char)((char)(n) * 12)))
typedef struct {
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    long unknown_14, at[3];             /* 18 */
    char unknown_24[132];
    long count, time;                   /* A8 */
} Group;
Task *add_task(void *parent, void *routine);
void step_06090280(Group *t);

void start_06090000(Task *t)
{
    TaskRoutine ray;

    pictures = (Picture *)0x2bf70c;
    ram_06082398 = (void *)0x2a51cc;
    parts = (void *)0x29754c;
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
    start_song(9, 10);
    init_collisions();
    add_task_list(t, ram_0603EF7C);
    add_task_list(t, ram_06046B30);
    add_task_list(t, ram_060BC444);
}

void step_06090134(Task *t)
{
    queue_file(ram_060B178C, (void *)0x25a4b390);
    queue_file(ram_060B1798, (void *)0x25c51f00);
    start_song(10, 11);
    copy_later(ram_060B17A4 + 0x4e0, (void *)0x25c784e0, 80);
    copy_later(ram_060B17A4 + 0x5c0, (void *)0x25c785c0, 16);
    copy_later(ram_060B17A4 + 0xc40, (void *)0x25c78c40, 416);
    copy_later(ram_060B17A4 + 0xfa0, (void *)0x25c78fa0, 16);
    copy_later(ram_060B17A4 + 0x1240, (void *)0x25c79240, 256);
    copy_later(ram_060B17A4 + 0x1640, (void *)0x25c79640, 16);
    t->routine = 0;
}

void step_060901F4(Group *t)
{
    Group *p;

    if (t->time++ < 7) return;
    if (t->count < 5) {
        t->count++;
        p = (Group *)add_task(t, step_06090280);
        p->at[0] = SPOT(t->count)->at[0];
        p->at[1] = SPOT(t->count)->at[1];
        p->at[2] = SPOT(t->count)->at[2];
    } else {
        t->routine = 0;
    }
}
