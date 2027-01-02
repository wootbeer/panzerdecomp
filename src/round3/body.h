/* What the files that draw the boss of the third episode share */
#include "task.h"
#include "enemy.h"
struct Body;
typedef struct Boss {
    TASK
    Task *parent;
    long *list;                 /* 14 */
    struct Boss *one, *other;
    long at[3], by[3];          /* 20 */
    long unknown_38[4];
    long pull[3];               /* 48: what is added to by */
    long unknown_54;
    struct Body *place[27];     /* 58: what can be hit, part by part */
    short unknown_c4, aims;     /* C4 */
    short unknown_c8, way_now[3], unknown_d0;    /* CA: an angle each */
    short turning;              /* D2 */
    short unknown_d4, age;
    long low[3];                /* D8 */
    long sides[2][3];           /* E4 */
    long tail[3], tail_at[3];   /* FC */
    long seen_0[3], seen_1[3], seen_2[3], seen_3[3], seen_4[3];     /* 114: where the eyes are on the screen */
    short flags_0, flags_1, flags_2, flags_3, flags_4, flags_5, flags_6, flags_7, flags_8;      /* 150: whether each can be shot */
    short wait_0, wait_1, wait_2, wait_3, wait_4, wait_5, wait_6, wait_7, wait_8;       /* 162 */
    char can_be_shot;           /* 174: a bit for the eyes ahead, those beside and those behind */
    char unknown_175;
    short turn;                 /* 176 */
    short turns_by, unknown_17a;
    short bend[6];              /* 17C: of each leg */
    short lean[6];              /* 188 */
    char unknown_194, unknown_195;
    short count, other_count, pause;    /* 196: of the pictures of a step */
    char half, other_half;      /* 19C: which of a step's two halves */
    char way, other_way;        /* 19E: how it goes on, 0 for not at all */
    short left, right;          /* 1A0 */
    short life;                 /* 1A4 */
    short next_left, next_right;        /* 1A6 */
    char begun, still, stays, unknown_1ad;      /* 1AA */
    char left_gone, right_gone; /* 1AE */
    long from_0[3], from_1[3], from_2[3];            /* 1B0 */
    long goal, goal_ahead;      /* 1D4 */
    short wait;                 /* 1DC */
    char times, unknown_1df;    /* 1DE: how often it does the same again */
    char then, unknown_1e1;     /* 1E0: the step that comes when it is there */
    char part;                  /* 1E2 */
    short to_turn;              /* 1E4 */
    char unknown_1e6, unknown_1e7[2], ready, unknown_1ea;       /* 1E6 */
    char lit, other_lit, third_lit;     /* 1EB */
    char power, rising;        /* 1EE */
} Boss;
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void rotate_top_y(short angle);
void share_06023388(void *shape);
extern short *ram_060B8874[], *ram_060B8894[];
typedef struct { TASK Task *parent; void *kind; long unknown_18; long *at; long unknown_20; long *unknown_24; } Lost;
typedef struct { long by[2]; } Kind;
extern Kind ram_060B8DC4[], ram_060B8ED4[];
void lose_0609C182();
void lose_0609C5B0();
extern Kind ram_060B8944[], ram_060B8C04[];
extern long ram_060B88B4[][3];        /* four places; used through a cast, as (long *)ram_060B88B4 + 3 */
void lose_0609BF28();
void lose_0609C008();
void rotate_top_x(short angle);
void rotate_top_zyx(short *angles);
void hit_06090F14(struct Body *b, char power);
void rotate_top_z(short angle);
void share_06023526(void *shape, unsigned short colour);
void transform_0601F224(long *v, long *to, Matrix m);
extern Matrix ram_0607FD10;
short get_06091F76(char n);
#define WHERE(at) { \
    Matrix *m = top_matrix; \
    (at)[0] = (*m)[9]; \
    (at)[1] = (*m)[10]; \
    (at)[2] = (*m)[11]; \
}
#define LONG_AT(a) *(long *)(a)
#define TURNS(a) ((short *)(a))
#define HEIGHTS(a) ((long *)(a))
void nothing_060907BA(Boss *t, struct Body **place);
void nothing_060907BE(Boss *t, struct Body **place);
void see_06090538(Boss *t, struct Body **place);
void share_0609BCE8(Boss *t, void *shape);
void share_0609BD1A(Boss *t, void *shape);
void share_0609BD5C(Boss *t, void *shape);
void see_060907C4(Boss *t, struct Body **place);
void see_06090A48(Boss *t, struct Body **place);
void draw_0609A2D4(Boss *t, short n);
void draw_0609A6B0(Boss *t, short n);
void draw_0609B97C(Boss *t, short n);
void draw_0609AD14(Boss *t, short n);
void place_06099600(Boss *t, short n);
void place_0609935C(Boss *t, short n);
void draw_060996C0(Boss *t);
void draw_060996E2(Boss *t, short n);
void draw_0609976E(Boss *t, short n);
void see_0609BB8C(Boss *t, long *at);
void see_0609BBF4(Boss *t, long *at);
void draw_0609BAE6(Boss *t);
void draw_0609BB54(Boss *t);
void draw_0609BA74(Boss *t);
void draw_0609A8F4(Boss *t);
void draw_060997C4(Boss *t, short n);
void draw_0609AAF8(Boss *t, short n);
void draw_0609AF30(Boss *t, short n);
void draw_0609B14C(Boss *t, short n);
void draw_0609B3FC(Boss *t, short n);
void draw_0609B61C(Boss *t, short n);
void draw_06099D6C(Boss *t, short **table, short n);
void draw_0609A588(Boss *t, short n);
void draw_0609A61C(Boss *t, short n);
void draw_0609A7D8(Boss *t, short n);
void draw_0609A864(Boss *t, short n);
void draw_0609B7A2(Boss *t, short n);
void draw_0609B8C0(Boss *t, short n);
void place_06099268(Boss *t, short n);
void place_060992BC(Boss *t, short n);
void draw_06099652(Boss *t);
void draw_06099738(Boss *t, short n);
void draw_0609A718(Boss *t, short n);
void draw_0609A798(Boss *t, short n);
void draw_06098524(Boss *t, short n);
void draw_06098864(Boss *t, short n, short m);
void draw_06098900(Boss *t, short n, short m);
void draw_06098948(Boss *t, short n);
void draw_060989AC(Boss *t, short n, short other, short m);
void see_06098A40(Boss *t, short n, short other, short m);
void draw_06098A88(Boss *t, short n);
void draw_06098AF8(Boss *t, short n);
void draw_06098B60(Boss *t, short n);
void draw_06098BAA(Boss *t, short n, short other, short m);
void draw_06098C2C(Boss *t, short n, short m);
void draw_06098CA8(Boss *t, short n);
void draw_06098D14(Boss *t, short n, short m);
void draw_06098DB0(Boss *t, short n);
void draw_06098DF6(Boss *t, short n);
void draw_06098E60(Boss *t, short n);
void draw_06098F00(Boss *t, short n);
void draw_06098F82(Boss *t, short n, short other, short m);
void draw_0609903E(Boss *t, short n, short other, short m);
void draw_06099124(Boss *t, short n);
void place_060993BC(Boss *t, short n);
void place_06099438(Boss *t, short n);
void place_06099478(Boss *t, short n);
void place_06099510(Boss *t, short n);
void place_0609955C(Boss *t, short n);
void draw_06099B34(Boss *t);
void draw_0609A030(Boss *t, short **table, short n, short m);
void lose_0609BD9C(Boss *t, int n);
void lose_0609BE08(Boss *t, int n);
void lose_0609BE74(Boss *t, int n);
void lose_0609BED2(Lost *t, int n);
void mark_06090B78(Boss *t, struct Body **place);
void mark_06090B7C(Boss *t, struct Body **place);
void mark_06090C14(Boss *t, struct Body **place);
void mark_06090C90(Boss *t, struct Body **place);
void mark_06090CB0(Boss *t, struct Body **place);
void mark_06090D48(Boss *t, struct Body **place);
void mark_06090DC4(Boss *t, struct Body **place);
void mark_06090DE4(Boss *t, struct Body **place);
void mark_06090E7C(Boss *t, struct Body **place);
