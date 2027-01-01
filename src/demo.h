/* What goes by in the three demonstrations: shapes that go along a way given frame by frame. */
#include "task.h"
#include "drawing.h"
#include "plane.h"
#include "enemy.h"
typedef struct { long *x, *y, *z; short *ax, *ay, *az; } Path;  /* where it is and how it is turned at each frame */
typedef struct {
    TASK
    Task *parent;
    char unknown_14[20];
    long now;                           /* 28: the frame */
} Demo;
typedef struct {
    TASK
    Demo *demo;
    long unknown_14, unknown_18;
    Path *path;                         /* 1C */
    char unknown_20[152];
    short now, wait;                    /* B8 */
    long at[3];                         /* BC */
} Flying;
typedef struct {
    TASK
    Task *parent;
    long at[3];                         /* 14 */
    char unknown_20[20];
    long *from;                         /* 34 */
    char unknown_38[20];
    Moving moving;                      /* 4C */
    char unknown_60[12];
    long now;                           /* 6C */
} Puff;
typedef struct { TASK Task *parent; void *scenes; } Reel;
#define DRAW_MOVING(shape, move_, now, shades_) { \
    long *move; \
    long parts, places, shading; \
 \
    move = move_; \
    parts = 0; \
    places = 0; \
    shading = shades_; \
    draw_0602374C(shape, &move, now, &parts, &places, &shading); \
}
void step_0601E8CA(Task *t);
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
extern short ram_0607FBBC;
void look_at_plane(long *at, short *angle);
