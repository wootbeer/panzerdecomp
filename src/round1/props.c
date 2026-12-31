/* 060A0480: what stands along the way: drawn until it is behind. */
#include "collide.h"
#include "task.h"
#define TASK \
    TaskRoutine routine; \
    Task *next; \
    void *memory; \
    char is_over, step, unknown_0e[2]; \
    Task *parent;
typedef struct { TASK long at[3]; } Puff;  /* 14 */
typedef struct {                        /* a shot */
    TASK
    void *kind;                         /* 14 */
    char unknown_18[4];
    long at[3], by[3];                  /* 1C, 28 */
    char unknown_34[48];
    long speed;                         /* 64 */
} Shot;
typedef struct { short what; char side, volume; } Sound;
extern Sound sounds[32];        /* waiting to be played; what -1: no more */
extern short last_sound, first_sound;
#define PLAY(n, loud) { \
    Sound *s = &sounds[last_sound++]; \
    s->what = n; \
    s->side = 0; \
    s->volume = loud; \
    sounds[last_sound].what = -1; \
}
typedef long Matrix[12];
extern Matrix *top_matrix;
Task *add_task(void *parent, void *routine);
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *at);
void rotate_top_xyz(short *angle);
int is_in_view(long width, long depth);
int share_06023208(void *shape);
int share_06023388(void *shape);
typedef struct { char unknown_00[24]; long depth, width; void *shape; } Shape;
typedef struct {
    long at[3];
    short angle[3];                     /* 0C */
    Shape **shapes;                     /* 14: the nearer the finer */
    long last;                          /* 18: the part of the way where it goes, 0: a while from now */
} Spot;
typedef struct {
    TASK
    Spot *place;                       /* 14 */
    Shape **shapes;                     /* 18 */
    short last;                         /* 1C */
} Prop;
typedef struct { short number; } Way;
extern Way ram_0607CF48;
extern long ram_06049F34[], ram_060C9AC4[];

void step_060A0480(Prop *t)
{
    Spot *p = t->place;
    Shape *shape;
    long seen[3];
    int i;

    switch (t->step) {
    case 0:
        t->shapes = p->shapes;
        if (p->last) t->last = p->last;
        else t->last = ram_0607CF48.number + 14;
        t->step++;
    case 1:
        if (ram_0607CF48.number >= t->last || ram_06049F34[0]) {
            t->routine = 0;
            return;
        }
        push_matrix();
        translate_top(p->at);
        {
            Matrix *m = top_matrix;

            seen[0] = (*m)[9];
            seen[1] = (*m)[10];
            seen[2] = (*m)[11];
        }
        for (i = 0; seen[2] > ram_060C9AC4[i]; i++) ;
        if (shape = t->shapes[i]) {
            rotate_top_xyz(p->angle);
            if (is_in_view(shape->width, shape->depth)) share_06023208(shape->shape);
        }
        pop_matrix();
        break;
    }
}

void step_060A057E(Prop *t)
{
    Spot *p = t->place;
    Shape *shape;
    long seen[3];
    int i;

    switch (t->step) {
    case 0:
        t->shapes = p->shapes;
        if (p->last) t->last = p->last;
        else t->last = ram_0607CF48.number + 12;
        t->step++;
    case 1:
        if (ram_0607CF48.number >= t->last || ram_06049F34[0]) {
            t->routine = 0;
            return;
        }
        push_matrix();
        translate_top(p->at);
        {
            Matrix *m = top_matrix;

            seen[0] = (*m)[9];
            seen[1] = (*m)[10];
            seen[2] = (*m)[11];
        }
        for (i = 0; seen[2] > ram_060C9AC4[i]; i++) ;
        if (shape = t->shapes[i]) {
            rotate_top_xyz(p->angle);
            if (is_in_view(shape->width, shape->depth)) share_06023388(shape->shape);
        }
        pop_matrix();
        break;
    }
}
