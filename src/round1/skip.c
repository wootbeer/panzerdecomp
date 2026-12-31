/* 06091580: the start button ends what is being shown (one of the routines of events.c, but far from them). */
#include "task.h"
typedef struct { char unknown_00[72]; short flags, life; } Way;
extern Way ram_0607CF48;
extern long ram_0608235C;               /* the buttons pressed just now */

void step_06091580(Task *t)
{
    Way *w;

    if (ram_0608235C & 0x1000) {
        w = &ram_0607CF48;
        w->flags |= 1;
        w->life = 154;
        t->routine = 0;
    }
}
