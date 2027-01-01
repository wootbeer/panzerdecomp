/* The first episode's boss: what bosses.c and parts.c share. */
#include "collide.h"
#include "task.h"
#include "drawing.h"
#define TASK \
    TaskRoutine routine; \
    Task *next; \
    void *memory; \
    char is_over, step, unknown_0e[2];
typedef struct { short what; char side, volume; } Sound;
extern Sound sounds[32];        /* waiting to be played; what -1: no more */
extern short last_sound, first_sound;
#define PLAY(n, loud) if (1) { \
    Sound *s = &sounds[last_sound++]; \
    s->what = n; \
    s->side = 0; \
    s->volume = loud; \
    sounds[last_sound].what = -1; \
}
typedef long Matrix[12];
extern Matrix *top_matrix;
typedef struct { short xa, ya, width, height; unsigned short picture; } Shape;
typedef struct { short now; char unknown_02[18]; long at[3]; char unknown_20[16]; long side, unknown_34, speed; char unknown_3c[12]; short flags, next; } Way;
extern Way ram_0607CF48;
extern Shape ram_060B7EA0[5];
typedef struct { TASK Task *parent; long at[3]; } Puff;
typedef struct { char unknown_00[28]; long at[3]; short unknown_28[3]; } Ridden;
typedef struct {
    TASK
    Ridden *parent;
    long unknown_14, at[3], by[3];      /* 18, 24 */
    char unknown_30[44];
    struct { unsigned long is_there : 1, unknown_01 : 31; } now;  /* 5C */
    char unknown_60[12];
    short state, wait;                  /* 6C */
} Arriving;
typedef struct { unsigned long is_there : 1, unknown_00 : 2, is_on : 1, is_down : 1, unknown_05 : 27; } Bits;
typedef struct {
    TASK
    Task *parent;
    char unknown_14[64];
    long life;                          /* 54 */
    char unknown_58[4];
    Bits a;                             /* 5C */
    char unknown_60[16];
    short state, wait;                  /* 70 */
    char unknown_74[52];
    Bits b;                             /* A8 */
    long unknown_ac, at[3];             /* B0 */
    short harm;                         /* BC */
} Falling;
typedef struct { long at[3], speed[3], unknown_18[4], pull[3]; } Motion;     /* 28 */
typedef struct {
    TASK
    Ridden *parent;
    long unknown_14;
    Motion motion;                      /* 18 */
    char unknown_4c[32];
    short state;                        /* 6C */
} Swaying;
typedef struct {                        /* a shot */
    TASK
    Task *parent;
    void *kind;                         /* 14 */
    char unknown_18[4];
    long at[3], by[3];                  /* 1C, 28 */
    char unknown_34[48];
    long speed;                         /* 64 */
} Shot;
typedef struct {
    TASK
    Task *parent;
    char unknown_14[92];
    short state, wait;                  /* 70 */
    char unknown_74[108];
    long at[3];                         /* E0 */
    short life[1];                      /* EC */
} Shooting;
typedef struct { long unknown_00, at[3]; short angle[3], unknown_16; long depth, width; void *shape; } Model;
typedef struct { unsigned long unknown_00 : 2, is_hit : 1, is_shown : 1, unknown_04 : 28; } Seen;
typedef struct { TASK Task *parent; char unknown_14[192]; Body *a, *b; } Parts;         /* D4, D8 */
typedef struct {                        /* two parts of one boss */
    TASK
    Parts *parent;
    char unknown_14[172];
    Seen a;                             /* C0 */
    long can_be_shot_a, place_a[3];     /* C4, C8 */
    short life_a[1], unknown_d6;           /* D4 */
    Seen b;                             /* D8 */
    long can_be_shot_b, place_b[3];     /* DC, E0 */
    short life_b[1], unknown_ee;           /* EC */
    char unknown_f0[28];
    short angle_a, angle_b;             /* 10C */
} Turrets;
typedef struct { char unknown_00[220]; long marks[10][3]; } MarkPlaces;
typedef struct { TASK MarkPlaces *parent; } Marked;
typedef struct {
    TASK
    Marked *parent;
    long unknown_14;
    char which;                         /* 18 */
    long times, unknown_20[2];
    Motion motion;                      /* 28 */
    long unknown_5c;
    Body body;                          /* 60 */
    long now;                           /* E0 */
} Mark;
typedef struct { unsigned long is_there : 1, is_struck : 1, is_hit : 1, is_shown : 1, is_down : 1, unknown_05 : 27; short can_be_shot, unknown_06; long at[3]; short life[1]; char which, unknown_17; } Piece;
typedef struct { TASK Task *parent; char unknown_14[8]; long life; } Other;    /* 1C */
typedef struct {
    TASK
    Task *parent;
    long unknown_14, wait;
    char which;                         /* 1C */
    long stage, left;                   /* 20 */
    Motion motion;                      /* 28 */
    char unknown_5c[16];
    short angle[4];                     /* 6C */
    Body body;                          /* 74 */
    short life[1];                      /* F4 */
} Launched;
typedef struct { long a, b, c; } Counts;
typedef struct { long at[3], size; } Sphere;
extern Sphere ram_00288F40[13], ram_00289010[24], ram_00289190[1], ram_002891A0[1], ram_002891B0[3], ram_002891E0;
extern Model ram_0028211C, ram_00282148, ram_00282174, ram_002821A0;
extern void *ram_002846D0, *ram_002846FC, *ram_00284728, *ram_00284754;
struct Boss;
typedef struct { TASK Task *parent; long unknown_14, time; long at[3]; short angle[3], unknown_2e; struct Boss *boss; Body *bodies[13], *more_bodies[24], *claws[3], *turrets[2]; long marks[8][3]; } Carrier;   /* 34, 68, C8, D4, DC */
typedef struct { TASK Task *parent; char unknown_14[84]; long at[3]; } Flash;            /* 68 */
typedef struct { TASK Task *parent; long *from, wait, left; short every; } Fires;       /* 14 */
typedef struct Boss {
    TASK
    Carrier *parent;
    long unknown_14;
    Motion motion;                      /* 18 */
    long unknown_4c;
    long score, total;                  /* 50 */
    unsigned long picture;              /* 58 */
    struct { unsigned long is_there : 1, is_first : 1, is_turning : 1, is_smoking : 1, is_down : 1, unknown_05 : 27; } now;  /* 5C */
    short in_a_row, times;              /* 60 */
    short unknown_64, beat, open;       /* 64, 66: a movement of 80 steps; how far its claws are open */
    short turn, state, left, firing, wait;      /* 6A */
    short to_shoot, unknown_76;         /* 74 */
    Piece a, b, c, d, e;                  /* 78 */
    short can_be_shot[2];               /* F0 */
    long to_shoot_at[2][3];             /* F4 */
    short angle, angle_e;           /* 10C */
    Other *other;
    long is_bare;                       /* 114 */
    char fires, unknown_119[3];         /* how many places burn */
    Fires *fire;                        /* 11C: the first of them */
} Boss;
Task *add_task(void *parent, void *routine);
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *at);
void add_to_layer(Body *b, long *at);
void draw_0601D4E8(Shape *s, unsigned short control, unsigned short mode, unsigned short colour, Shades *shades);
void step_06090818(Task *t);
void step_0601B890(Task *t);
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void rotate_top_y(short a);
void transform_0601F224(long *v, long *to, long *m);
void transform_0601F2BC(long *v, long *to, Matrix *m);
int is_in_view(long width, long depth);
int share_06023208(void *shape);
int share_06023408(void *shape, unsigned short colour);
void add_target(void *t, long *at, long *can_be_shot, void *unused, long *seen);
extern long ram_0607FD10[12];
extern char ram_060B3504[];
void add_06090D54(void *parent, long *from);
void add_06090D94(void *parent, long *from);
void step_06090D04(Task *t);
void step_0601D070(Task *t);
void step_0601D0BA(Task *t);
void step_06091EF8(Boss *t);
void step_0609231C(Boss *t);
void step_060928C0(Boss *t);
void step_06093096(Boss *t);
void step_06093452(Boss *t);
void step_06093B90(Boss *t);
void step_060944AA(Boss *t);
void step_06094734(Boss *t);
void step_06094BF0(Boss *t);
void step_06095290(Boss *t);
void step_06095480(Boss *t);
void step_06095854(Boss *t);
void step_06095C50(Boss *t);
void step_060961F4(Boss *t);
void step_06096902(Boss *t);
void step_06096DD4(Boss *t);
void step_06097500(Boss *t);
void step_060976D4(Boss *t);
void find_hits(Boss *t);
void draw_0609A594(Boss *t);
void draw_0609BB10(void);
void draw_0609BB40(int is_hit);
void rotate_top_zyx(short *angle);
extern long ram_06082938;
typedef struct { long unknown_00[2], now, most; } Total;
extern Total ram_06082930;
char aim_0601BF1C(long *from, long speed, long *to);
void step_06091884(Boss *t);
void step_06091CA8(Arriving *t);
void step_060A22EC(Task *t);
void step_06099658(Mark *t);
void draw_0609A838(Boss *t);
void draw_0609AA2C(Boss *t);
void draw_0609AD40(Turrets *t);
void draw_0609AEC8(Turrets *t);
void draw_0609B040(Boss *t);
void draw_0609B4D4(Boss *t);
void draw_0609B97C(Boss *t);
extern long ram_060B7EEC[8][3], ram_060B7F4C[20];
extern short ram_060B7F9C[2][18];
extern long ram_0607FB70[];
extern Counts ram_06082940[8];
int angles_of(long *v, short *angles);
void rotate_top_x(short a);
void rotate_top_z(short a);
void step_06097A1C(Boss *t);
void step_0609811A(Boss *t);
void step_0609856C(Boss *t);
void step_06098B44(Swaying *t);
void step_06098C68(Boss *t);
void step_06099086(Boss *t);
void step_0609999C(Launched *t);
void fly_06099C70(Launched *t);
void fly_06099F7E(Launched *t);
void fly_0609A28A(Launched *t);
void step_060906F0(Task *t);
void step_0609933C(Task *t);
void rotate_top_zxy(short *angles);
void show_on_radar(long *at, int picture);
void set_box(Body *b, Vector from, Vector to, long size);
extern long ram_060B63E0[], ram_060B6660[20], ram_060B7ED4[3], ram_060B7EE0[3];
#define STOP(n) { \
    Sound *s = &sounds[first_sound--]; \
    s->what = n; \
    s->side = 2; \
    s->volume = 0; \
    sounds[first_sound].what = -1; \
}
#define SEEN(at) { \
    Matrix *m = top_matrix; \
    (at)[0] = (*m)[9]; \
    (at)[1] = (*m)[10]; \
    (at)[2] = (*m)[11]; }
#define MOVE(m) \
    (m)->speed[0] += (m)->pull[0]; \
    (m)->speed[1] += (m)->pull[1]; \
    (m)->speed[2] += (m)->pull[2]; \
    (m)->at[0] += (m)->speed[0] >> 8; \
    (m)->at[1] += (m)->speed[1] >> 8; \
    (m)->at[2] += (m)->speed[2] >> 8;
/* the same for what it is part of */
#define CARRY(p, m) \
    (m)->speed[0] += (m)->pull[0]; \
    (m)->speed[1] += (m)->pull[1]; \
    (m)->speed[2] += (m)->pull[2]; \
    (p)->at[0] += (m)->speed[0] >> 8; \
    (p)->at[1] += (m)->speed[1] >> 8; \
    (p)->at[2] += (m)->speed[2] >> 8;
/* outside of its bounds it goes back the way it came */
#define TURN_BACK(m, from, to) { \
    long x; \
    *&x = (m)->at[0]; \
    if (*&x < from || *&x > to) { \
        (m)->speed[0] *= -1; \
        (m)->speed[1] *= -1; \
        (m)->speed[2] *= -1; \
    } \
}
#define APPROACH(a, to, by) \
    if (a > to) { \
        if (a - to < by) a = to; \
        else a += -(by); \
    } else { \
        if (to - a < by) a = to; \
        else a -= -(by); \
    }
#define WHEN_AT(at, x, y, z) { \
    long *p = at; \
    if (p[0] == x && p[1] == y && p[2] == z)
#define DIFFERENCE(a, b) ((d = (a) - (b) & 4095) >= 2048 ? -4096 + d : d)
#define TURN_TO(a, to, by) \
    if (DIFFERENCE(to, a) < 0) { \
        if (DIFFERENCE(to + by, a) >= 0) a = to; \
        else a -= by; \
    } else { \
        if (DIFFERENCE(to - by, a) <= 0) a = to; \
        else a += by; \
    }
void step_060925BC(Shooting *t);
void draw_060998D2(Mark *t, long *at);
void step_06095F4C(Falling *t);
void step_0609BB78(Task *t);
void step_060915BC(Boss *t);
void step_06091D48(Boss *t);
void step_06092704(Boss *t);
void step_060939C8(Boss *t);
void step_06094A40(Boss *t);
void step_06095698(Boss *t);
void step_06096040(Boss *t);
void step_06096C10(Boss *t);
void step_06097894(Boss *t);
void step_06098368(Boss *t);
void step_06098F20(Boss *t);
