/* 0601B13C: a thing in its place, turned; one shape, or a shape for each moment */
#include "task.h"

typedef struct {
    short number, next;                 /* 00 */
    long unknown_04;
    long time;                          /* 08 */
    short angle[3], unknown_12;         /* 0C */
    long at[3];                         /* 14 */
    long unknown_20[4];
    long speed[3];                      /* 30 */
    long start[3];                      /* 3C */
    short unknown_48;
} Way;
extern Way ram_0607CF48;
typedef struct { TaskRoutine routine; long time; } Next;
typedef struct {
    long unknown_00;
    short time, unknown_06;             /* 04 */
    short angle[3], unknown_0e;         /* 08 */
    long at[3];                         /* 10 */
    long unknown_1c[4];
    Next *next;                         /* 2C */
} Following;
extern Following *ram_0607CFA4, *parts;
Task *add_task(Task *parent, TaskRoutine routine);
typedef struct { long by[3]; void *shape; } Piece;
typedef struct {
    long at[3], speed[3], unknown_18[4], pull[3];
} Motion;
typedef struct Falling Falling;
struct Falling {
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Falling *parent;
    Motion motion;              /* 14 */
    long unknown_48;
    Piece *piece;               /* 4C */
    short angle[3];             /* 50 */
};
typedef struct Shown {
    char unknown_00[0xf0];
    long at[3];                 /* F0 */
    short angle[3];             /* FC */
    char unknown_102[30];
    short swing[3];             /* 120 */
    short unknown_126;
    void *shape;                /* 128 */
    long *move;                 /* 12C */
    long depths;                /* 130 */
    long drawn_at[3];           /* 134 */
    char unknown_140[8];
    short now;                  /* 148 */
} Shown;
void draw_shown(Shown *t);
typedef long Matrix[12];
extern Matrix *top_matrix;
void rotate_top_x(short angle);
void rotate_top_y(short angle);
void draw_0602374C(void *shape, long **move, short now, long *parts, long *places, long *depths);
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *v);
void rotate_top_z(short angle);

/* 0601B13C: a thing in its place and turned; two angles are added */
void draw_shown(Shown *t)
{
    long *move;
    long parts, places, depths;
    short a[3];
    Matrix *m;

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    if (t->shape) {
        push_matrix();
        translate_top(t->at);
        rotate_top_y(a[1]);
        rotate_top_x(a[0]);
        rotate_top_z(a[2]);
        m = top_matrix;
        t->drawn_at[0] = (*m)[9];
        t->drawn_at[1] = (*m)[10];
        t->drawn_at[2] = (*m)[11];
        move = t->move;
        parts = 0;
        places = 0;
        depths = t->depths;
        draw_0602374C(t->shape, &move, t->now, &parts, &places, &depths);
        pop_matrix();
    }
}

/* the same, with a shape for each moment */
void draw_shown_by_shapes(Shown *t)
{
    long *move;
    long parts, places, depths;
    short a[3];
    Matrix *m;

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    if (t->move) {
        push_matrix();
        translate_top(t->at);
        rotate_top_y(a[1]);
        rotate_top_x(a[0]);
        rotate_top_z(a[2]);
        m = top_matrix;
        t->drawn_at[0] = (*m)[9];
        t->drawn_at[1] = (*m)[10];
        t->drawn_at[2] = (*m)[11];
        t->shape = (void *)t->move[t->now];
        move = 0;
        parts = 0;
        places = 0;
        depths = t->depths;
        draw_0602374C(t->shape, &move, 0, &parts, &places, &depths);
        pop_matrix();
    }
}

int is_reached_0601B328(void *a, int n)
{
    if (ram_0607CF48.number >= n) return 1;
    return 0;
}
