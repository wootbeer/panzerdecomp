/* What the enemies of an episode share: moving pictures, sounds, and what can be hit. */
typedef struct { signed char time, unknown_01[7]; } Moment;
typedef struct {
    signed char state, unknown_01, count, left, now, unknown_05;
    unsigned short mode, colour;        /* 06 */
    short unknown_0a;
    Moment *moments;                    /* 0C */
    long unknown_10;
} Moving;
typedef struct {
    long at[3], speed[3], unknown_18, from[3], unknown_28[21];
} Motion;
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
typedef struct { long a, shown, gone; } Counts;
extern Counts ram_06082940[8];          /* of each round */
typedef struct { short number, next; char unknown_04[16]; long at[3]; char unknown_20[16]; long speed[3]; char unknown_3c[12]; short flags, life; long unknown_4c, place[3]; } Way;
extern Way ram_0607CF48;
typedef long Matrix[12];
extern Matrix *top_matrix;
extern long ram_0607FB7C[3], ram_0607FB70[3], ram_0607FCE0[];
extern short ram_0607FBAC[3];
Task *add_task(void *parent, void *routine);
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *v);
void rotate_top_x(short a);
void rotate_top_y(short a);
void rotate_top_z(short a);
void rotate_top_zxy(short *angles);
void copy_matrix(long *from, long *to);
void draw_moving_nearer(Moving *m, long depth);
int abs(int x);
Task *add_06015C7C(void *t, void *a);
void scale_top_x(long s);
void scale_top_y(long s);
void scale_top_z(long s);
void transform_0601F224(long *v, long *to, long *m);
int draw_moving(Moving *m);
int next_picture(Moving *m);
void share_06023208(void *shape);
void share_06023388(void *shape);
#ifndef DRAWN_NOW
#define DRAWN_NOW short
#endif
void draw_0602374C(void *shape, long **move, DRAWN_NOW now, long *parts, long *places, long *depths);
int add_target(void *a, void *b, short *flags, void *d, long *at);
void show_on_radar(long *at, int picture);
char aim_0601BF1C(long *from, long speed, long *to);
#define START_MOVING(m, n, mode_, colour_) ( \
        m->moments = p, \
        m->count = n, \
        m->left = p->time, \
        m->now = 0, \
        m->mode = mode_, \
        m->colour = colour_, \
        m->unknown_01 = 0);
/* the same with the list itself, which is asked for its first time once more */
#define SHOW(list, n, mode_, colour_) ( \
        m->moments = list, \
        m->count = n, \
        m->left = list->time, \
        m->now = 0, \
        m->mode = mode_, \
        m->colour = colour_, \
        m->unknown_01 = 0);
#define COPY(to, v) { (to)[0] = (v)[0]; (to)[1] = (v)[1]; (to)[2] = (v)[2]; }
#define ADD(to, v) { (to)[0] += (v)[0]; (to)[1] += (v)[1]; (to)[2] += (v)[2]; }

#define CAN_HIT(t, how, power) { \
    Body *b = t->body; \
    b->place.c = how; \
    b->place.d = power; \
    if (t->from) { \
        b->place.at[0] = t->from[0]; \
        b->place.at[1] = t->from[1]; \
        b->place.at[2] = t->from[2]; \
    } else { \
        b->place.at[0] = 0; \
        b->place.at[1] = 0; \
        b->place.at[2] = 0; \
    } \
    t->body->is_hit = 0; \
    t->body->tests = 1; }
#define FREE_BODY(b) ((int (*)(Body *))free_body)(b)
/* the first part of every enemy, up to its body; what comes in between differs */
#define ENEMY_AT \
    TASK \
    Task *parent; \
    long unknown_14; \
    short flags;                        /* 18: 1: it goes on to what is next in its list */ \
    short time, age, unknown_1e;        /* 1A */ \
    short done;                         /* 20 */ \
    char unknown_22[8]; \
    short drawn;                        /* 2A: how it is drawn: 8: its movement only once */ \
    char unknown_2c[2]; \
    short count_a, count_b, count_c;    /* 2E */ \
    void *list_a, *list_b, *list_c;     /* 34: how it turns, swings and goes */ \
    char unknown_40[52]; \
    long old_at[3], speed[3];           /* 74 */ \
    long unknown_8c; \
    long from[3];                       /* 90 */ \
    char unknown_9c[84]; \
    long at[3];                         /* F0 */ \
    short angle[3];                     /* FC */ \
    char unknown_102[30]; \
    short swing[3];                     /* 120 */ \
    short unknown_126; \
    void *shape;                        /* 128 */ \
    long *move;                         /* 12C */ \
    long depths;                        /* 130 */ \
    long drawn_at[3];                   /* 134 */ \
    long unknown_140; \
    short unknown_144, unknown_146, now, unknown_14a[2];        /* 144 */
#define GO_ON(t, n) \
    if (!((t)->flags & 1 ? 1 : 0)) { \
        n; \
        (t)->unknown_1e = 0; \
        (t)->flags |= 1; \
    }
