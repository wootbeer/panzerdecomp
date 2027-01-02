/* What the three Sega logos share: each turns into view and stays; with a hidden hold of buttons it can be looked at from everywhere */
#include "task.h"
#include "drawing.h"
#include "plane.h"
typedef struct { short x, y; } Lean;
typedef struct {
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    long now, left;             /* 14 */
    Lean light;                 /* 1C: how the light is turned */
} Logo;
typedef long Matrix[12];
extern Matrix ram_0607CFB4;
extern long ram_06082358[];              /* the buttons held */
extern long ram_06081DA0, ram_06084BD8;
extern char ram_06098A04[], ram_0609FF8C[], ram_060A80A4[], ram_060A85A4[], ram_060AFD64[], ram_060B03EC[];
void show_0609116C(void);
void init_matrices(Matrix m);
void place_eye(void *way, int now);
void rotate_top_x(short angle);
void rotate_top_y(short angle);
void rotate_top_z(short angle);
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void set_light(long red, long green, long blue);
void set_dark(long red, long green, long blue);
void turn_light(short x, short y);
void draw_0602374C(void *shape, long **move, int now, long *parts, long *places, long *shades);
#define HELD(button) (ram_06082358[0] & (button))
#define A_ 0x40000
#define B_ 0x10000
#define C_ 0x20000
#define UP 0x100000
#define DOWN 0x200000
#define LEFT 0x400000
#define RIGHT 0x800000
#define TURN_VIEW \
    rotate_top_z(-ram_0607FB58[2]); \
    rotate_top_x(-ram_0607FB58[0]); \
    rotate_top_y(-ram_0607FB58[1]);
#define MOVE_VIEW \
    translate_top_x(-ram_0607FB4C[0]); \
    translate_top_y(-ram_0607FB4C[1]); \
    translate_top_z(-ram_0607FB4C[2]);
#define DRAW(shape, motion, now) { \
    long *move = (long *)motion; \
    long parts = 0, places = 0, shades = 0; \
\
    draw_0602374C(shape, &move, now, &parts, &places, &shades); \
}
#define STAND \
    ram_0607FB58[0] = 0; \
    ram_0607FB58[1] = 0; \
    ram_0607FB58[2] = 0; \
    ram_0607FB4C[0] = 0; \
    ram_0607FB4C[1] = 0xa00; \
    ram_0607FB4C[2] = 0x1900;
#define BEGIN(time) \
        show_0609116C(); \
        ram_06081DA0 = 2; \
        registers->bgon &= ~1; changed = 1; \
        t->now = 0; \
        t->left = time; \
        set_light(16, 16, 16); \
        set_dark(8, 8, 8); \
        turn_light(0, 0); \
        t->step++;
/* the hidden way to look at it: once all four are held while it turns */
#define TAKEN(then) \
    if (HELD(0x80000) && HELD(0x40000000) && HELD(0x20000000) && HELD(0x10000000)) { \
        STAND \
        t->now = then; \
        t->light.x = 0; \
        t->light.y = 0; \
        t->step = 4; \
    }
#define SHOWN \
        registers->bgon |= 1; changed = 1; \
        ram_06081DA0 = 3; \
        t->left = 50; \
        t->step++;
#define LOOK_AROUND \
        if (HELD(0x40000000)) { \
            t->light.x += 11; \
            t->light.y += 11; \
        } else if (HELD(0x20000000)) { \
            t->light.x -= 11; \
            t->light.y -= 11; \
        } \
        { \
            Lean *l = &t->light; \
\
            turn_light(l->x, l->y); \
        } \
        if (HELD(UP) && !HELD(A_)) ram_0607FB4C[2] += 0x300; \
        else if (HELD(DOWN) && !HELD(A_)) ram_0607FB4C[2] -= 0x300; \
        else if (HELD(RIGHT) && !HELD(A_)) ram_0607FB58[2] += 91; \
        else if (HELD(LEFT) && !HELD(A_)) ram_0607FB58[2] -= 91; \
        else if (HELD(UP) && HELD(A_)) ram_0607FB58[0] -= 91; \
        else if (HELD(DOWN) && HELD(A_)) ram_0607FB58[0] += 91; \
        else if (HELD(RIGHT) && HELD(A_)) ram_0607FB58[1] += 91; \
        else if (HELD(LEFT) && HELD(A_)) ram_0607FB58[1] -= 91; \
        else if (HELD(A_) && HELD(B_) && HELD(C_)) { \
            STAND \
            t->light.x = 0; \
            t->light.y = 0; \
        } \
        init_matrices(ram_0607CFB4); \
        MOVE_VIEW \
        TURN_VIEW
