/* 06096E2A: memory for one with ten parts */
#include "task.h"
void *get_memory(void *t, int n);
void give_back_memory(void *t, void *p);
typedef struct {
    char unknown_00[256];
    void *parts;                        /* 100 */
    char unknown_104[40];
    void *places;                       /* 12C */
} Parted;

void init_06096E2A(Parted *t)
{
    t->parts = get_memory(t, 84);
    t->places = get_memory(t, 96);
}

void end_06096E50(Parted *t)
{
    give_back_memory(t, t->parts);
    give_back_memory(t, t->places);
}
