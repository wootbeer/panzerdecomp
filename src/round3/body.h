/* What the files that draw the boss of the third episode share */
#include "task.h"
#include "enemy.h"
typedef struct {
    TASK
    Task *parent;
    long unknown_14[17];
    long place[3];              /* 58 */
    char unknown_64[116];
    long low[3];                /* D8 */
    long sides[2][3];           /* E4 */
    long tail[3], tail_at[3];   /* FC */
    char unknown_114[98];
    short turn;                 /* 176 */
    char unknown_178[40];
    short left, right;          /* 1A0 */
    short life;                 /* 1A4 */
    char unknown_1a6[10];
    long from[2][3];            /* 1B0 */
    char unknown_1c8[35];
    char lit, other_lit;        /* 1EB */
} Boss;
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void rotate_top_y(short angle);
void share_06023388(void *shape);
extern short ram_060B8874[];
typedef struct { TASK Task *parent; void *kind; } Lost;
typedef struct { long by[2]; } Kind;
extern Kind ram_060B8944[], ram_060B8C04[];
extern long ram_060B88B4[][3];        /* four places; used through a cast, as (long *)ram_060B88B4 + 3 */
void lose_0609BF28();
void lose_0609C008();
void rotate_top_x(short angle);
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
void nothing_060907BA(Boss *t, long *place);
void nothing_060907BE(Boss *t, long *place);
void see_06090538(Boss *t, long *place);
void share_0609BCE8(Boss *t, void *shape);
void share_0609BD1A(Boss *t, void *shape);
void share_0609BD5C(Boss *t, void *shape);
void see_060907C4(Boss *t, long *place);
void see_06090A48(Boss *t, long *place);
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
void draw_06099D6C(Boss *t, short *table, int n);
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
