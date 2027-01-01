/* 0609B3EC: files and colours that are put in their place on the way */
#include "task.h"
#define TASK \
    TaskRoutine routine; \
    Task *next; \
    void *memory; \
    char is_over, step, unknown_0e[2]; \
    Task *parent;
typedef struct { TaskRoutine routine; void *with; } Start;
typedef struct { void *from; long to, size; } Load;
typedef struct { TASK Load *load; } Loading;
typedef struct { TASK Start *list; } Starting;
typedef struct {
    short wait, plane;                  /* 00 */
    Start *list;                        /* 04 */
    short from, to, pictures;           /* 08 */
    short pause;                        /* 0E */
    short back_from, back_to, back_pictures; /* 10 */
} Change;
typedef struct { TASK Change *change; short wait; } Changing;
typedef struct { char unknown_00[172]; unsigned long table; char unknown_b0[98]; short plane, unknown_114[6]; } Registers;
typedef struct { char unknown_00[72]; short flags, life; long speed; } Way;
typedef struct { long unknown_00[4], busy; } Going;
#define LINE_COLOUR(c) *(short *)0x25e25002 = c, registers->table = registers->table & 0xfff80000 | 0x12801;
extern Registers *registers;
void copy_bytes(void *from, void *to, int n);
void copy_later(void *from, void *to, int n);
void unpack_later(void *from, void *to);

void copy_colours_0609B3EC(Loading *t)
{
    Load *l = t->load;

    copy_later(l->from, (void *)(0x25f00000 + (l->to << 9)), 1024);
    t->routine = 0;
}

void unpack_one_0609B418(Loading *t)
{
    Load *l = t->load;

    unpack_later(l->from, (void *)l->to);
    t->routine = 0;
}

void copy_one_0609B448(Loading *t)
{
    Load *l = t->load;

    copy_bytes(l->from, (void *)l->to, l->size);
    t->routine = 0;
}
