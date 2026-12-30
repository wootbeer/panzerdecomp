/* 06011582: what the rider aims with */
#include "task.h"

#define BYTES(t) ((char *)(t))
#define SHORT(t, n) (*(short *)(BYTES(t) + (n)))
#define LONG(t, n) (*(long *)(BYTES(t) + (n)))

/* 06011582: the sight: four squares, one behind the other, that turn; faster while the button is held */
typedef struct { unsigned short a[4]; } Shades;
typedef struct {
    char unknown_00[20];
    long time;                          /* 14 */
    char unknown_18[48];
    long drawn_at[3];                   /* 48 */
    char unknown_54[290];
    short turn_x, turn_y;               /* 176 */
    char unknown_17a[6];
    short turn, turn_back;              /* 180 */
} Aimer;
extern long ram_0607FBC0[], ram_0603F800[], ram_0603F80C[], ram_0603F818[], ram_0603F824[], ram_0603F7F8[];
extern Shades ram_0603F830[];
extern long ram_06082378;
void copy_matrix(long *from, long *to);
void translate(long *v, long *m);
void rotate_x(short a, long *m);
void rotate_y(short a, long *m);
void translate_by(long x, long y, long z, long *m);
void transform_0601F224(long *v, long *to, long *m);
int is_box_at_seen(long *at, long *size, short *to, long *depth);
void turn_square(short *at, short *size, short angle, short *to);
int clip_06026AA8(short *p);
void draw_shaded_edge(short *p, long depth, unsigned short colour, Shades *shades);

void draw_sight(Aimer *t)
{
    long m[12];
    long at[3];
    short corners[8];
    short seen[2][2];
    char *d = BYTES(t) + 28;
    long depth;
    short *q;

    copy_matrix(ram_0607FBC0, m);
    translate((long *)(d + 44), m);
    rotate_y(t->turn_y, m);
    rotate_x(t->turn_x, m);
    translate_by(-4, 131, -265, m);
    if (ram_06082378) {
        t->turn -= 341;
        t->turn_back += 159;
    } else {
        t->turn += 85;
        t->turn_back -= 39;
    }
    transform_0601F224(ram_0603F800, at, m);
    if (is_box_at_seen(at, ram_0603F7F8, seen[0], &depth)) {
        turn_square(seen[0], seen[1], t->turn, corners);
        if (clip_06026AA8(corners)) draw_shaded_edge(corners, depth, 0xc210, &ram_0603F830[t->time & 7]);
    }
    transform_0601F224(ram_0603F80C, at, m);
    if (is_box_at_seen(at, ram_0603F7F8, seen[0], &depth)) {
        turn_square(seen[0], seen[1], t->turn_back, corners);
        if (clip_06026AA8(corners)) draw_shaded_edge(corners, depth, 0xd294, &ram_0603F830[t->time & 7]);
    }
    transform_0601F224(ram_0603F818, at, m);
    if (is_box_at_seen(at, ram_0603F7F8, seen[0], &depth)) {
        turn_square(seen[0], seen[1], t->turn, corners);
        if (clip_06026AA8(corners)) draw_shaded_edge(corners, depth, 0xe318, &ram_0603F830[t->time & 7]);
    }
    transform_0601F224(ram_0603F824, at, m);
    if (is_box_at_seen(at, ram_0603F7F8, seen[0], &depth)) {
        turn_square(seen[0], seen[1], t->turn_back, corners);
        if (clip_06026AA8(corners)) draw_shaded_edge(corners, depth, 0xf39c, &ram_0603F830[t->time & 7]);
    }
}

/* 060117D4: the rider's weapon: what is in its sight, a shot when the button is pressed, more of them while it's held */
typedef struct { short x0, y0, x1, y1; } Box;
typedef struct { long at[3]; Task **shot; } Target;     /* the shot tells itself there */
typedef struct { signed char kind, unknown_01[2], shots; short is_off; } Weapon;
typedef struct { long held, pressed, unknown_08[6], held_20, released; } Buttons;
typedef struct {
    char unknown_00[20];
    short n;                            /* 14 */
    char unknown_16[390];
    long to[3];                         /* 19C */
} Shot;
extern long ram_0603F888[];
extern Box ram_0603F870, ram_0603F878, ram_0603F880;
extern long difficulty, ram_06081FE0[], ram_0607FBB8;
extern TaskRoutine ram_0608681C, ram_06086824;
extern Buttons ram_06082358;
int is_point_seen(long *at, short *to, long *depth);
Target *find_target(short *box);
void draw_06011D48(Task *t, int now, int kind);

Task *add_task(Task *parent, TaskRoutine routine);

void step_060117D4(Task *t)
{
    Weapon *w = (Weapon *)(BYTES(t) + 368);
    char *d = BYTES(t) + 28;
    long at[3];
    short to[2];
    short box[4];
    long m[12];
    long depth;
    Target *target;
    Shot *shot;

    copy_matrix(ram_0607FBC0, m);
    translate((long *)(d + 44), m);
    rotate_y(SHORT(t, 376), m);
    rotate_x(SHORT(t, 374), m);
    translate_by(-4, 131, -265, m);
    transform_0601F224(ram_0603F888, at, m);
    is_point_seen(at, to, &depth);
    if (SHORT(t, 320) == 1 || SHORT(t, 320) == 2) {
        short *b = box;

        b[0] = ram_0603F870.x0;
        b[1] = ram_0603F870.y0;
        b[2] = ram_0603F870.x1;
        b[3] = ram_0603F870.y1;
    } else if (difficulty == 0) {
        short *b = box;

        b[0] = ram_0603F878.x0 + to[0];
        b[1] = ram_0603F878.y0 + to[1];
        b[2] = ram_0603F878.x1 + to[0];
        b[3] = ram_0603F878.y1 + to[1];
    } else {
        short *b = box;

        b[0] = ram_0603F880.x0 + to[0];
        b[1] = ram_0603F880.y0 + to[1];
        b[2] = ram_0603F880.x1 + to[0];
        b[3] = ram_0603F880.y1 + to[1];
    }
    target = find_target(box);
    if (ram_06082358.pressed & ram_06081FE0[0] && ram_0607FBB8 < w->kind) add_task(t, ram_0608681C);
    if (ram_06082358.held_20) {
        w->is_off = 0;
        if (((signed char *)t)[371] < ((signed char *)t)[370] && target) {
            shot = (Shot *)add_task(t, ram_06086824);
            shot->n = w->shots;
            shot->to[0] = target->at[0];
            shot->to[1] = target->at[1];
            shot->to[2] = target->at[2];
            if (target->shot) *target->shot = (Task *)shot;
            w->shots++;
        }
        draw_06011D48(t, LONG(t, 20), w->shots);
    }
    if (ram_06082358.released) {
        w->is_off = 1;
        w->shots = 0;
    }
}
