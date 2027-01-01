/* 060A3430: things that are drawn by how far away they are, and what the lists of this episode call */
#include "foe.h"
typedef struct { char unknown_00[24]; long depth, width; void *shape; } Model;
typedef struct { long at[3]; short angle[3], unknown_12; Model **models; short until; } Thing;
typedef struct {
    TASK
    Task *parent;
    Thing *thing;                       /* 14 */
    Model **models;                     /* 18 */
    short until;                        /* 1C */
} Scenery;
typedef struct {
    TASK
    Task *parent;
    long unknown_14;
    Model **models;                     /* 18 */
    long at[3];                         /* 1C */
    short angle[3];                     /* 28 */
    short gone, last, lasts;            /* 2E: how many steps of the way it has seen */
} Passing;
int is_in_view(long width, long depth);
void rotate_top_xyz(short *angle);
void share_06023638(void *shape, int colour);
extern long ram_0607CFAC, ram_0604BF20[];

void step_060A3430(Scenery *t)
{
    Thing *thing = t->thing;
    long seen[3];
    long far[2] = { 0x3200, 0x7fffffff };                       /* 060C9528 */
    long shade[4] = { 0x9600, 0xfa00, 0x14500, 0x7fffffff };    /* 060C9530 */
    Model *m, **l;
    int i, k;

    switch (t->step) {
    case 0:
        t->models = thing->models;
        t->until = thing->until;
        t->step++;
    case 1:
        if (ram_0607CF48.number == t->until) t->routine = 0;
        push_matrix();
        translate_top(thing->at);
        translate_top_y(-12800);
        rotate_top_xyz(thing->angle);
        translate_top_y(12800);
        {
            Matrix *m = top_matrix;

            seen[0] = (*m)[9];
            seen[1] = (*m)[10];
            seen[2] = (*m)[11];
        }
        for (i = 0; seen[2] > far[i]; i++) ;
        for (k = 0; seen[2] > shade[k]; k++) ;
        if (is_in_view(t->models[i]->width, t->models[i]->depth)) share_06023638(t->models[i]->shape, k << 8);
        pop_matrix();
        break;
    }
}

void step_060A3656(Passing *t);
/* asks for one at each step of the way, from..until, each further on than the last */
typedef struct { long at[3]; short angle[3], unknown_12; Model **models; long further[3]; short lasts, until; } Row;
typedef struct {
    TASK
    Task *parent;
    Row *row;                           /* 14 */
    long at[3];                         /* 18 */
    char unknown_24[12];
    short last, until;                  /* 30 */
} Sower;
void step_060A3570(Sower *t)
{
    Row *row = t->row;
    Passing *p;

    switch (t->step) {
    case 0:
        t->last = -1;
        t->until = row->until;
        t->at[0] = row->at[0];
        t->at[1] = row->at[1];
        t->at[2] = row->at[2];
        t->step++;
    case 1:
        if (ram_0607CF48.number >= t->until) {
            t->routine = 0;
            break;
        }
        if (t->last != ram_0607CF48.number) {
            t->last = ram_0607CF48.number;
            t->step++;
        }
        return;
    case 2:
        p = (Passing *)add_task(t, step_060A3656);
        p->at[0] = t->at[0];
        p->at[1] = t->at[1];
        p->at[2] = t->at[2];
        p->angle[0] = row->angle[0];
        p->angle[1] = row->angle[1];
        p->angle[2] = row->angle[2];
        p->models = row->models;
        p->lasts = row->lasts;
        t->at[0] += row->further[0];
        t->at[1] += row->further[1];
        t->at[2] += row->further[2];
        t->step = 1;
        break;
    }
}

void step_060A3656(Passing *t)
{
    long far[2] = { 0x6400, 0x7fffffff };                       /* 060C9540 */
    long shade[4] = { 0xfa00, 0x15e00, 0x1c200, 0x7fffffff };   /* 060C9548 */
    long seen[3];
    Model *m, **l;
    int i, k;

    switch (t->step) {
    case 0:
        t->last = ram_0607CF48.number;
        t->gone = 0;
        t->step++;
    case 1:
        if (t->last != ram_0607CF48.number) {
            if (++t->gone >= t->lasts) t->routine = 0;
            t->last = ram_0607CF48.number;
        }
        push_matrix();
        translate_top(t->at);
        translate_top_y(-12800);
        rotate_top_xyz(t->angle);
        translate_top_y(12800);
        {
            Matrix *m = top_matrix;

            seen[0] = (*m)[9];
            seen[1] = (*m)[10];
            seen[2] = (*m)[11];
        }
        for (i = 0; seen[2] > far[i]; i++) ;
        for (k = 0; seen[2] > shade[k]; k++) ;
        if (is_in_view(t->models[i]->width, t->models[i]->depth)) share_06023638(t->models[i]->shape, k << 8);
        pop_matrix();
        break;
    }
}

void start_060A37C8(Task *t)
{
    ram_0607CFAC = 1;
    t->routine = 0;
}

void next_060A37D4(Task *t)
{
    ram_0607CFAC++;
    t->routine = 0;
}

void clear_060A37E2(Task *t)
{
    long *p = ram_0604BF20;
    unsigned long i = 0;

    do {
        p[i] = 0;
        i++;
    } while (i < 1024);
    t->routine = 0;
}
